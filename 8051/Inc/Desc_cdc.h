
code BYTE usb_cdc_iad_desc[]={
//        ------------------- IAD Descriptor --------------------
//bLength                  : 0x08 (8 bytes)
//bDescriptorType          : 0x0B (Interface Association Descriptor)
//bFirstInterface          : 0x00 (Interface 0)
//bInterfaceCount          : 0x02 (2 Interfaces)
//bFunctionClass           : 0x02 (Communications and CDC Control)
//bFunctionSubClass        : 0x02
//bFunctionProtocol        : 0x01->0x00
//iFunction                : 0x00 (No String Descriptor)
//Data (HexDump)           : 08 0B 00 02 02 02 01 00                           ........
    0x08,0x0B,IF_CDC0,0x02,0x02,0x02,0x00,0x00,
};


// Configuration Descriptor index 0
code BYTE usb_cdc_control_if[]={
    //        ---------------- Interface Descriptor (0: CDC Control)-----------------
//bLength                  : 0x09 (9 bytes)
//bDescriptorType          : 0x04 (Interface Descriptor)
//bInterfaceNumber         : 0x00 (Interface 0)
//bAlternateSetting        : 0x00
//bNumEndpoints            : 0x01 (1 Endpoint)
//bInterfaceClass          : 0x02 (Communications and CDC Control)
//bInterfaceSubClass       : 0x02 (Abstract Control Model)
//bInterfaceProtocol       : 0x01->0x00 (AT Commands defined by ITU-T V.250 etc)
//iInterface               : 0x00 (No String Descriptor)
//Data (HexDump)           : 09 04 00 00 01 02 02 01 00                        .........
	0x09, 0x04, IF_CDC0, 0x00, 0x01, 0x02, 0x02, 0x00, 0x00,
//        -------------- CDC Interface Descriptor ---------------
//bFunctionLength          : 0x05 (5 bytes)
//bDescriptorType          : 0x24 (Interface)
//bDescriptorSubType       : 0x00 (Header Functional Descriptor)
//bcdCDC                   : 0x110 (CDC Version 1.10)
//Data (HexDump)           : 05 24 00 10 01                                    .$...
	0x05, 0x24, 0x00, 0x10, 0x01,
//        -------------- CDC Interface Descriptor ---------------
//bFunctionLength          : 0x05 (5 bytes)
//bDescriptorType          : 0x24 (Interface)
//bDescriptorSubType       : 0x01 (Call Management Functional Descriptor)
//bmCapabilities           : 0x00
// D7..2                   : 0x00 (Reserved)
// D1                      : 0x00 (sends/receives call management information only over the Communication Class interface)
// D0                      : 0x00 (does not handle call management itself)
//bDataInterface           : 0x01
//Data (HexDump)           : 05 24 01 00 01                                    .$...
	0x05, 0x24, 0x01, 0x00, 0x01, 
//        -------------- CDC Interface Descriptor ---------------
//bFunctionLength          : 0x04 (4 bytes)
//bDescriptorType          : 0x24 (Interface)
//bDescriptorSubType       : 0x02 (Abstract Control Management Functional Descriptor)
//bmCapabilities           : 0x02
// D7..4                   : 0x00 (Reserved)
// D3                      : 0x00 (not supports the notification Network_Connection)
// D2                      : 0x00 (not supports the request Send_Break)
// D1                      : 0x01 (supports the request combination of Set_Line_Coding, Set_Control_Line_State, Get_Line_Coding, and the notification Serial_State)
// D0                      : 0x00 (not supports the request combination of Set_Comm_Feature, Clear_Comm_Feature, and Get_Comm_Feature)
//Data (HexDump)           : 04 24 02 02                                       .$..
	0x04, 0x24, 0x02, 0x02, 
//        -------------- CDC Interface Descriptor ---------------
//bFunctionLength          : 0x05 (5 bytes)
//bDescriptorType          : 0x24 (Interface)
//bDescriptorSubType       : 0x06 (Union Functional Descriptor)
//bControlInterface        : 0x00
//bSubordinateInterface[0] : 0x01
//Data (HexDump)           : 05 24 06 00 01                                    .$...
	0x05, 0x24, 0x06, 0x00, 0x01,  
//        ----------------- Endpoint Descriptor -----------------
//bLength                  : 0x07 (7 bytes)
//bDescriptorType          : 0x05 (Endpoint Descriptor)
//bEndpointAddress         : 0x83 (Direction=IN EndpointID=3)
//bmAttributes             : 0x03 (TransferType=Interrupt)
//wMaxPacketSize           : 0x0040
// Bits 15..13             : 0x00 (reserved, must be zero)
// Bits 12..11             : 0x00 (0 additional transactions per microframe -> allows 1..1024 bytes per packet)
// Bits 10..0              : 0x40 (64 bytes per packet)
//bInterval                : 0x01 (1 microframe -> 0.125 ms)
//Data (HexDump)           : 07 05 83 03 40 00 01                              ....@..
	0x07, 0x05, CDC0_ENDPOINT_INT_IN, 0x03, 0x40, 0x00, 0x01,
};

