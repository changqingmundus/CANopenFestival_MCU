#ifndef TCA9555_H
#define TCA9555_H

#include <stdint.h>

/* A2=A1=A0=GND 时：写0x40，读0x41；实际按板子改 */
#define TCA9555_ADDR_WRITE   0x40u
#define TCA9555_ADDR_READ    0x41u

#define TCA9555_REG_INPUT0   0x00u
#define TCA9555_REG_INPUT1   0x01u
#define TCA9555_REG_CONFIG0  0x06u
#define TCA9555_REG_CONFIG1  0x07u

typedef struct
{
    uint8_t switch_raw;   /* P00~P02，bit0~bit2 */
    uint8_t bcd_tens;     /* 十位 0~9 */
    uint8_t bcd_ones;     /* 个位 0~9 */
    uint8_t bcd_value;    /* 0~99 */
} TCA9555_Input_t;

void TCA9555_InitInputs(void);
uint8_t TCA9555_ReadOnce(TCA9555_Input_t *out);

#endif