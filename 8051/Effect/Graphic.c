#include "Mcu.h"
#include "Uart.h"
#define _CTUSB_GRAPHIC_C_
#include "Graphic.h"
#include "Graphic_info.h"
#undef  _CTUSB_GRAPHIC_C_ 

void LcdSpiWrite(BYTE type, BYTE value)
{
    BYTE old_bank, count;
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_GPU);
    
    //[2:0]:QSPI write interface mode. 
    //000:1-bit mode; 
    //100:dual_output (bus width: cmd:1bit, addr:1bit, data:2bit); 
    //101:dual_io         (bus width: cmd:1bit, addr:2bit, data:2bit); (N.A. IN THIS PORJECT.)
    //110:quad_output(bus width: cmd:1bit, addr:1bit, data:4bit);
    //111:quad_io        (bus width: cmd:1bit, addr:4bit, data:4bit);"
    //McuWriteRegMask(0x82,0x00,0x07);     

    //[3]   0: command is transmitted in the current transaction.
    //      1: data is transmitted in the current transaction."
    if(type==LCD_COMMAND)
        McuWriteRegMask(0x8A,0x00,0x08);  
    else
        McuWriteRegMask(0x8A,0x08,0x08);  
        
    //REG_GPU_STATUS REG 0x55[6]: status_lcdramFull (read only) 
    McuWriteRegMask(0x55,0x00,0x40);

    //[4]   1:enable mcu can access lcdpanel, when lcd panel interface is qspi
    McuWriteRegMask(0x6C,0x10,0x10);     
        
    //McuWriteRegMask(0x8A,(type==0x01)?0x08:0x00,0x08);     

    //GPU base +250: cmd 
    McuWriteReg(0xFA,value);
    
    //REG_LCD_QSPI_CMD
    //QSPI command to be issued.
    //02h: single-bit write.
    //A2h: 1-bit address and 2-bit data write.
    //32h: 1-bit address and 4-bit data write.
    //38h: 4-bit address and 4-bit data write.
    //0Bh: single-bit read."
    //McuWriteReg(0x81,0x02);
    
    //Go

    //reg_qspi_wdata_size
    //McuWriteRegMask(0x80,0x00,0x10);
    
    //Reg38 [4]:write image to panel
    //      [5]:mcu write command to qspi panel
    //McuWriteRegMask(0x38,0x20,0x20);
    McuWriteRegMask(0x38,0x20,0x20);

    //McuWriteRegMask(0x6C,0x00,0x10);     
    //wait for finished
    for(count=0;count<200;count++)
    {
        //if (McuReadReg(0x55)&0x40)
        if (McuReadReg(0x55)&FLAG_GPU_R55_LCD_CMD)
            break;
        Delay100us(1);
    }
    if (count>=200){
        printf("timeout for lcd cmd...(%x,",type);
        printf("%x)\r\n",value);
        gpu_img.layer.flags |=0x01;
    }

    //=== set LCD SPI data mode by default===
    McuWriteRegMask(0x8A,0x08,0x08);         //[3]: 0/1 cmd/data mode  
    
    //Reg6C[4]   0:disable mcu can access lcdpanel, when lcd panel interface is qspi
	//CLEAR_BIT(REG_GPU_CTRL,4);
    McuWriteRegMask(0x6C,0x00,0x10);     
    
    McuWriteReg(0x00, old_bank);
    /* go procedure
	//=== set LCD QSPI to 1-1-1 mode ===
	hw_regs[REG_LCD_QSPI_WR_MODE]=0x00;		// set QSPI WR interface to 1-1-1 mode
	hw_regs[REG_LCD_QSPI_CMD]=0x02;				// 1-1-1 write command, according to ST77916 datasheet

	//=== clear status_mcuwrlcd_finish bit ===
	CLEAR_BIT(REG_GPU_STATUS,6);
	
	//=== clear "reg_qspi_wdata_size_is_zero" bit ===
	CLEAR_BIT(REG_LCD_QSPI_CTRL0,4);
	
	//=== set mcuwrlcd_go bit ===
	SET_BIT(REG_GO_CTRL,5);
	
	//=== wait for status_mcuwrlcd_finish=1 ===
	tempc=0;
	while(tempc==0)
	{
			tempc = hw_regs[REG_GPU_STATUS] & 0x40;
	}
	
	//=== clear MCULCD bit to end "MCU access LCD QSPI port" ===
	CLEAR_BIT(REG_GPU_CTRL,4);
    */   
}

