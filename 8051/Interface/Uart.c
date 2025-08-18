//#include <intrins.h>
#include "Reg51.h"
#include "Mcu.h"
#include "Uart.h"
#include "mi2c.h"
#include "bulk.h"
#include "settings.h"

BYTE        uart_msg_ready=0;

void put_char(char ch)
{
#if (UART_MODE == UART_EXTERNAL)
    BYTE old_bank;

    //EA=0;
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00,BANK_UART);
    McuWriteReg(0x11,ch);
    McuWriteReg(0x00,old_bank);
    //EA=1;
#else
    EA = 0;
    SBUF = ch;   // transfer to uart
    while(!TI);    // wait transfer completed
    	TI = 0;         // clear flag
    EA=1;
#endif

#if(SUPPORT_CDC)
    //for vcp tx (bulkin)
    usb_bulkin_data[0]=ch;
    BulkInStart(1,1);
#endif        
}
//////////////////////////////////////////////////////////////
// Put hexadecimal byte to uart
//
// Arguments: ucVal - output character
//////////////////////////////////////////////////////////////
void put_hex(BYTE value)
{
    char digi[2];

    digi[1] = (value>>4)&0x0F;
    digi[0] = value&0x0F;

    if(digi[1]>=10)
        put_char(digi[1] - 10 + 'A');
    else
        put_char(digi[1] + '0');

    if(digi[0]>=10)
        put_char(digi[0] - 10 + 'A');
    else
        put_char(digi[0] + '0');
}

//////////////////////////////////////////////////////////////
// Put integer to uart
//
// Arguments: ucVal - output character
//////////////////////////////////////////////////////////////
void put_int(BYTE value)
{
    char digi[3];

    digi[2] = value/100;
    digi[1] = (value - digi[2]*100)/10;
    digi[0] = (value - digi[2]*100 - digi[1]*10);

    if(value>=100)
        put_char(digi[2] + '0');
    if(value>=10)
        put_char(digi[1] + '0');

    put_char(digi[0] + '0');

}
//////////////////////////////////////////////////////////////////////////////
// Put string to uart with variable argument
//
// Arguments: pFmt - string address
//            wVal - print variable
//////////////////////////////////////////////////////////////////////////////
void printf(char *p_formate, BYTE value)
{
    BYTE ch_buf;                 // character buffer


    while (1)
    {
        ch_buf = *p_formate;   // get a character
        if (ch_buf == '\0')   // check end of string
            break;

        if (ch_buf == '%')              // check special case
        {
            switch(*(++p_formate))      // check next character
            {
                case 'x':                 // hexadecimal number
                case 'X':
                    put_hex(value);
                    break;
                case 'd': // decimal number
                case 'i':
                    put_int(value);
                    break;
                default:
                    break;
            } // switch
        }
        else // general
            put_char(ch_buf); // put a character

        p_formate++; // next
    } // while
//    UART_Buffer_Size = 0;
//    UART_Input_First = 0;
//    UART_Buffer[0] = 0;
}
/*
//////////////////////////////////////////////////////////////////////////////
// Put string to uart with variable argument
//
// Arguments: pFmt - string address
//            wVal - print variable
//////////////////////////////////////////////////////////////////////////////
void print_str(char *p_formate)
{
	printf(p_formate,0);
}
//////////////////////////////////////////////////////////////////////////////
// Put string to uart 
//
// Arguments: pFmt - string address
//            
//////////////////////////////////////////////////////////////////////////////
void SerialDataOut(unsigned char count, char *p_formate)
{
    char i, ch_buf;


    for(i=0; i<count; i++)
    {
        ch_buf = *p_formate;   // get a character

        put_char(ch_buf); // put a character

        p_formate++; // next
    }
}
*/
void UartInit(void)
{
    BYTE    old_bank;
    WORD    temp;
    old_bank = McuReadReg(0x00);
#if (UART_MODE == UART_EXTERNAL)
    //default Rx=B3/BK2_0A Tx=B4/BK2_0B
    McuWriteReg(0x00,BANK_MISC1);
    McuWriteRegMask(0x29,0x1B,0x1F); //[4]1:Select ExTx
    //hw_regs[0x29]=0x1B;     
    //hw_regs[0x00]=0x00;

    McuWriteReg(0x00,BANK_UART);
    //[1:0]=11/Bits:8 [2]=0/Parity:None [3]=0/Stop:1
    McuWriteRegMask(0x03,0x03,0x0F);
    temp = (SYSTEM_CLOCK_12+BAUDRATE/2)/(BAUDRATE); //div value
    McuWriteReg(0x08,LOBYTE(temp));
    McuWriteReg(0x09,HIBYTE(temp));
#else
    ES      = 0;                    				//Disable Serial interrupt    
    //desker++ 211004 for new MCU design
    SCON    = 0x50;
    ADCON  |= 0x80;
    //PCON   |= 0x40;    // enable ZR UART Mode
	//temp    = (WORD) ((SYSTEM_CLOCK/2+BAUDRATE/2)/(BAUDRATE));         //for new mode  
	temp    = (WORD) ((SYSTEM_CLOCK/64+BAUDRATE/2)/(BAUDRATE));        
    THX     = HIBYTE((0xFFFF-temp+1));
    TLX     = LOBYTE((0xFFFF-temp+1));
    ES      = 1;
    McuWriteReg(0x00,BANK_MISC1);
    McuWriteRegMask(0x29,0x0B,0x1F); //[4]1:Select ExTx
#endif

#if (UART_RX_SUPPORT)   
    McuWriteReg(0x00,BANK_MISC);
    // Enable Uart RX channel
    McuWriteRegMask(0x06,0x01, 0x01);
    McuWriteReg(0xA8,THX);
    McuWriteReg(0xA9,TLX);
#endif   
    UART_TimeOut_Flag = 0;
    UART_TimeOut_Count = 0;
    UART_Buffer_Index = 0;

    McuWriteReg(0x00,old_bank);
}

