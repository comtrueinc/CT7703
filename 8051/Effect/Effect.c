#include "Mcu.h"
#include "Uart.h"
#define _CTUSB_EFFECT_C_
#include "effect.h"
#undef  _CTUSB_EFFECT_C_ 
#include "graphic.h"
#include "sound.h"
#include "audio.h"

#define PRINT_EFFECT_COMMON          0
#if (PRINT_EFFECT_COMMON)
#define DBGPRINT_EFFECT_COMMON(_FMT_,_X_)           printf(_FMT_,_X_)
#else
#define DBGPRINT_EFFECT_COMMON(_FMT_,_X_)         
#endif

#define EFFECT_LOGO_FLAGS     0x03
#define EFFECT_INIT_FLAGS     0x03

void EffectInit(void)
{
    SoundInit();
    SoundPlay(4);
    
    GpuInit();
    GpuSetFrameInfoX(0,0);
    GpuShowResult(1);
    effect.test_count = 0;  //for cycling
    effect.frame_count = 0;
    effect.frame_period = 500; //50ms
    effect.state = STATE_EFFECT_LOGO;
    //effect.state = STATE_EFFECT_INIT;
    //effect.state = STATE_EFFECT_NONE;
    //timer_count=0;
}    

void EffectHandler(void)
{
    if(GpuCheckStatus())
        effect.flags |= 0x01;
    if(timer_count> effect.frame_period)     //500=50ms
    //if(timer_count> effect.frame_period)     //500=50ms
        effect.flags |= 0x02;
    if(SoundCheckStatus())
        effect.flags |= 0x04;
    
    EffectStateMachine();
/*        
    if((effect.flags&0x11)==0xff)
    //if((effect.flags&0x11)==0x11 && effect.frame_count<70)
    {
        effect.flags &=~0x11;
        timer_count=0;
        printf("f0:%x\r\n",effect.frame_count);
        if(effect.frame_count<32)
        {
            if(GpuCheckStatus()&0x80){
                GpuSetFrameInfo(1,effect.frame_count);     //1:for logo+main
                GpuShowResult(3);
            }
        }
        else if (effect.frame_count<64)
        {
            if(GpuCheckStatus()&0x80){
                GpuSetFrameInfo(2,effect.frame_count-20);
                GpuShowResult(1);
            }
        }
        else if (effect.frame_count==64)
        {
            if(GpuCheckStatus()&0x80){
                GpuSetFrameInfo(0,0);
                GpuShowResult(1);
            }
        }
        //if(effect.frame_count<70) 
        effect.frame_count++;
    }
    if((effect.flags&0x02)==0xff)
    //if((effect.flags&0x02)==0x02)
    {
        effect.flags &=~0x02;
        printf("s0:%x\r\n",effect.sound_count);
        if(effect.sound_count<4)
            SoundPlay(effect.sound_count);
        else
        {
            SoundClearStatus();
        }
        if(effect.sound_count<8)
            effect.sound_count++;
            
            
    }
*/
}

BYTE EffectGetVolume(void)
{
    BYTE old_bank, value0, value1, ret_value;
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00,BANK_DAC0);
    value0 = McuReadReg(0x06);
    value1 = McuReadReg(0x08);
    ret_value = value0;
    McuWriteReg(0x00,old_bank);
    return ret_value;
}

