#ifndef _CTUSB_GRAPHIC_H_
#define _CTUSB_GRAPHIC_H_

//#define BANK_GPU            0x30
#define LCD_COMMAND         0x00
#define LCD_DATA            0x01

#define FLAG_GPU_R6A_PALLETE        0x10
#define FLAG_GPU_R55_LCD_CMD        0x40
#define FLAG_GPU_R38_LCD_IMG        0x80       

typedef struct _POINT_INFO_
{
    WORD    x;
    WORD    y;
}POINT_INFO, *PPOINT_INFO;

typedef struct _IMAGE_INFO_
{
    DWORD       img_addr;   //Image flash addr
    DWORD       pal_addr;   //Palette flash addr
    WORD        line_offset;
    WORD        width;      
    WORD        height;     
    BYTE        blend_key;
    BYTE        blend_nokey;
    POINT_INFO  start;
    struct {
        WORD    id          :2; 
        WORD    colors      :9; //palette colors <=256
        WORD    flags       :5;
    }layer;
    struct {
        BYTE    type        :3; //0/1/7 RAW/RLC/RLA 
        BYTE    bits        :5; //1/2/4/8/16
    }format;
}IMAGE_INFO, *PIMAGE_INFO;

typedef struct _WORK_ZONE_INFO_
{
    WORD        width;
    WORD        height;
    POINT_INFO  start;
}WORK_ZONE_INFO, *PWORK_ZONE_INFO;
    
#ifdef	_CTUSB_GRAPHIC_C_
    IMAGE_INFO              gpu_img={0};	
    WORK_ZONE_INFO          gpu_zone={0};	
#else
    extern IMAGE_INFO       gpu_img;	
    extern WORK_ZONE_INFO   gpu_zone;	
#endif 
void GpuConfig(void);
BYTE GpuCheckStatus();
void LcdInit(void);
void LcdSpiWrite(BYTE type, BYTE value);
void GpuInit(void);
void GpuSetLayer(void);
void GpuSetDisplay(void);
void GpuShowResult(BYTE flags);
void GpuSetFrame(BYTE index);
void GpuSetFrameInfo(BYTE type, BYTE index);
void GpuClearStatus(void);
void GpuSetFrameInfoX(BYTE panel, BYTE frame);

#endif
