
// Interface Descriptor for iap2 
code BYTE usb_iap2_interface[]={
//        ---------------- Interface Descriptor -----------------
//bLength                  : 0x09 (9 bytes)
//bDescriptorType          : 0x04 (Interface Descriptor)
//bInterfaceNumber         : 0x00
//bAlternateSetting        : 0x00
//bNumEndpoints            : 0x03 (3 Endpoints)
//bInterfaceClass          : 0xFF (Vendor Specific)
//bInterfaceSubClass       : 0xFF
//bInterfaceProtocol       : 0xFF
//iInterface               : 0x00 (No String Descriptor)
//Data (HexDump)           :
    0x09,0x04,IF_IAP2,0x00,0x02,0xFF,0xF0,0x00,0x07,

//        ----------------- Endpoint Descriptor -----------------
//bLength                  : 0x07 (7 bytes)
//bDescriptorType          : 0x05 (Endpoint Descriptor)
//bEndpointAddress         : 0x07 (Direction=OUT EndpointID=7)
//bmAttributes             : 0x02 (TransferType=Bulk)
//wMaxPacketSize           : 0x0200 (max 512 bytes)
//bInterval                : 0x00 (never NAKs)
//Data (HexDump)           : 07 05 01 02 40 00 00                              ....@..
//    0x07,0x05,0x07,0x02,0x00,0x02,0x01,
    0x07,0x05,0x07,0x02,LE_ARRAY(BULK_MAX_PACKET_SIZE),0x01,

//        ----------------- Endpoint Descriptor -----------------
//bLength                  : 0x07 (7 bytes)
//bDescriptorType          : 0x05 (Endpoint Descriptor)
//bEndpointAddress         : 0x88 (Direction=IN EndpointID=8)
//bmAttributes             : 0x02 (TransferType=Bulk)
//wMaxPacketSize           : 0x0200 (max 512 bytes)
//bInterval                : 0x00 (never NAKs)
//Data (HexDump)           : 07 05 81 02 40 00 00                              ....@..
//    0x07,0x05,0x88,0x02,0x00,0x02,0x01,
    0x07,0x05,0x88,0x02,LE_ARRAY(BULK_MAX_PACKET_SIZE),0x01,
};

#if(USB_IAP2_ENABLE)
    #define     USB_IAP2_INTERFACE_LEN     (sizeof(usb_iap2_interface))
#else
    #define     USB_IAP2_INTERFACE_LEN     (0)
#endif

    #define     USB_IAP2_DESC_LEN     USB_IAP2_INTERFACE_LEN