BYTE EffectGetEnergy(void)
{
    BYTE old_bank, value0, value1, ret_value;
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00,BANK_MISC);
    value0 = McuReadReg(0xE0)&0x7F;
    value1 = McuReadReg(0xE1)&0x7F;    
    ret_value = (value0+value1+1)/2;    
    McuWriteReg(0x07,0x01);
    McuWriteReg(0xE0,0x80);
    McuWriteReg(0xE1,0x80);
    McuWriteReg(0x00,old_bank);
    return ret_value;   
}
void EffectStateMachine(void)
{
    switch(effect.state)
    {
        case STATE_EFFECT_IDLE:
            
            if(effect.flags&0x10)
            {
                effect.flags &=~0x10;
                effect.state = STATE_EFFECT_FREQ;
            }
            else if(effect.flags&0x20)
            {
                effect.flags &=~0x20;
                effect.state = STATE_EFFECT_VOLUME;
            }
            else if(au.stream[0].ready)
            {
                effect.frame_count = 0;
                effect.state = STATE_EFFECT_ENERGY;
            }
            
            if(effect.test_count>0)
            {
                effect.frame_count = 0;
                effect.state = STATE_EFFECT_RESTART;
                effect.test_count--;
            }
            
            break;
        case STATE_EFFECT_LOGO:
            if((effect.flags&EFFECT_LOGO_FLAGS)==EFFECT_LOGO_FLAGS)
            //if((effect.flags&0x01)==0x01)
            {
                if (effect.frame_count<EFFECT_LOGO_COUNT)
                {
                    BYTE panel, frame, layer;
                    //printf("t:%x\r\n",HIBYTE(timer_count));
                    //printf("flag:%x",effect.flags);
                    effect.flags &=~EFFECT_LOGO_FLAGS;
                    timer_count = 0;
                    //printf("->%x\r\n",effect.flags);
                    panel = effect_logo_flow[effect.frame_count].panel;
                    frame = effect_logo_flow[effect.frame_count].frame;
                    layer = effect_logo_flow[effect.frame_count].layer;
                    GpuSetFrameInfoX(panel,frame);     
                    GpuShowResult(layer);
                    effect.frame_count++;
                    //printf("STATE_EFFECT_LOGO:%x\r\n",effect.frame_count);
                    DBGPRINT_EFFECT_COMMON("STATE_EFFECT_LOGO:%x\r\n",effect.frame_count);
                
                }
                else
                {
                    effect.frame_count = 0;
                    effect.frame_period = 20; //2ms
                    effect.state = STATE_EFFECT_INIT;
                    DBGPRINT_EFFECT_COMMON(">>STATE_EFFECT_INIT:%x\r\n",effect.frame_count);
                }
            }
            break;
        case STATE_EFFECT_INIT:
            //if((effect.flags&0x01)==0x01)
            if((effect.flags&EFFECT_INIT_FLAGS)==EFFECT_INIT_FLAGS)
            {
                if(effect.frame_count<EFFECT_INIT_COUNT)
                {
                    BYTE panel, frame, layer;
                    effect.flags &=~EFFECT_INIT_FLAGS;
                    timer_count = 0;
                    panel = effect_init_flow[effect.frame_count].panel;
                    frame = effect_init_flow[effect.frame_count].frame;
                    layer = effect_init_flow[effect.frame_count].layer;
                    GpuSetFrameInfoX(panel,frame);     
                    GpuShowResult(layer);
                    effect.frame_count++;
                    DBGPRINT_EFFECT_COMMON("STATE_EFFECT_INIT:%x\r\n",effect.frame_count);
                }
                else
                {
                    effect.frame_count = 0;
                    effect.state = STATE_EFFECT_IDLE;
                    DBGPRINT_EFFECT_COMMON(">>STATE_EFFECT_IDLE:%x\r\n",effect.frame_count);
                }
            }
            break;
         case STATE_EFFECT_RESTART:
            //if(effect.flags&0x01)
            if((effect.flags&EFFECT_LOGO_FLAGS)==EFFECT_LOGO_FLAGS)
            {
                effect.flags &=~EFFECT_LOGO_FLAGS;
                timer_count = 0;
                effect.frame_period = 500; //20ms
                GpuSetFrameInfoX(0,0);     
                GpuShowResult(1);
                effect.state = STATE_EFFECT_LOGO;
                DBGPRINT_EFFECT_COMMON(">>STATE_EFFECT_LOGO:%x\r\n",effect.frame_count);
            }
            if(effect.flags&0x04)
            {
                SoundPlay(4);
            }
            break;    
       case STATE_EFFECT_FREQ:
            if(effect.flags&0x01)
            {
                BYTE frame;
                if (au.stream[0].freq<10)
                    frame = 9-au.stream[0].freq;
                else
                    frame = 8;
                GpuSetFrameInfoX(2,frame);     
                GpuShowResult(1);
                effect.state = STATE_EFFECT_TYPE;
                DBGPRINT_EFFECT_COMMON("STATE_EFFECT_FREQ:%x\r\n",frame);
            }
            break;    
        case STATE_EFFECT_TYPE:
            if(effect.flags&0x01)
            {
                BYTE frame;
                frame= (au.stream[0].type==3)?0:1;
                GpuSetFrameInfoX(3,frame);     
                GpuShowResult(1);
                effect.state = STATE_EFFECT_IDLE;
                DBGPRINT_EFFECT_COMMON("STATE_EFFECT_TYPE:%x\r\n",frame);
            }
            break;    
        case STATE_EFFECT_VOLUME:
            if(effect.flags&0x01)
            {
                BYTE value, frame;
                value = EffectGetVolume();
                if(value==0)
                    frame=8;
                else if(value==0xFF)
                    frame=0;
                else if (value>70)
                    frame=1;
                else
                    frame = 7-value/10;
                
                GpuSetFrameInfoX(4,frame);     
                GpuShowResult(1);
                effect.state = STATE_EFFECT_IDLE;
                DBGPRINT_EFFECT_COMMON("STATE_EFFECT_VOLUME:%x\r\n",frame);
            }
            break;    
        case STATE_EFFECT_ENERGY:
            if(effect.flags&0x01)
            {
                BYTE value, frame;
                effect.flags &=~0x01;
                value = EffectGetEnergy();
                frame= (value>54)?54:value;
                GpuSetFrameInfoX(7,frame);     
                GpuShowResult(1);
                effect.state = STATE_EFFECT_IDLE;
            }
            break;    
        default:
            break;
    }
}


