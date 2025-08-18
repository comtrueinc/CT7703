//#include "Reg51.h"
#include "Mcu.h"
//#include "Global.h"
#include "Settings.h"
#include "Uart.h"
#include "Bulk.h"
//#include "iap2.h"

#define     PRINT_BULK_COMMON              0

#if (PRINT_BULK_COMMON)
#define DBGPRINT_BULK_COMMON(_FMT_,_X_)           printf(_FMT_,_X_)
#else
#define DBGPRINT_BULK_COMMON(_FMT_,_X_)         
#endif

void BulkInit(void)
{
	BYTE 	old_bank;
	old_bank = hw_regs[0x00];		
	McuWriteReg(0x00,BANK_BULK);
    //endpoint=0x07
	//McuWriteReg(0x01,0x10|ENDPOINT_BLUK_OUT);                              
	McuWriteReg(0x01,0x17); 
	//hs:0x200(512) fs:0x40(64)                             
    McuWriteReg(0x02,LOBYTE(BULK_MAX_PACKET_SIZE));	            
    McuWriteReg(0x03,HIBYTE(BULK_MAX_PACKET_SIZE));	            
	//out addr=0x700-0x77F
	McuWriteReg(0x04,LOBYTE(USB_BULK_OUT_DATA_ADDR));
	McuWriteReg(0x05,HIBYTE(USB_BULK_OUT_DATA_ADDR));
	McuWriteReg(0x06,LOBYTE(USB_BULK_OUT_DATA_ADDR_END));
	McuWriteReg(0x07,HIBYTE(USB_BULK_OUT_DATA_ADDR_END));
	McuWriteReg(0x08,0x01); //Set addr  //0x0C/0x0D

    //endpoint=0x08
	//McuWriteReg(0x10,0x10|ENDPOINT_BLUK_IN);
	McuWriteReg(0x10,0x18);
	// in addr	0x0680
	//bulk in start addr
	McuWriteReg(0x12,LOBYTE(USB_BULK_IN_DATA_ADDR));	
    McuWriteReg(0x13,HIBYTE(USB_BULK_IN_DATA_ADDR));
    // bulk in len
    McuWriteReg(0x14,LOBYTE(BULK_MAX_PACKET_SIZE));     //len=64
    McuWriteReg(0x15,HIBYTE(BULK_MAX_PACKET_SIZE));     //

    //desker++ 221004 for bulk out ack/nak
	McuWriteRegMask(0x0E,0x08,0x18);    // bit4=1: send Nak first until bit3=1, then send Ack 
                                        // bit4=0: send Ack when Bulkout ready
    McuWriteRegMask(0x0F,0x04,0x04);    // ACK timeout on (600ms)                              
    
    // for test bulkin timeout
	// McuWriteReg(0x09,0x00);
	McuWriteReg(0x00,old_bank);
}
//void BulkInStart(WORD len)
BYTE BulkInStart(WORD len, BYTE wait)
{
	BYTE 	old_bank, count=0;
	old_bank = hw_regs[0x00];		
	
	McuWriteReg(0x00,BANK_BULK);
	// set data size
	McuWriteReg(0x15,HIBYTE(len));
	McuWriteReg(0x14,LOBYTE(len));
	// go
	McuWriteRegMask(0x16,0x01,0x01);    
    
    while(wait && (count++<100)){
        if((McuReadReg(0x17)&0x01))
            wait=0;
        Delay100us(1);
    }

	McuWriteReg(0x00,old_bank);
    return wait;
}
/*
//void BulkInSetData(WORD addr, WORD len)
void BulkInSetAddr(WORD addr)
{
	BYTE 	old_bank;
	old_bank = hw_regs[0x00];		
	
	McuWriteReg(0x00,BANK_BULK);
	// in addr	0x0680
	McuWriteReg(0x13,HIBYTE(addr));
	McuWriteReg(0x12,LOBYTE(addr));

	McuWriteReg(0x00,old_bank);
}
void BulkInStart(WORD len)
{
	BYTE 	old_bank;
	old_bank = hw_regs[0x00];		
	
	McuWriteReg(0x00,BANK_BULK);
	// set data size
	McuWriteReg(0x15,HIBYTE(len));
	McuWriteReg(0x14,LOBYTE(len));
	// go
	McuWriteRegMask(0x16,0x01,0x01);

	McuWriteReg(0x00,old_bank);
}

BYTE BulkInDataDone(void)
{
	BYTE 	old_bank, ret_value;

	old_bank = hw_regs[0x00];		
	McuWriteReg(0x00,BANK_BULK);
	ret_value = 0;
	if((McuReadReg(0x17)&0x01))
	{
		McuWriteRegMask(0x17,0x00,0x01);
		ret_value = 1;
	}
	McuWriteReg(0x00,old_bank);
	return ret_value;
}
*/
/*
BYTE BulkOutGetInfo(PBULK_DATA_INFO ptr)
{
	BYTE 	old_bank;
    WORD    addr, offset;

	old_bank = hw_regs[0x00];		
	McuWriteReg(0x00,BANK_BULK);
	ptr->len = McuReadReg(0x0A);
    addr =  BYTE_TO_WORD(McuReadReg(0x0D),McuReadReg(0x0C));
    offset = addr-USB_BULK_OUT_DATA_ADDR;
	ptr->data_ptr = usb_bulkout_data+(offset);
    //ptr->offset   = (BYTE)(offset);   
	
    if(ptr->len > 9 )  McuWriteReg(0x08,0x01);         // Reset to original Base if not ack
    //McuWriteReg(0x08,0x01);         // Reset to original Base if not ack
	McuWriteReg(0x00,old_bank);

    DBGPRINT_BULK_COMMON("[%x",HIBYTE(addr));
    DBGPRINT_BULK_COMMON("%x+",LOBYTE(addr));
    DBGPRINT_BULK_COMMON("%x]\r\n",ptr->len);
	return TRUE;
}

void BulkOutAck(BYTE ack)
{
	BYTE 	old_bank;
	old_bank = hw_regs[0x00];		
	McuWriteReg(0x00,BANK_BULK);
	McuWriteRegMask(0x0E,ack<<3,0x08);    //0:nak, 1:ack
	McuWriteReg(0x00,old_bank);
    return ;

}
*/
