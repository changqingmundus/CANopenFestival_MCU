/*
? [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip
    software and any derivatives exclusively with Microchip products.
    You are responsible for complying with 3rd party license terms
    applicable to your use of 3rd party software (including open source
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.?
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR
    THIS SOFTWARE.
*/
#include "dee.h"
#include "system.h"
/*
    Main application
*/
#include "encoder.h"
#include "Encoder_Slave.h"
#include "factoryconfig.h"
#include "can_drv.h"
#include "tca9555.h"

extern volatile uint8_t timer_dispatch_pending;
unsigned char nodeID;

TCA9555_Input_t in;

int main(void)
{
    SYSTEM_Initialize();
    DEE_Init();
    Encoder_Init();
    SET_SetInterruptHandler(ClearData_CN_Callback);
    Timer1_TimeoutCallbackRegister(ClearData_Timer_Callback);

    

    /* 你的GPIO/I2C引脚初始化 */
    // board_gpio_init();

    TCA9555_InitInputs();

    if (TCA9555_ReadOnce(&in) == 0)
    {
        uint8_t sw = in.switch_raw;   /* P00~P02 */
        nodeID = in.bcd_value; /* 0~99 */

        (void)sw;
    }
    else
    {
        nodeID = 0x01;
    }

    // unsigned char nodeID = 0x01;
    setNodeId(&Encoder_Slave_Data, nodeID);
    setState(&Encoder_Slave_Data, Initialisation);

    int i = 0;

    while (1)
    {
        /* Timer dispatch: highest priority */
        if (timer_dispatch_pending)
        {
            timer_dispatch_pending = 0;
            TimeDispatch();
        }

        /* Sensor configuration */
        if (i < 2)
        {
            Sensor_PZ_Config();
            i++;

            if (timer_dispatch_pending)
            {
                timer_dispatch_pending = 0;
                TimeDispatch();
            }
        }

        /* CAN receive */
        canReceiveTask();

        if (timer_dispatch_pending)
        {
            timer_dispatch_pending = 0;
            TimeDispatch();
        }

        /* Encoder acquisition */
        Encoder_Read_Data();

        if (timer_dispatch_pending)
        {
            timer_dispatch_pending = 0;
            TimeDispatch();
        }

        /* Encoder speed calculation */
        Encoder_Update_Speed();

        if (timer_dispatch_pending)
        {
            timer_dispatch_pending = 0;
            TimeDispatch();
        }

        /* Update CANopen objects */
        Encoder_Update_To_CANopen();
    }
}