void GpuConfig(void)
{
    BYTE old_bank;
    old_bank = McuReadReg(0x00);
    //McuWriteReg(0x00, 0x20);
    //McuWriteRegMask(0x02,0x01,0x01);

//    McuWriteReg(0x00, BANK_CLOCK);
//    McuWriteReg(0x02,0x12);         //

    McuWriteReg(0x00, BANK_GPU);
    //Set GPU spi1(lcd)/spi0(flash) clock  
    McuWriteReg(0x01,0x33);         //[7:4]:3 (spi1=80MHz/4=20MHz) [3:0]:3 (spi0=80MHz/4=20MHz) 
    
    //set LCD interface to QSPI+4-wire mode 
    //REG_LCD_IF_CTRL:0x79 
    McuWriteRegMask(0x79,0x01,0x01);         //[0]:0/8080, 1/qspi
    //0x8A:[2:1]=11
    McuWriteRegMask(0x8A,0x06,0x06);         //[1]:enable lcd-spi [2]:4-wire mode  
        
    //=== set LCD SPI data mode ===
    //McuWriteRegMask(0x8A,0x08,0x08);         //[3]: 0/1 cmd/data mode  
    //=== clear MCULCD bit to disable MCU to access LCD QSPI port ===
    //McuWriteRegMask(0x6C,0x00,0x10);     

    McuWriteRegMask(0x6C,0x20,0xE0);            //enable L1/L2 blending
 
    //=== initial GPU ===

    McuWriteRegMask(0x38,0x00,0x80);         //write 0 to clear GPU-INT flag
    
    McuWriteReg(0x00, old_bank);
}

