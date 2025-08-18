#ifndef _CTUSB_SOUND_H_
#define _CTUSB_SOUND_H_
    
#define SOUND_TYPE_PCM      0
#define SOUND_TYPE_ADPCM    1

#ifdef	_CTUSB_SOUND_C_
typedef struct _SOUND_INFO_
{
    BYTE        type;
    DWORD       addr;       //Sound flash addr
    DWORD       len;
}SOUND_INFO, *PSOUND_INFO;
    
code SOUND_INFO sound_table[]={
	{1, 0x080040,   0x010000,},     //adpcm
	{1, 0x0C0040,   0x030000,},     //adpcm
	{0, 0x20002C,   0x0C0000,},     //pcm(.wav)
	{0, 0x30002C,   0x0C0000,},     //pcm(.wav)
	{0, 0x10002C,   0x0D0000,},     //pcm(.wav)
};
#endif

void SoundInit(void);
void SoundPlay(BYTE index);
BYTE SoundCheckStatus(void);
void SoundClearStatus(void);
#endif
