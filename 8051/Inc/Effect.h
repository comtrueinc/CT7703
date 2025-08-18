#ifndef _CTUSB_EFFECT_H_
#define _CTUSB_EFFECT_H_
    
enum {
    STATE_EFFECT_NONE       =   0x00,
    STATE_EFFECT_IDLE       =   0x01,
    STATE_EFFECT_LOGO       =   0x02,
    STATE_EFFECT_INIT       =   0x03,
    STATE_EFFECT_RESTART    =   0x04,

    STATE_EFFECT_TYPE       =   0x11,
    STATE_EFFECT_FREQ       =   0x12,
    STATE_EFFECT_VOLUME     =   0x13,
    STATE_EFFECT_ENERGY     =   0x14,
};

typedef struct _EFFECT_GOLBAL_INFO_
{
    BYTE                flags;
    BYTE                state;
    BYTE                frame_count;
    WORD                frame_period;
    BYTE                sound_count;
    WORD                test_count;
}EFFECT_GOLBAL_INFO, *PEFFECT_GOLBAL_INFO;	

typedef struct _EFFECT_STATE_INFO_
{
    BYTE    panel;
    BYTE    frame;
    BYTE    layer;
} EFFECT_STATE_INFO, *PEFFECT_STATE_INFO;

#ifdef	_CTUSB_EFFECT_C_    
code EFFECT_STATE_INFO effect_init_flow[]={
//    {0,     0,      1,},
    {3,     0,      1,},
    {2,     10,     1,},
    {1,     0,      1,},
    {4,     0,      1,},
    {5,     0,      1,},
    {6,     0,      1,},
    {7,     0,      1,},
};

#define EFFECT_INIT_COUNT   sizeof(effect_init_flow)/sizeof(EFFECT_STATE_INFO)


code EFFECT_STATE_INFO effect_logo_flow[]={
//    {0,     0,      1,},
    {10,    0,      3,},
    {10,    1,      3,},
    {10,    2,      3,},
    {10,    3,      3,},
    {10,    4,      3,},
    {10,    5,      3,},
    {10,    6,      3,},
    {10,    7,      3,},
    {10,    8,      3,},
};
#define EFFECT_LOGO_COUNT   sizeof(effect_logo_flow)/sizeof(EFFECT_STATE_INFO)

#endif

#ifdef	_CTUSB_EFFECT_C_
    EFFECT_GOLBAL_INFO      effect={0};
#else
    extern EFFECT_GOLBAL_INFO   effect;	
#endif 

void EffectHandler(void);
void EffectInit(void);
BYTE EffectGetVolume(void);
BYTE EffectGetEnergy(void);
void EffectStateMachine(void);
#endif