void LcdInit(void)
{
    BYTE old_bank;
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_GPU);
    
    //reset lcd :[1] 1>0>1
    McuWriteRegMask(0x03,0x02,0x02);     
    Delay100us(1000);
    McuWriteRegMask(0x03,0x00,0x02);     
    Delay100us(1000);
    McuWriteRegMask(0x03,0x02,0x02);     
    Delay100us(2000);
    //disablab lcd backlight
    McuWriteRegMask(0x03,0x00,0x01);     
    
    //[3]:connect direct to CSXP pin of 8080 inerface pin, use when reg_mcuphy_mode enable
    //McuWriteRegMask(0x7B,0x08,0x08);     
    //Delay100us(150);
    //McuWriteRegMask(0x7B,0x00,0x08); 

    //[2:0]:QSPI write interface mode. 
    //000:1-bit mode; 
    //100:dual_output (bus width: cmd:1bit, addr:1bit, data:2bit); 
    //101:dual_io         (bus width: cmd:1bit, addr:2bit, data:2bit); (N.A. IN THIS PORJECT.)
    //110:quad_output(bus width: cmd:1bit, addr:1bit, data:4bit);
    //111:quad_io        (bus width: cmd:1bit, addr:4bit, data:4bit);"
    //McuWriteRegMask(0x82,0x00,0x07);   
    

	//=== Sleep out ===
    LcdSpiWrite(LCD_COMMAND,0x11);
    Delay100us(1000);

    LcdSpiWrite(LCD_COMMAND,0xB1);     //Normal mode
	LcdSpiWrite(LCD_DATA,0x05);   
	LcdSpiWrite(LCD_DATA,0x3C);   
	LcdSpiWrite(LCD_DATA,0x3C);   

    LcdSpiWrite(LCD_COMMAND,0x35);     //Tear Enable 
	LcdSpiWrite(LCD_DATA,0x00);   

    LcdSpiWrite(LCD_COMMAND,0xB2);     //Idle mode
	LcdSpiWrite(LCD_DATA,0x05);   
	LcdSpiWrite(LCD_DATA,0x3C);   
	LcdSpiWrite(LCD_DATA,0x3C);   

    LcdSpiWrite(LCD_COMMAND,0xB3);     //Partial mode
	LcdSpiWrite(LCD_DATA,0x05);   
	LcdSpiWrite(LCD_DATA,0x3C);   
	LcdSpiWrite(LCD_DATA,0x3C);   
	LcdSpiWrite(LCD_DATA,0x05);   
	LcdSpiWrite(LCD_DATA,0x3C);   
	LcdSpiWrite(LCD_DATA,0x3C);   

    LcdSpiWrite(LCD_COMMAND,0xB4);     //Dot inversion
	LcdSpiWrite(LCD_DATA,0x03);   

    LcdSpiWrite(LCD_COMMAND,0xC0);     //AVDD GVDD
	LcdSpiWrite(LCD_DATA,0xAB);   
	LcdSpiWrite(LCD_DATA,0x0B);   
	LcdSpiWrite(LCD_DATA,0x04);   

	LcdSpiWrite(LCD_COMMAND,0xC1);     //VGH VGL
	LcdSpiWrite(LCD_DATA,0xC5);   //C0
	
    LcdSpiWrite(LCD_COMMAND,0xC2);     //Normal Mode
	LcdSpiWrite(LCD_DATA,0x0D);   
	LcdSpiWrite(LCD_DATA,0x00);   
	
    LcdSpiWrite(LCD_COMMAND,0xC3);     //Idle
	LcdSpiWrite(LCD_DATA,0x8D);   
	LcdSpiWrite(LCD_DATA,0x6A);   
	
    LcdSpiWrite(LCD_COMMAND,0xC4);     //Partial+Full
	LcdSpiWrite(LCD_DATA,0x8D);   
	LcdSpiWrite(LCD_DATA,0xEE);   
	
    LcdSpiWrite(LCD_COMMAND,0xC5);     //VCOM
	LcdSpiWrite(LCD_DATA,0x0F);   
	
    LcdSpiWrite(LCD_COMMAND,0xE0);     //positive gamma
	LcdSpiWrite(LCD_DATA,0x07);   
	LcdSpiWrite(LCD_DATA,0x0E);   
	LcdSpiWrite(LCD_DATA,0x08);   
	LcdSpiWrite(LCD_DATA,0x07);   
	LcdSpiWrite(LCD_DATA,0x10);   
	LcdSpiWrite(LCD_DATA,0x07);   
	LcdSpiWrite(LCD_DATA,0x02);   
	LcdSpiWrite(LCD_DATA,0x07);   
	LcdSpiWrite(LCD_DATA,0x09);   
	LcdSpiWrite(LCD_DATA,0x0F);   
	LcdSpiWrite(LCD_DATA,0x25);   
	LcdSpiWrite(LCD_DATA,0x36);   
	LcdSpiWrite(LCD_DATA,0x00);   
	LcdSpiWrite(LCD_DATA,0x08);   
	LcdSpiWrite(LCD_DATA,0x04);   
	LcdSpiWrite(LCD_DATA,0x10);   
	
    LcdSpiWrite(LCD_COMMAND,0xE1);     //negative gamma
	LcdSpiWrite(LCD_DATA,0x0A);   
	LcdSpiWrite(LCD_DATA,0x0D);   
	LcdSpiWrite(LCD_DATA,0x08);   
	LcdSpiWrite(LCD_DATA,0x07);   
	LcdSpiWrite(LCD_DATA,0x0F);   
	LcdSpiWrite(LCD_DATA,0x07);   
	LcdSpiWrite(LCD_DATA,0x02);   
	LcdSpiWrite(LCD_DATA,0x07);   
	LcdSpiWrite(LCD_DATA,0x09);   
	LcdSpiWrite(LCD_DATA,0x0F);   
	LcdSpiWrite(LCD_DATA,0x25);   
	LcdSpiWrite(LCD_DATA,0x35);   
	LcdSpiWrite(LCD_DATA,0x00);   
	LcdSpiWrite(LCD_DATA,0x09);   
	LcdSpiWrite(LCD_DATA,0x04);   
	LcdSpiWrite(LCD_DATA,0x10);
    
    LcdSpiWrite(LCD_COMMAND,0xFC);    
	LcdSpiWrite(LCD_DATA,0x80); 
    
	LcdSpiWrite(LCD_COMMAND,0x3A);     
	LcdSpiWrite(LCD_DATA,0x05);  
    
	LcdSpiWrite(LCD_COMMAND,0x36);
	LcdSpiWrite(LCD_DATA,0x78);

    LcdSpiWrite(LCD_COMMAND,0x21);     //Display inversion
	LcdSpiWrite(LCD_COMMAND,0x29);     //Display on

    //enablab lcd backlight
    McuWriteRegMask(0x03,0x01,0x01);     
    McuWriteReg(0x00, old_bank);
}
BYTE GpuCheckStatus(void)
{
    BYTE old_bank, result;       
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_GPU);
    result = McuReadReg(0x38);
    McuWriteReg(0x00, old_bank);
    return result;
}
void GpuClearStatus(void)
{
    BYTE old_bank;       
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_GPU);
    McuWriteRegMask(0x38, 0x00, 0x80);  // [7]:load image to lcd finished
    McuWriteReg(0x55, 0x00);            // [6]:lcd ram full
    McuWriteReg(0x00, old_bank);
}
//void GpuSetLayer(BYTE type, DWORD img_addr)
void GpuSetLayer(void)
{
    BYTE old_bank;
    BYTE i,idx, bits, reg_offset;
    WORD color_num, line_offset;
    DWORD pixels, img_addr, pal_addr;
    //POINT_INFO win_start, win_end;
       
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_GPU);
    //Reset GPU for some issues
    McuWriteRegMask(0x7D,0x01,0x01);

    idx     = gpu_img.layer.id;
    bits    = gpu_img.format.bits;
    color_num = gpu_img.layer.colors;
    
    img_addr = gpu_img.img_addr;
    pal_addr = gpu_img.pal_addr;
    pixels = gpu_img.width*gpu_img.height;
    line_offset = gpu_img.line_offset;
    //win_start.x = win_start.y =0;
    //win_end.x = gpu_img.width-1;
    //win_end.y = gpu_img.height-1;
    //img_addr = IMAGE_START_ADDR+img_addr_0001[img_idx];
    //bits = 16;
    //line_offset = IMAGE_W*bits/8;
    //Reg38 [7]:clear_wrlcd_finish
    //McuWriteRegMask(0x38,0x00,0x80);
    if (bits==0 || bits==16) {    //no palette/16 bits
        //REG_PLT_BYPASS:0x6C setting for palette
        //bypasss palette0 (16 bits) 
        McuWriteRegMask(0x6B,1<<idx,1<<idx);
    }
    else {
        McuWriteRegMask(0x6B,0x00,1<<idx);
        //enable MCU access Palette (for testing)
        McuWriteRegMask(0x6C,1<<idx,1<<idx);
        
        McuWriteReg4(0x39+idx*7, pal_addr);         //set palette addr 

        McuWriteReg2(0x62+idx*2, color_num*2);         //set palette color num

        McuWriteRegMask(0x6A, 0x00, 1<<(idx+4));    // clear PLT_finish status bit
       
        McuWriteRegMask(0x6A, 1<<idx, 1<<idx);      //set palette[i] go
        
        for(i=0;i<100;i++) {
            //if (McuReadReg(0x6A)&(1<<(idx+4)))
            if (McuReadReg(0x6A)&(FLAG_GPU_R6A_PALLETE<<idx))
                break;
            Delay100us(1);
        }
        if(i>=100)
            printf("write palette go failed(%x)...\r\n",i);

        //disable MCU access Palette
        //McuWriteRegMask(0x6C,0x00,1<<idx);          
		
    }
    // setting for image format
    //desker+- 241031 set for RLA
    //REG_PLT_LENGTH0L:0x62
    //McuWriteReg(0x62,0x07); //[0]:RLA mode
    switch(bits) {
        case 0: //16bits
        case 16: //16bits
            //=== setup RLA FORMAT register ===
            McuWriteReg(0x62+idx*2,0x07); //[0]:RLA mode=(0x06|0x01)
            //=== set RLC format ===
            McuWriteReg(0x3F+idx*7,0x04); // 0x04+0x01
            break;
        case 1:
            McuWriteReg(0x62+idx*2,0x03); //[0]:RLA mode=(0x02|0x01)
            McuWriteReg(0x3F+idx*7,0x07); // 0x04+0x03
            break;
        case 2:
            McuWriteReg(0x62+idx*2,0x05); //[0]:RLA mode=(0x04|0x01)
            McuWriteReg(0x3F+idx*7,0x06); // 0x04+0x02
            break;
        case 4:
            McuWriteReg(0x62+idx*2,0x07); //[0]:RLA mode=(0x06|0x01)
            McuWriteReg(0x3F+idx*7,0x05); // 0x04+0x01
          break;
        case 8:
            McuWriteReg(0x62+idx*2,0x09); //[0]:RLA mode=(0x08|0x01)
            McuWriteReg(0x3F+idx*7,0x04); // 0x04+0x00
            break;
        default:
            break;
    }
    if(idx>0){
        McuWriteReg(0x73, gpu_img.blend_key);
        McuWriteReg(0x76, gpu_img.blend_nokey);
    }
    //RLC/RLA pixels
    //REG_RLC_TOTAL_PXL0_L:0x56
    //McuWriteReg(0x56,(BYTE)(pixels&0xFF));
    //McuWriteReg(0x57,(BYTE)((pixels>>8)&0xFF));
    //McuWriteReg(0x58,(BYTE)((pixels>>16)&0xFF));
    McuWriteReg3(0x56+idx*3,pixels);
        
    //REG_IMG_FORMAT0 0x3F:[2] enable RLC/RLA mode
    //McuWriteReg(0x3F,0x04);

    //set image format
    //McuWriteReg(0x3F,0x04);
    //set image addr
    //McuWriteReg(0x39,(BYTE)(img_addr&0xFF));
    //McuWriteReg(0x3A,(BYTE)((img_addr>>8)&0xFF));
    //McuWriteReg(0x3B,(BYTE)((img_addr>>16)&0xFF));
    //McuWriteReg(0x3C,(BYTE)((img_addr>>24)&0xFF));
    //McuWriteReg4(0x39,img_addr);
    McuWriteReg4(0x39+idx*7,img_addr);
    
    //set line offset
    //REG_FLH_LINE_OFFSET0L:0x3D
    //McuWriteReg(0x3D,(BYTE)(line_offset&0xFF));
    //McuWriteReg(0x3E,(BYTE)((line_offset>>8)&0xFF));
    //McuWriteReg2(0x3D+idx*7,gpu_img.line_offset);
    McuWriteReg2(0x3D+idx*7,line_offset);
    //printf("id:%x,", idx);
    //printf("bits:%x,", bits);
    //printf("lineoffset:%x", HIBYTE(line_offset));
    //printf("%x\r\n", LOBYTE(line_offset));

    reg_offset = 8*idx;
    //set layer 1 fro gpu
    //REG_L1X0L:0x18 Low Byte first
    //McuWriteReg(0x18,(xstart&0xFF));
    //McuWriteReg(0x19,((xstart>>8)&0xFF));
    //McuWriteReg2(0x18+idx*8,gpu_img.upper_left.x);
    McuWriteReg2(0x18+reg_offset,gpu_img.start.x);

    //McuWriteReg(0x1A,(ystart&0xFF));
    //McuWriteReg(0x1B,((ystart>>8)&0xFF));
    //McuWriteReg2(0x1A+idx*8,gpu_img.upper_left.y);
    McuWriteReg2(0x1A+reg_offset,gpu_img.start.y);

    //McuWriteReg(0x1C,(xend&0xFF));
    //McuWriteReg(0x1D,((xend>>8)&0xFF));
    McuWriteReg2(0x1C+reg_offset,gpu_img.start.x+gpu_img.width-1);

    //McuWriteReg(0x1E,(yend&0xFF));
    //McuWriteReg(0x1F,((yend>>8)&0xFF));
    McuWriteReg2(0x1E+reg_offset,gpu_img.start.y+gpu_img.height-1);

    McuWriteReg(0x00, old_bank);
}