// Configuration Descriptor index 1
code BYTE usb_cdc_data_if[]={
//        ---------------- Interface Descriptor (1: CDC Data)-----------------
//bLength                  : 0x09 (9 bytes)
//bDescriptorType          : 0x04 (Interface Descriptor)
//bInterfaceNumber         : 0x01 (Interface 1)
//bAlternateSetting        : 0x00
//bNumEndpoints            : 0x02 (2 Endpoints)
//bInterfaceClass          : 0x0A (CDC-Data)
//bInterfaceSubClass       : 0x00
//bInterfaceProtocol       : 0x00
//iInterface               : 0x00 (No String Descriptor)
//Data (HexDump)           : 09 04 01 00 02 0A 00 00 00                        .........
	0x09, 0x04, IF_CDC1, 0x00, 0x02, 0x0A, 0x00, 0x00, 0x00,
//        ----------------- Endpoint Descriptor -----------------
//bLength                  : 0x07 (7 bytes)
//bDescriptorType          : 0x05 (Endpoint Descriptor)
//bEndpointAddress         : 0x04 (Direction=OUT EndpointID=4)
//bmAttributes             : 0x02 (TransferType=Bulk)
//wMaxPacketSize           : 0x0200 (max 512 bytes)
//bInterval                : 0x00 (never NAKs)
//Data (HexDump)           : 07 05 04 02 00 02 00                              .......
	0x07, 0x05, CDC1_ENDPOINT_BULK_OUT, 0x02, LE_ARRAY(BULK_MAX_PACKET_SIZE), 0x00, 
//        ----------------- Endpoint Descriptor -----------------
//bLength                  : 0x07 (7 bytes)
//bDescriptorType          : 0x05 (Endpoint Descriptor)
//bEndpointAddress         : 0x84 (Direction=IN EndpointID=4)
//bmAttributes             : 0x02 (TransferType=Bulk)
//wMaxPacketSize           : 0x0200 (max 512 bytes)
//bInterval                : 0x00 (never NAKs)
//Data (HexDump)           : 07 05 84 02 00 02 00                              .......
	0x07, 0x05, CDC1_ENDPOINT_BULK_IN, 0x02, LE_ARRAY(BULK_MAX_PACKET_SIZE), 0x00,  
};
#if(SUPPORT_CDC)
    #define     USB_CDC_IAD_LEN     (sizeof(usb_cdc_iad_desc)/sizeof(usb_cdc_iad_desc[0]))
    #define     USB_CDC0_IF_LEN     (sizeof(usb_cdc_control_if)/sizeof(usb_cdc_control_if[0]))
    #define     USB_CDC1_IF_LEN     (sizeof(usb_cdc_data_if)/sizeof(usb_cdc_data_if[0]))
#else
    #define     USB_CDC_IAD_LEN     (0)
    #define     USB_CDC0_IF_LEN     (0)
    #define     USB_CDC1_IF_LEN     (0)
#endif
/*
#if(USB_CDC1_ENABLE)
    #define     USB_CDC1_IF_LEN     (sizeof(usb_cdc_data_if)/sizeof(usb_cdc_data_if[0]))
#else
    #define     USB_CDC1_IF_LEN     (0)
#endif
*/    
#define     USB_CDC_DESC_LEN        (USB_CDC_IAD_LEN+USB_CDC0_IF_LEN+USB_CDC1_IF_LEN)

