#include "Reg51.h"
#include "Mcu.h"
#include "Settings.h"
#include "Uart.h"
#include "Hid.h"

#define _CTUSB_GPIO_C_
#include "Gpio.h"
#undef  _CTUSB_GPIO_C_

#define  PRINT_GPIO_COMMON              1

#if (PRINT_GPIO_COMMON)
#define DBGPRINT_GPIO_COMMON(_FMT_,_X_)          printf(_FMT_,_X_)
#else
#define DBGPRINT_GPIO_COMMON(_FMT_,_X_)         
#endif

#if (HID_GPIO_KEY==1)
// Default GPIO On: A5/A2(0x24) B4-B0(0x1F)
//    McuWriteReg(0x08,0x24);
//    McuWriteReg(0x10,0x1F);
//  I2c Slave(1/0), I2c Master (4/3), pwm1/pwm0 (5/2), UART (7/6)
//    McuWriteReg(0x10,0x24);
// Default Input
//    McuWriteReg(0x0A,0xFF);
//    McuWriteReg(0x12,0xFF);
void GpioInit(void)
{
    BYTE old_bank;           
    old_bank = McuReadReg(0x00);
#if(FPGA_ONLY)
    McuWriteReg(0x00,BANK_MISC1);   //BANK_MISC1:0x02
    //test keys in FPGA
    //[3]:enable [2:0]:0-7/K1-8
    McuWriteReg(0x26,0x98);         //K1:GPIO/PB1(9:1001) K0:GPIO/PB0(1000)
    McuWriteReg(0x27,0xBA);         //K3:GPIO/PB3(B:1011) K2:GPIO/PB2(1000)
    McuWriteReg(0x0A,0x00);         //PB0-3:KEY
#endif
    McuWriteReg(0x00,old_bank);
}

// KEY: BANK00[D7:DA]   REG_DC: 5/hold 0/idle  
// b0: single-click
// b1: double-click
// b2: hold
// b3: click&hold
BYTE GpioToHidStatus(void)
{
	BYTE old_bank, status[3], state=0, ret_status=0;
	old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_MISC);
    // for Vol-Up
    status[0] = McuReadReg(0xD7);
    // for Vol-Down
    status[1] = McuReadReg(0xD8);
    // for Play/Pause
    status[2] = McuReadReg(0xD9);
    
    //key state : 0/idle
    state = McuReadReg(0xDC);
    
    if(status[2]&0x01)         
        ret_status |= BIT2;
    else if (status[0])
    {
        ret_status |= BIT0;
    }
    else if (status[1])
    {
        ret_status |= BIT1;
    }
    
    if(ret_status&BIT2)
    {
        McuWriteReg(0xD7,0x00);
        McuWriteReg(0xD8,0x00);
        McuWriteReg(0xD9,0x00);
    }
    else if ((ret_status&(BIT0|BIT1))&&state==0)
    {
        McuWriteReg(0xD7,0x00);
        McuWriteReg(0xD8,0x00);
        McuWriteReg(0xD9,0x00);
    }
    McuWriteReg(0x00, old_bank);
    return ret_status;
}
#endif