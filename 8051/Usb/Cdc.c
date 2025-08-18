
#include "Mcu.h"
#include "Uart.h"
#include "Settings.h"

#define _CTUSB_CDC_C_
#include "Cdc.h"
#undef  _CTUSB_CDC_C_

#define     CDC0_GET_BASE               (USB_ENTITY_DATA_BASE+0x40)
#define     CDC0_SET_BASE               (USB_ENTITY_DATA_BASE+0x40)
#define     CDC0_SET_STATE_BASE         (USB_ENTITY_DATA_BASE+0x40)

void CdcInit(void)
{
    BYTE old_bank;
    
    old_bank = McuReadReg(0x00);
    //for CDC Control
	McuWriteReg(0x00,BANK_CDC);
    //[7:4]:ep_out, [3:0]:ep_in
	McuWriteReg(0x01,0x04);
    //enable interrupt                             
	McuWriteReg(0x02,0x01);
    McuWriteReg(0x00,old_bank);
}

