#ifndef _CTUSB_GRAPHIC_INFO_H_
#define _CTUSB_GRAPHIC_INFO_H_

#define LCD_IO_MAX_W		162				//0xA2
#define LCD_IO_MAX_H     	132				//0x84

#define LCD_WIN_MAX_W     	160				//0xA0
#define LCD_WIN_MAX_H     	80				//0x50

#define IMG_MAIN_W          LCD_WIN_MAX_W	//160        
#define IMG_MAIN_H          LCD_WIN_MAX_H	//80              

#define IMG_LOGO_W         	122         	//0x7A    
#define IMG_LOGO_H          52          	//0x34    

#define IMG_TEST_ADDR		0x800000
#define IMG_MAIN_ADDR		0x710000
#define IMG_METER_ADDR		0x720000

//#define IMG_LOGO_ADDR		0x400000
//#define IMG_ICONS_ADDR      0x780000
//#define IMG_METERS_ADDR     0x7A0000

#define IMG_LOGO_ADDR		0x600000
#define IMG_ICONS_ADDR      0x610000
#define IMG_METERS_ADDR     0x620000

#define LCDWIN_UPLEFT_X     (LCD_IO_MAX_W-LCD_WIN_MAX_W)/2		//1
#define LCDWIN_UPLEFT_Y     (LCD_IO_MAX_H-LCD_WIN_MAX_H)/2		//26

//#define LCDWIN_LOWRIGHT_X   (LCD_IO_MAX_W+LCD_WIN_MAX_W)/2-1
//#define LCDWIN_LOWRIGHT_Y   (LCD_IO_MAX_H+LCD_WIN_MAX_W)/2-1
// for version 1
typedef struct _IMAGE_PROPERTY_
{
    WORD        width;      
    WORD        height; 
	BYTE		layer;
	BYTE		type;
	BYTE		frame_count;
	BYTE		time_period;
}IMAGE_PROPERTY, *PIMAGE_PROPERTY;

typedef struct _FRAME_INFO_
{
	DWORD	img_addr;
	DWORD	pal_addr;
	BYTE	bits;
	WORD	colors;
}FRAME_INFO, *PFRAME_INFO;
	
typedef struct _FRAME_PROPERTY_
{
	WORD	win_x0;
	WORD	win_y0;
	BYTE	blend_key;
	BYTE	blend_other;
}FRAME_PROPERTY, *PFRAME_PROPERTY;

//desker++ 250414 for new image/frame structure
typedef struct _FRAME_SOURCE_
{
	DWORD	img_addr;
	DWORD	pal_addr;
}FRAME_SOURCE,*PFRAME_SOURCE;

typedef struct _FRAME_POSITION_
{
    WORD    pos_x;
    WORD    pos_y;
}FRAME_POSITION,*PFRAME_POSITION;

typedef struct _FRAME_BLEND_
{
	BYTE	key;
	BYTE	normal;
}FRAME_BLEND, *PFRAME_BLEND;

// for version 2
typedef struct _GRAPHIC_INFO_
{
    WORD            width;      
    WORD            height; 
    BYTE            format;    //RLC=1/RLA=7
    BYTE            bits;
    WORD            colors;
    BYTE            layer;
    BYTE            count[3];
    FRAME_SOURCE   *psources;
    FRAME_POSITION *ppositions;
    FRAME_BLEND    *pblends;
    
} GRAPHIC_INFO, *PGRAPHIC_INFOO;
 
code FRAME_SOURCE panel00_source[]={
    {0x000030, 0x000CBC,},
};//Panel0/BG Source
code FRAME_POSITION panel00_position[]={
    {0, 0,},
};//Panel0/BG Position
code FRAME_BLEND panel00_blend[]={
    {0, 0,},
};//Panel0/BG Blend

code FRAME_SOURCE panel01_source[]={
    {0x000EEC, 0x000FE0,},
};//Panel0/KHZ Source
code FRAME_POSITION panel01_position[]={
    {119, 11,},
};//Panel0/KHZ Position
code FRAME_BLEND panel01_blend[]={
    {0, 0,},
};//Panel0/KHZ Blend

code FRAME_SOURCE panel02_source[]={
    {0x001210, 0x0013E0,},
    {0x001610, 0x00185C,},
    {0x001A8C, 0x001C4C,},
    {0x001E7C, 0x0020C4,},
    {0x0022F4, 0x0024B0,},
    {0x0026E0, 0x00291C,},
    {0x002B4C, 0x002CB8,},
    {0x002EE8, 0x003108,},
    {0x003338, 0x0034A4,},
    {0x0036D4, 0x0038A8,},
    {0x003AD8, 0x003C20,},
};//Panel2 Source
code FRAME_POSITION panel02_position[]={
    {68, 8,},
};//Panel0/KHZ Position
code FRAME_BLEND panel02_blend[]={
    {0, 0,},
};//Panel0/KHZ Blend

