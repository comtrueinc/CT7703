#include "Mcu.h"
#include "Uart.h"
#define _CTUSB_SOUND_C_
#include "Sound.h"
#undef  _CTUSB_SOUND_C_ 

void SoundInit(void)
{
    BYTE old_bank;
    old_bank = McuReadReg(0x00);    
    //McuWriteReg(0x00, 0x01);
    McuWriteReg(0x00, BANK_CLOCK);    
    McuWriteRegMask(0x29,0x01,0x01);   //[0]: 0: record/listen, 1:sound effect 
    
    McuWriteReg(0x00, BANK_DAC0);
    McuWriteRegMask(0x19,0x00,0x01);   //[0]: 0/1 unmute/mute wave output
    McuWriteReg(0x00, old_bank);
}
void SoundPlay(BYTE index)
{
    BYTE old_bank,type;
    DWORD addr,len;
    
    type = sound_table[index].type;
    addr = sound_table[index].addr;
    len  = sound_table[index].len;
    
    SoundClearStatus();

    old_bank = McuReadReg(0x00); 
    McuWriteReg(0x00, BANK_SOUND);
    McuWriteReg4(0x02,addr);
    McuWriteReg3(0x06,len);
    //type/09[0]:1 adpcm
    McuWriteRegMask(0x09,type,0x01);            
    
    McuWriteRegMask(0x01,0x01,0x01);    
    McuWriteReg(0x00, old_bank);
}

BYTE SoundCheckStatus(void)
{
    BYTE old_bank, result;
    old_bank = McuReadReg(0x00); 
    McuWriteReg(0x00, BANK_SOUND);
    result = McuReadReg(0x0A);
    McuWriteReg(0x00, old_bank);
    return result;
}
void SoundClearStatus(void)
{
    BYTE old_bank;
    old_bank = McuReadReg(0x00); 
    McuWriteReg(0x00, BANK_SOUND);
    McuWriteReg(0x0A, 0x00);
    McuWriteReg(0x00, old_bank);
}

