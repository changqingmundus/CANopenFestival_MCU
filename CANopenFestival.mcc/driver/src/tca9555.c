#include "tca9555.h"
#include "delay.h"
#include "pins.h"

/* ================= 软件I2C GPIO接口，按你板子改 ================= */
/* 建议：SDA 用开漏输出/输入切换；SCL 推挽输出即可 */
#define I2C_SCL_HIGH()    CCLK_SetHigh()    /* 你的GPIO置高 */
#define I2C_SCL_LOW()     CCLK_SetLow()     /* 你的GPIO置低 */

#define I2C_SDA_HIGH()    CDA_SetLow()     /* 释放SDA：输出高或切换输入上拉 */
#define I2C_SDA_LOW()     CDA_SetHigh()    /* 拉低SDA */
#define I2C_SDA_READ()    CDA_GetValue()   /* 读SDA电平，返回0/1 */

static void i2c_delay(void)
{
    DELAY_microseconds(5); /* 100kHz I2C，约5us半周期 */
}

static void i2c_start(void)
{
    I2C_SDA_HIGH();
    I2C_SCL_HIGH();
    i2c_delay();
    I2C_SDA_LOW();
    i2c_delay();
    I2C_SCL_LOW();
    i2c_delay();
}

static void i2c_stop(void)
{
    I2C_SDA_LOW();
    I2C_SCL_HIGH();
    i2c_delay();
    I2C_SDA_HIGH();
    i2c_delay();
}

static void i2c_write_bit(uint8_t bit)
{
    if (bit) I2C_SDA_HIGH();
    else     I2C_SDA_LOW();
    i2c_delay();
    I2C_SCL_HIGH();
    i2c_delay();
    I2C_SCL_LOW();
    i2c_delay();
}

static uint8_t i2c_read_bit(void)
{
    uint8_t bit;
    I2C_SDA_HIGH();
    i2c_delay();
    I2C_SCL_HIGH();
    i2c_delay();
    bit = I2C_SDA_READ();
    I2C_SCL_LOW();
    i2c_delay();
    return bit;
}

static uint8_t i2c_write_byte(uint8_t data)
{
    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        i2c_write_bit((data & 0x80u) ? 1u : 0u);
        data <<= 1;
    }
    /* ACK */
    I2C_SDA_HIGH();
    i2c_delay();
    I2C_SCL_HIGH();
    i2c_delay();
    if (I2C_SDA_READ() != 0u) /* NACK */
    {
        I2C_SCL_LOW();
        i2c_delay();
        return 1;
    }
    I2C_SCL_LOW();
    i2c_delay();
    return 0;
}

static uint8_t i2c_read_byte(uint8_t send_ack)
{
    uint8_t i, data = 0;
    for (i = 0; i < 8; i++)
    {
        data <<= 1;
        data |= (i2c_read_bit() ? 1u : 0u);
    }
    /* ACK/NACK */
    if (send_ack) I2C_SDA_LOW();
    else          I2C_SDA_HIGH();
    i2c_delay();
    I2C_SCL_HIGH();
    i2c_delay();
    I2C_SCL_LOW();
    i2c_delay();
    I2C_SDA_HIGH();
    return data;
}

/* 写单个寄存器 */
static uint8_t tca9555_write_reg(uint8_t reg, uint8_t val)
{
    i2c_start();
    if (i2c_write_byte(TCA9555_ADDR_WRITE)) { i2c_stop(); return 1; }
    if (i2c_write_byte(reg))                { i2c_stop(); return 1; }
    if (i2c_write_byte(val))                { i2c_stop(); return 1; }
    i2c_stop();
    return 0;
}

/* 连读 Input Port0 + Input Port1 */
static uint8_t tca9555_read_inputs(uint8_t *port0, uint8_t *port1)
{
    i2c_start();
    if (i2c_write_byte(TCA9555_ADDR_WRITE)) { i2c_stop(); return 1; }
    if (i2c_write_byte(TCA9555_REG_INPUT0)) { i2c_stop(); return 1; }

    i2c_start(); /* Repeated START */
    if (i2c_write_byte(TCA9555_ADDR_READ))  { i2c_stop(); return 1; }

    *port0 = i2c_read_byte(1); /* 读Port0，主机ACK */
    *port1 = i2c_read_byte(0); /* 读Port1，主机NACK */

    i2c_stop();
    return 0;
}

/* ================= 对外接口 ================= */

void TCA9555_InitInputs(void)
{
    /* 上电默认已经是输入，这里显式配置为输入，防止被改成输出 */
    (void)tca9555_write_reg(TCA9555_REG_CONFIG0, 0xFF);
    (void)tca9555_write_reg(TCA9555_REG_CONFIG1, 0xFF);
}

uint8_t TCA9555_ReadOnce(TCA9555_Input_t *out)
{
    uint8_t p0 = 0, p1 = 0;

    if (out == 0) return 1;
    if (tca9555_read_inputs(&p0, &p1) != 0) return 1;

    /* 3个开关：P00~P02 */
    out->switch_raw = (uint8_t)(p0 & 0x07u);

    /* 两个BCD开关：低4位十位，高4位个位 */
    out->bcd_tens = (uint8_t)(p1 & 0x0Fu);
    out->bcd_ones = (uint8_t)((p1 >> 4) & 0x0Fu);

    /* 简单防非法BCD：若某一位 >9，可在这里钳位或报错 */
    if (out->bcd_tens > 9u || out->bcd_ones > 9u)
    {
        return 2; /* BCD非法，可能是旋钮切换中或接线异常 */
    }

    out->bcd_value = (uint8_t)(out->bcd_tens * 10u + out->bcd_ones);

    return 0;
}