code FRAME_SOURCE panel03_source[]={
    {0x003E50, 0x004050,},
    {0x004280, 0x004488,},
};//Panel03 Source
code FRAME_POSITION panel03_position[]={
    {14, 8,},
};//Panel03/FMT Position
code FRAME_BLEND panel03_blend[]={
    {0, 0,},
};//Panel03/FMT Blend

code FRAME_SOURCE panel04_source[]={
    {0x0046B8, 0x004898,},
    {0x004AC8, 0x004CB0,},
    {0x004EE0, 0x0050DC,},
    {0x00530C, 0x0054FC,},
    {0x00572C, 0x005928,},
    {0x005B58, 0x005D64,},
    {0x005F94, 0x00616C,},
    {0x00639C, 0x0065A0,},
    {0x0067D0, 0x0069C4,},
};//Panel04 Source
code FRAME_POSITION panel04_position[]={
    {14, 59,},
};//Panel04/VOL Position
code FRAME_BLEND panel04_blend[]={
    {0, 0,},
};//Panel04/VOL Blend

code FRAME_SOURCE panel05_source[]={
    {0x006BF4, 0x006D94,},
    {0x006FC4, 0x00716C,},
    {0x00739C, 0x007580,},
    {0x0077B0, 0x007A3C,},
    {0x007C6C, 0x007E1C,},
    {0x00804C, 0x0081F8,},
};//Panel05 Source
code FRAME_POSITION panel05_position[]={
    {85, 28,},
};//Panel05/EQT Position
code FRAME_BLEND panel05_blend[]={
    {0, 0,},
};//Panel05/EQT Blend

code FRAME_SOURCE panel06_source[]={
    {0x008428, 0x008A0C,},
    {0x008C3C, 0x0091F8,},
    {0x009428, 0x0099C8,},
    {0x009BF8, 0x00A1A8,},
    {0x00A3D8, 0x00A964,},
    {0x00AB94, 0x00B128,},
};//Panel06 Source
code FRAME_POSITION panel06_position[]={
    {14, 30,},
};//Panel06/EQG Position
code FRAME_BLEND panel06_blend[]={
    {0, 0,},
};//Panel06/EQG Blend

code FRAME_SOURCE panel07_source[]={
    {0x000030, 0x00058C,},
    {0x0007BC, 0x000D24,},
    {0x000F54, 0x0014AC,},
    {0x0016DC, 0x001C28,},
    {0x001E58, 0x0023A4,},
    {0x0025D4, 0x002AF8,},
    {0x002D28, 0x00325C,},
    {0x00348C, 0x0039D0,},
    {0x003C00, 0x004140,},
    {0x004370, 0x0048A8,},
    {0x004AD8, 0x00500C,},
    {0x00523C, 0x005758,},
    {0x005988, 0x005EA0,},
    {0x0060D0, 0x006608,},
    {0x006838, 0x006D68,},
    {0x006F98, 0x0074C8,},
    {0x0076F8, 0x007C18,},
    {0x007E48, 0x008324,},
    {0x008554, 0x008A30,},
    {0x008C60, 0x009170,},
    {0x0093A0, 0x0098AC,},
    {0x009ADC, 0x009FF4,},
    {0x00A224, 0x00A754,},
    {0x00A984, 0x00AEAC,},
    {0x00B0DC, 0x00B620,},
    {0x00B850, 0x00BD68,},
    {0x00BF98, 0x00C4A0,},
    {0x00C6D0, 0x00CBD4,},
    {0x00CE04, 0x00D324,},
    {0x00D554, 0x00DA90,},
    {0x00DCC0, 0x00E1F0,},
    {0x00E420, 0x00E948,},
    {0x00EB78, 0x00F098,},
    {0x00F2C8, 0x00F800,},
    {0x00FA30, 0x00FF70,},
    {0x0101A0, 0x0106CC,},
    {0x0108FC, 0x010E10,},
    {0x011040, 0x01154C,},
    {0x01177C, 0x011CB0,},
    {0x011EE0, 0x01240C,},
    {0x01263C, 0x012B68,},
    {0x012D98, 0x0132D4,},
    {0x013504, 0x013A40,},
    {0x013C70, 0x0141B8,},
    {0x0143E8, 0x01492C,},
    {0x014B5C, 0x0150A4,},
    {0x0152D4, 0x015818,},
    {0x015A48, 0x015F7C,},
    {0x0161AC, 0x0166F4,},
    {0x016924, 0x016E70,},
    {0x0170A0, 0x0175E4,},
    {0x017814, 0x017D58,},
    {0x017F88, 0x0184CC,},
    {0x0186FC, 0x018C38,},
    {0x018E68, 0x0193BC,},
};//Panel7 Source