void GpuSetDisplay(void)
{
    BYTE old_bank;
    WORD lcdwin_x0,lcdwin_y0,lcdwin_x1,lcdwin_y1;
    
    //printf("status(38:%x)\r\n",GpuCheckStatus());
    lcdwin_x0 = gpu_zone.start.x;
    lcdwin_y0 = gpu_zone.start.y;
    lcdwin_x1 = lcdwin_x0+gpu_zone.width-1;
    lcdwin_y1 = lcdwin_y0+gpu_zone.height-1;

    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_GPU);
         
    McuWriteReg2(0x10,lcdwin_x0);
    McuWriteReg2(0x12,lcdwin_y0);
    McuWriteReg2(0x14,lcdwin_x1);
    McuWriteReg2(0x16,lcdwin_y1);

    // for lcd
    //LCD_SetWindows()  :High Byte First
    LcdSpiWrite(LCD_COMMAND,0x2A);     //Set X/Y Cmd=0x2A/0x2B 
	LcdSpiWrite(LCD_DATA,(BYTE)((lcdwin_x0>>8)&0xFF));   
	LcdSpiWrite(LCD_DATA,(BYTE)(lcdwin_x0&0xFF));   
	LcdSpiWrite(LCD_DATA,(BYTE)((lcdwin_x1>>8)&0xFF));   
	LcdSpiWrite(LCD_DATA,(BYTE)(lcdwin_x1&0xFF));  
    
    LcdSpiWrite(LCD_COMMAND,0x2B);     //Set X/Y Cmd=0x2A/0x2B 
	LcdSpiWrite(LCD_DATA,(BYTE)((lcdwin_y0>>8)&0xFF));   
	LcdSpiWrite(LCD_DATA,(BYTE)(lcdwin_y0&0xFF));   
	LcdSpiWrite(LCD_DATA,(BYTE)((lcdwin_y1>>8)&0xFF));   
	LcdSpiWrite(LCD_DATA,(BYTE)(lcdwin_y1&0xFF));  
    
    //=== set LCD memory-write command ===
    LcdSpiWrite(LCD_COMMAND,0x2C);    

    //=== set LCD SPI data mode ===
    McuWriteRegMask(0x8A,0x08,0x08);         //[3]: 0/1 cmd/data mode  
    //=== clear MCULCD bit to disable MCU to access LCD QSPI port ===
    //McuWriteRegMask(0x6C,0x00,0x10);     //always cleared in LcdSpiWrite

    McuWriteReg(0x00, old_bank);
}
void GpuShowResult(BYTE flags)
{
    BYTE old_bank;

    old_bank = McuReadReg(0x00);    
    McuWriteReg(0x00, BANK_GPU);
    //=== set LCD SPI data mode ===
    //McuWriteRegMask(0x8A,0x08,0x08);         //[3]: 0/1 cmd/data mode  
    //=== clear MCULCD bit to disable MCU to access LCD QSPI port ===
    //McuWriteRegMask(0x6C,0x00,0x10);     
       
    McuWriteRegMask(0x6C,0x00,flags);          //disable MCU access Palette
    //clear status
    //McuWriteRegMask(0x38,0x00,0x80);     
    //McuWriteRegMask(0x55,0x00,0x03);//status for l0/l1 
    GpuClearStatus();
    //Delay100us(50);
    //McuWriteRegMask(0x6C,0xE0,0xE0);            //enable blending
    //hw_regs[REG_GO_CTRL]|=0x10+POEN;								//	LCD GO
    //[4]:write image to panel [0]: layer 1 (must have)
    //McuWriteRegMask(0x38,0x10|flags,0x1F);
    McuWriteRegMask(0x38,0x10|flags,0x1F);
    McuWriteReg(0x00, old_bank);
}
void GpuSetFrameInfo(BYTE type, BYTE index)
{
    IMAGE_PROPERTY  *pimg_property;
    FRAME_INFO      *pframe_info;
    FRAME_PROPERTY  *pframe_property;
    DWORD           start_addr;

    switch(type)
    {
        case 0x00:
            pimg_property   = &main_image_property;
            pframe_info     = &main_frame_info[0];
            pframe_property = &main_frame_property[0];
            start_addr      = IMG_MAIN_ADDR;
            break;
        case 0x01:
            pimg_property   = &logo_image_property;
            pframe_info     = &logo_frame_info[0];
            pframe_property = &logo_frame_property[index];
            start_addr      = IMG_LOGO_ADDR;
            break;
        case 0x02:
            pimg_property   = &meter_image_property;
            pframe_info     = &meter_frame_info[index];
            pframe_property = &meter_frame_property[0];
            start_addr      = IMG_METER_ADDR;
            break;
        default:
            break;
    }

    gpu_img.width               = pimg_property->width;
    gpu_img.height              = pimg_property->height;
    gpu_img.layer.id            = pimg_property->layer;
    gpu_img.format.type         = pimg_property->type;       //RLA
    
    gpu_img.img_addr            = pframe_info->img_addr+start_addr;
    gpu_img.pal_addr            = pframe_info->pal_addr+start_addr;
    gpu_img.format.bits         = pframe_info->bits;     //BYPASS PALETTE
    gpu_img.layer.colors        = pframe_info->colors;     //0:no palette colors

    gpu_img.start.x             = pframe_property->win_x0+LCDWIN_UPLEFT_X;
    gpu_img.start.y             = pframe_property->win_y0+LCDWIN_UPLEFT_Y;
    gpu_img.blend_key           = pframe_property->blend_key;
    gpu_img.blend_nokey         = pframe_property->blend_other;

    gpu_img.line_offset         = gpu_img.width*(WORD)gpu_img.format.bits/8;
    GpuSetLayer();
    
    if(gpu_img.layer.id==0)
    {
        gpu_zone.width              = gpu_img.width;
        gpu_zone.height             = gpu_img.height;
        gpu_zone.start.x            = gpu_img.start.x;
        gpu_zone.start.y            = gpu_img.start.y;
        GpuSetDisplay();
    }
}
void GpuSetFrameInfoX(BYTE panel, BYTE frame)
{
    FRAME_SOURCE    code *psource;
    FRAME_POSITION  code *pposition;
    FRAME_BLEND     code *pblend;
    DWORD           start_addr;
    BYTE            index;

    if(panel>=PANEL_MAX_COUNT) return;
    index = (frame<graphic_info_table[panel].count[0])?frame:0;
    psource       = graphic_info_table[panel].psources+index;
    index = (frame<graphic_info_table[panel].count[1])?frame:0;
    pposition     = graphic_info_table[panel].ppositions+index;
    index = (frame<graphic_info_table[panel].count[2])?frame:0;
    pblend        = graphic_info_table[panel].pblends+index;

    start_addr = images_addr_table[panel];

    gpu_img.width               = graphic_info_table[panel].width;
    gpu_img.height              = graphic_info_table[panel].height;
    gpu_img.format.type         = graphic_info_table[panel].format;        //RLA
    gpu_img.format.bits         = graphic_info_table[panel].bits;          //BYPASS PALETTE
    gpu_img.layer.colors        = graphic_info_table[panel].colors;        //0:no palette colors
    gpu_img.layer.id            = graphic_info_table[panel].layer;
    
    gpu_img.img_addr            = psource->img_addr+start_addr;
    gpu_img.pal_addr            = psource->pal_addr+start_addr;

    gpu_img.start.x             = pposition->pos_x+LCDWIN_UPLEFT_X;
    gpu_img.start.y             = pposition->pos_y+LCDWIN_UPLEFT_Y;
    
    gpu_img.blend_key           = pblend->key;
    gpu_img.blend_nokey         = pblend->normal;

    gpu_img.line_offset         = gpu_img.width*(WORD)gpu_img.format.bits/8;
    
    GpuSetLayer();
    if(gpu_img.layer.id==0)
    {
        gpu_zone.width              = gpu_img.width;
        gpu_zone.height             = gpu_img.height;
        gpu_zone.start.x            = gpu_img.start.x;
        gpu_zone.start.y            = gpu_img.start.y;
        GpuSetDisplay();
    }
}

void GpuInit(void)    
{
    GpuConfig();
    LcdInit();
}

