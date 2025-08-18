
#define     UAC_HID_KEYS                       (HID_ADC_KEY|HID_GPIO_KEY|HID_TEST_KEY)
#define     UAC_HIDINOUT_TEST                  0

code BYTE uac_hid_report_buffer[] =
{
    0x06, 0x00, 0xFF,               // USAGE_PAGE (Vendor Defined Page 1)
    0x09, 0x01,                     // USAGE (Vendor Usage 1)
    0xA1, 0x01,                     // COLLECTION (Application)
    	0xA1, 0x02,                     //   Collection (Logical)
            0x15, 0x00,                     //      LOGICAL_MINIMUM (0)
            0x26, 0xFF, 0x00,               //      LOGICAL_MAXIMUM (255)
            0x75, 0x08,                     //      REPORT_SIZE (8)
            0x85, 0x01,                     //      REPORT_ID (1)
            0x95, 0x3F,                     //      REPORT_COUNT (63+1=64)
            0x09, 0x00,                     //      USAGE (Undefined)
            0xB2, 0x02, 0x01,               //      FEATURE (Data,Var,Abs,Buf)
            0x85, 0x02,                     //      REPORT_ID (2)
            0x95, 0x8F,                     //      REPORT_COUNT (143+1=144)
            0x09, 0x00,                     //      USAGE (Undefined)
            0xB2, 0x02, 0x01,               //      FEATURE (Data,Var,Abs,Buf)
    	0xC0,                           //   End Collection
#if (UAC_HIDINOUT_TEST ==1)
    //181227++ for HID I/O Test
    	0xA1, 0x02,                         //   Collection (Logical)
        	0x85, 0x04,                     //     Report ID (4)
        	0x75, 0x08,                     //     Report Size (8)
        	0x95, 0x2F,                     //     Report Count (47+1=48)
        	0x09, 0x01,                     //     Usage (Pointer)
        	0x81, 0x02,                     //     Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
        0xC0,                               //   End Collection
        0xA1, 0x02,                         //   Collection (Logical)
        	0x85, 0x05,                     //     Report ID (5)
        	0x75, 0x08,                     //     Report Size (8)
        	0x95, 0x2F,                     //     Report Count (47+1=48)
        	0x09, 0x01,                     //     Usage (Pointer)
        	0x91, 0x02,                     //     Output (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    	0xC0,                           //   End Collection
    //181227..
#endif
    0xC0,                           // END_COLLECTION
#if(UAC_HID_KEYS==1)
	//Consumer Page
	0x05,0x0C,	// USAGE_PAGE (ConsumerPage 1)
	0x09,0x01,	// USAGE (Vendor Usage 1)
	0xA1,0x01,	// COLLECTION (Application)    
		0x85,0x03,  // REPORT_ID (3)
		0x05,0x0C,	// USAGE_PAGE (ConsumerPage 1)
		0x15,0x00,	// LOGICAL_MINIMUM (0)
		0x25,0x01,	// LOGICAL_MAXIMUM (1)
		0x09,0xE9,	// USAGE (Volume Increment)
		0x09,0xEA,	// USAGE (Volume Decrement)
		0x09,0xCD,	// USAGE (Play/Pause)
		0x09,0xE2,	// USAGE (Mute)
		0x09,0xB7,	// USAGE (Stop)
		0x09,0xB5,	// USAGE (Scan Next Track)
		0x09,0xB6,	// USAGE (Scan Previous Track)
		0x75,0x01,	// REPORT Size(1)
		0x95,0x07,	// REPORT_COUNT (7) 
		0x81,0x02,	// Input (Data, Variable, abs)

		0x75,0x01,	// REPORT Size(1)
		0x95,0x01,	// REPORT_COUNT (1) 
		0x81,0x03,	// INPUT(Cnst,Var,Abs)
	0xC0, 			// End Collection*/
#endif   
};
#define     CT_UAC_HID_REPORT_DESC_LEN   sizeof(uac_hid_report_buffer)

// HID Descriptor
code BYTE usb_hid_interface[]={
//        ---------------- Interface Descriptor -----------------
//bLength                  : 0x09 (9 bytes)
//bDescriptorType          : 0x04 (Interface Descriptor)
//bInterfaceNumber         : 0x03
//bAlternateSetting        : 0x00
//bNumEndpoints            : 0x01 (1 Endpoint)
//bInterfaceClass          : 0x03 (HID - Human Interface Device)
//bInterfaceSubClass       : 0x00 (None)
//bInterfaceProtocol       : 0x00 (None)
//iInterface               : 0x07 (String Descriptor 7)
// Language 0x0409         : "HID Interface"
//Data (HexDump)           :
     0x09,0x04,IF_HID,0x00,0x01,0x03,0x00,0x00,0x06,
//
//        ------------------- HID Descriptor --------------------
//bLength                  : 0x09 (9 bytes)
//bDescriptorType          : 0x21 (HID Descriptor)
//bcdHID                   : 0x0111 (HID Version 1.11)
//bCountryCode             : 0x00 (00 = not localized)
//bNumDescriptors          : 0x01
//Data (HexDump)           :
    0x09,0x21,0x11,0x01,0x00,0x01,0x22,CT_UAC_HID_REPORT_DESC_LEN,0x00,
//Descriptor 1:
//bDescriptorType          : 0x22 (Class=Report)
//wDescriptorLength        : 0x002B (43 bytes)
//Error reading descriptor : ERROR_GEN_FAILURE
//
//        ----------------- Endpoint Descriptor -----------------
//bLength                  : 0x07 (7 bytes)
//bDescriptorType          : 0x05 (Endpoint Descriptor)
//bEndpointAddress         : 0x86 (Direction=IN  EndpointID=6)
//bmAttributes             : 0x03 (TransferType=Interrupt)
//wMaxPacketSize           : 0x0004
// Bits 15..13             : 0x00 (reserved, must be zero)
// Bits 12..11             : 0x00 (0 additional transactions per microframe -> allows 1..1024 bytes per packet)
// Bits 10..0              : 0x04 (4 bytes per packet)
//bInterval                : 0x10 (16 ms) 0-16 is acceptable
//Data (HexDump)           :
    0x07,0x05,0x86,0x03,0x04,0x00,0x10,
};

#if(USB_HID_ENABLE)
	#define     USB_HID_INTERFACE_LEN      (sizeof(usb_hid_interface))
#else                                       
	#define     USB_HID_INTERFACE_LEN       0
#endif

//#define     UAC_HID_DESC_LEN                9
#define     USB_HID_DESC_LEN                (USB_HID_INTERFACE_LEN)