code FRAME_POSITION panel07_position[]={
    {85, 28,},
};//Panel07/Position
code FRAME_BLEND panel07_blend[]={
    {0, 0,},
};//Panel07/Blend

code FRAME_SOURCE panel08_source[]={
    {0x000030, 0x0004E8,},
};//Pane08/Source
code FRAME_POSITION panel08_position[]={
    {20, 16,},
};//Pane08/Position
code FRAME_BLEND panel08_blend[]={
    {0x00, 0x00,},
    {0x07, 0x07,},
    {0x0F, 0x0F,},
    {0x17, 0x17,},
    {0x1F, 0x1F,},
    {0x27, 0x27,},
    {0x2F, 0x2F,},
    {0x37, 0x37,},
    {0x3F, 0x3F,},
};//Panel08/Blend
code DWORD images_addr_table[] = {
    IMG_ICONS_ADDR,
    IMG_ICONS_ADDR,
    IMG_ICONS_ADDR,
    IMG_ICONS_ADDR,
    IMG_ICONS_ADDR,
    IMG_ICONS_ADDR,
    IMG_ICONS_ADDR,

    IMG_METERS_ADDR,
    IMG_METERS_ADDR,

    IMG_LOGO_ADDR,
    IMG_LOGO_ADDR,
};

#define     PANEL_MAX_COUNT          (sizeof(images_addr_table)/sizeof(WORD))

code GRAPHIC_INFO graphic_info_table[]={
    //W,    H,    fmt,bits,colors,  layer,  counts[] for source/pos/blend  
    {160,   80,     7,  8,  256,    0,      {1,1,1},    panel00_source,  panel00_position, panel00_blend},  //background
    { 26,   15,     7,  8,  256,    0,      {1,1,1},    panel01_source,  panel01_position, panel01_blend},  //khz
    { 47,   21,     7,  8,  256,    0,      {11,1,1},   panel02_source,  panel02_position, panel02_blend},  //pcm/dsd
    { 42,   21,     7,  8,  256,    0,      {2,1,1},    panel03_source,  panel03_position, panel03_blend},  //freq  
    { 67,   13,     7,  8,  256,    0,      {9,1,1},    panel04_source,  panel04_position, panel04_blend},  //band
    { 58,   31,     7,  8,  256,    0,      {6,1,1},    panel05_source,  panel05_position, panel05_blend},  //set
    { 68,   28,     7,  8,  256,    0,      {6,1,1},    panel06_source,  panel06_position, panel06_blend},  //vol

    { 58,   44,     7,  8,  256,    0,      {55,1,1},   panel07_source,  panel07_position, panel07_blend},  //meter
    { 58,   44,     7,  8,  256,    1,      {55,1,1},   panel07_source,  panel07_position, panel07_blend},

    { 122,  52,     7,  8,  256,    0,      {1,1,9},    panel08_source,  panel08_position, panel08_blend},
    { 122,  52,     7,  8,  256,    1,      {1,1,9},    panel08_source,  panel08_position, panel08_blend},
};

//desker..    
    
code IMAGE_PROPERTY main_image_property={
	160,		    //width
	80,			    //height
	0x00,			//single image(b4=0)+layer 0
	7,			    //type:RLA(7)
	1,			    //frames
	0,			    //ms
};

code FRAME_INFO main_frame_info[]={
	{0x30,	0,      16,     0,},            //img_addr,pal_addr,bits,colors
};

code FRAME_PROPERTY main_frame_property[]={
	{0,     0,      0x00,       0x00,},     //x,y,blend_key,blend_img
};

code IMAGE_PROPERTY logo_image_property={
	122,		//width
	52,			//height
	0x21,		//layer(b0)+single image(b4=0)+blend(b5=1)
	7,			//type:RLA(7)
	32,			//frames
	50,			//ms
};

code FRAME_INFO logo_frame_info[]={
	{0x30,      0x4E8,	8,  256,},      //img_addr,pak_addr,bits,colors
};