#if (UART_RX_SUPPORT)   
#if (UART_MODE == UART_EXTERNAL)
void UartExReadData(void)
{
    BYTE old_bank;
    BYTE uart_rx_ready, count, i, rx_byte;
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_UART);
    uart_rx_ready = McuReadReg(0x05)&0x01;   
    //if(irq_flags&0x40)
    if(uart_rx_ready)
    {
        count = McuReadReg(0x0A);
        for(i=0;i<count;i++)
        {
            rx_byte = McuReadReg(0x10); 
            UART_Buffer[UART_Buffer_Index++]=rx_byte;
        }
        if(UART_Buffer_Index>=8 || rx_byte=='\n')
            uart_msg_ready = 1;
            
    }    
    McuWriteReg(0x00, old_bank);
}
void UartExSendData(void)
{
    BYTE old_bank;
    BYTE tx_byte, tx_max, i;
    old_bank = McuReadReg(0x00);
    McuWriteReg(0x00, BANK_UART);
    tx_max = UART_Buffer_Index;
    for(i=0;i<tx_max;i++)
    {
        tx_byte = UART_Buffer[i];
        McuWriteReg(0x11,tx_byte);
        UART_Buffer_Index--;
    }
    McuWriteReg(0x00, old_bank);
    
}
#else
void SerialInDone(void)
{
    // clear all Uart parameters
    BYTE i;
    WORD delay = 100;

    UART_Buffer_Index = 0;
    for(i=0; i<UART_BUFFERSIZE; i++)
        UART_Buffer[i] = 0;

    UART_TimeOut_Flag = 0;          // Finish, stop count
    UART_TimeOut_Count = 0;
}

void SerialDataIn(void)
{
    BYTE i;

    if(UART_TimeOut_Count>= 6)      // wait for about 4.8ms
    {
        for(i=0; i<UART_Buffer_Index; i++)
        {
            put_char(UART_Buffer[i]);
        }
        SerialInDone();
    }
}
#endif    
#endif
//-----------------------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------------------