code FRAME_PROPERTY logo_frame_property[]={
	{0,		0,		0x00,	0x00,},		//0
	{1,		1,		0x00,	0x00,},		//1
	{2,		2,		0x00,	0x00,},		//2
	{3,		3,		0x00,	0x00,},
	{4,		4,		0x00,	0x00,},
	{5,		5,		0x00,	0x00,},
	{6,		6,		0x00,	0x00,},
	{7,		7,		0x00,	0x00,},
	{8,		8,		0x00,	0x00,},
	{9,	    9,		0x00,	0x00,},
	{10,	10,		0x00,	0x00,},
	{11,	11,		0x00,	0x00,},
	{12,	12,		0x00,	0x00,},
	{13,	13,		0x00,	0x00,},
	{14,	14,		0x00,	0x00,},
	{15,	15,		0x00,	0x00,},
	{16,	16,		0x03,	0x03,},
	{17,	16,		0x07,	0x07,},
	{18,	16,		0x0B,	0x0B,},
	{19,	16,		0x0F,	0x0F,},
	{20,	16,		0x13,	0x13,},
	{20,	16,		0x17,	0x17,},
	{20,	16,		0x1B,	0x1B,},
	{20,	16,		0x1F,	0x1F,},
	{20,	16,		0x23,	0x23,},
	{20,	16,		0x27,	0x27,},
	{20,	16,		0x2B,	0x2B,},
	{20,	16,		0x2F,	0x2F,},
	{20,	16,		0x33,	0x33,},
	{20,	16,		0x37,	0x37,},
	{20,	16,		0x3B,	0x3B,},
	{20,	16,		0x3F,	0x3F,},
};

code IMAGE_PROPERTY meter_image_property={
	58,		    //width
	44,			//height
	//0x10,		//layer(b0)+multiple image(b4=1)+blend(b5)
	0x11,		//layer(b0)+multiple image(b4=1)+blend(b5)
	7,			//type:RLA(7)
	55,			//frames
	50,			//ms
};

code FRAME_INFO meter_frame_info[]={
	{	0x30,	  0x58c,		8,		  256,},  
	{   0x7bc,	  0xd24,        8,        256,},
    {   0xf54,    0x14ac,       8,        256,},
    {   0x16dc,   0x1c28,       8,        256,},
    {   0x1e58,   0x23a4,       8,        256,},
    {   0x25d4,   0x2af8,       8,        256,},
    {   0x2d28,   0x325c,       8,        256,},
    {   0x348c,   0x39d0,       8,        256,},
    {   0x3c00,   0x4140,       8,        256,},
    {   0x4370,   0x48a8,       8,        256,},
    {   0x4ad8,   0x500c,       8,        256,},
    {   0x523c,   0x5758,       8,        256,},
    {   0x5988,   0x5ea0,       8,        256,},
    {   0x60d0,   0x6608,       8,        256,},
    {   0x6838,   0x6d68,       8,        256,},
    {   0x6f98,   0x74c8,       8,        256,},
    {   0x76f8,   0x7c18,       8,        256,},
    {   0x7e48,   0x8324,       8,        256,},
    {   0x8554,   0x8a30,       8,        256,},
    {   0x8c60,   0x9170,       8,        256,},
    {   0x93a0,   0x98ac,       8,        256,},
    {   0x9adc,   0x9ff4,       8,        256,},
    {   0xa224,   0xa754,       8,        256,},
    {   0xa984,   0xaeac,       8,        256,},
    {   0xb0dc,   0xb620,       8,        256,},
    {   0xb850,   0xbd68,       8,        256,},
    {   0xbf98,   0xc4a0,       8,        256,},
    {   0xc6d0,   0xcbd4,       8,        256,},
    {   0xce04,   0xd324,       8,        256,},
    {   0xd554,   0xda90,       8,        256,},
    {   0xdcc0,   0xe1f0,       8,        256,},
    {   0xe420,   0xe948,       8,        256,},
    {   0xeb78,   0xf098,       8,        256,},
    {   0xf2c8,   0xf800,       8,        256,},
    {   0xfa30,   0xff70,       8,        256,},
    {   0x101a0,  0x106cc,      8,        256,},
    {   0x108fc,  0x10e10,      8,        256,},
    {   0x11040,  0x1154c,      8,        256,},
    {   0x1177c,  0x11cb0,      8,        256,},
    {   0x11ee0,  0x1240c,      8,        256,},
    {   0x1263c,  0x12b68,      8,        256,},
    {   0x12d98,  0x132d4,      8,        256,},
    {   0x13504,  0x13a40,      8,        256,},
    {   0x13c70,  0x141b8,      8,        256,},
    {   0x143e8,  0x1492c,      8,        256,},
    {   0x14b5c,  0x150a4,      8,        256,},
    {   0x152d4,  0x15818,      8,        256,},
    {   0x15a48,  0x15f7c,      8,        256,},
    {   0x161ac,  0x166f4,      8,        256,},
    {   0x16924,  0x16e70,      8,        256,},
    {   0x170a0,  0x175e4,      8,        256,},
    {   0x17814,  0x17d58,      8,        256,},
    {   0x17f88,  0x184cc,      8,        256,},
    {   0x186fc,  0x18c38,      8,        256,},
    {   0x18e68,  0x193bc,      8,        256,},
};

code FRAME_PROPERTY meter_frame_property[]={
	{86,    27,		0x00,	0x00,},		//0
};
#endif
