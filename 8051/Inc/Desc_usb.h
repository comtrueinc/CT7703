#include "global.h"
#include "format1.h"

#ifndef _CTUSB_DESCRIPTOR_H_
#define _CTUSB_DESCRIPTOR_H_

#ifdef  _CT_DESCRIPTOR_C_

#define     USB_HID_ENABLE                     	HID_ENABLE
#define     USB_CDC_ENABLE                    	CDC_ENABLE
#define     USB_IAP2_ENABLE                    	IAP2_ENABLE

#define     HID_ENDPOINT_INT_OUT                0x05
#define     HID_ENDPOINT_INT_IN                 0x86

#define     CDC0_ENDPOINT_INT_IN                0x84
#define     CDC1_ENDPOINT_BULK_OUT              0x07            
#define     CDC1_ENDPOINT_BULK_IN               0x88            

//for playback
#define     PIT_ID                              0x01
#define     PFU_ID                              0x03
#define     POT_ID                              0x04
#define     PCS_ID                              0x05
#define     PMX_ID                              0x06
#define     SFU_ID                              0x07

//for record
#define     RIT0_ID                             0x08        //Mic
#define     RIT1_ID                             0x09        //LineIn
#define     RSU_ID                              0x0A
#define     RFU_ID                              0x0B
#define     FFU_ID                              0x0C
#define     ROT_ID                              0x0D
#define     RCS_ID                              0x0F

#define     ALT_RECORD_16B_CH                   0x02 
// bmChannelConfig
#define     ALT_RECORD_16B_CH_CONFIG            0x03,0x00,0x00,0x00         
//------------------------------------------------------

typedef struct _DESCRIPTOR_INFO_
{
    WORD    len;
    BYTE    *buffer;
}DESCRIPTOR_INFO, *PDESCRIPTOR_INFO;

#include	"Desc_uac1.h"
#include	"Desc_uac2.h"
#include	"Desc_hid.h"
#include	"Desc_iap2.h"
#include	"Desc_cdc.h"

// UAC1 Device Descriptor Data
//code BYTE uac1_device_desc_buffer[]={
//    0x12,0x01,0x10,0x01,0xEF,0x02,0x01,0x40,0xC6,0x2F,0x01,0x80,0x01,0x01,0x01,0x02,   // Base = 0x0600 - 0x0603
//    0x03,0x01,                                                               // Base = 0x0604 - 0x0604
//    };
/* USB Standard Device Descriptor */
code BYTE uac1_device_desc_buffer[] = {
    0x12,                               /* bLength */
    0x01,                               /* bDescriptorType */
//    LOBYTE(UAC1_TYPE),HIBYTE(UAC1_TYPE),/* bcdUSB (1.10) */
    LOBYTE(USB_TYPE),HIBYTE(USB_TYPE),  /* bcdUSB (1.10) */
    0x00,                               /* bDeviceClass */
    0x00,                               /* bDeviceSubClass */
    0x00,                               /* bDeviceProtocol */
    0x40,                               /* bMaxPacketSize0 (64) */
    LOBYTE(VID1),HIBYTE(VID1),            /* idVendor */
    LOBYTE(PID1),HIBYTE(PID1),            /* idProduct */
    0x01,0x01,                          /* bcdDevice (1.00) */
    0x01,                               /* iManufacturer */
    0x02,                               /* iProduct */
    0x03,                               /* iSerialNumber */
    0x01                                /* bNumConfigurations */
};
#define     CT_UAC1_DEVICE_DESC_LEN   sizeof(uac1_device_desc_buffer)

// UAC1 Device Qualify Descriptor Data
code BYTE uac1_dev_qualify_buffer[]={
    0x0A,0x06,0x10,0x01,0xEF,0x02,0x01,0x40,0x01,0x00,                                 // Base = 0x06E4 - 0x06E6
    };
#define     CT_UAC1_DEV_QUALIFY_DESC_LEN   sizeof(uac1_dev_qualify_buffer)

code DESCRIPTOR_INFO string_table1[] = 
{
    { MANUFACTURER_NAME_LEN1,    MANUFACTURER_NAME1 }, 
    { PRODUCT_NAME_LEN1,         PRODUCT_NAME1 }, 
    { SERIAL_NUMBER_LEN1,        SERIAL_NUMBER1 }, 
    { PLAYBACK_NAME_LEN,        PLAYBACK_NAME }, 
    { RECORD_NAME_LEN,          RECORD_NAME }, 
    { HID_NAME_LEN,             HID_NAME }, 
#if(SUPPORT_IAP2)
    { IAP_NAME_LEN,             IAP_NAME },
#endif
};

#define     UAC1_STRINGS_MAX_COUNT          (sizeof(string_table1)/sizeof(string_table1[0]))     

//#define     UAC1_INTERFACE_NUM              (1+UAC1_PLAY0_ENABLE+UAC1_REC0_ENABLE+USB_HID_ENABLE+USB_CDC0_ENABLE+USB_CDC1_ENABLE+USB_IAP2_ENABLE)
#define     UAC1_INTERFACE_NUM              (1+UAC1_PLAY0_ENABLE+UAC1_REC0_ENABLE+USB_HID_ENABLE+USB_CDC_ENABLE*2+USB_IAP2_ENABLE)

#define     UAC1_CONFIG_DESC_LEN            (9+USB_AUDIO1_DESC_LEN+USB_HID_DESC_LEN+USB_CDC_DESC_LEN+USB_IAP2_DESC_LEN)    

// Configuration Descriptor index 0
code BYTE uac1_config_header[]={
//      ---------------- Configuration Descriptor -----------------
//bLength                  : 0x09 (9 bytes)
//bDescriptorType          : 0x02 (Configuration Descriptor)
//wTotalLength             : 0x00E1 (225 bytes)
//bNumInterfaces           : 0x04
//bConfigurationValue      : 0x01
//iConfiguration           : 0x00 (No String Descriptor)
//bmAttributes             : 0xC0
// D7: Reserved, set 1     : 0x01
// D6: Self Powered        : 0x01 (yes)
// D5: Remote Wakeup       : 0x00 (no)
// D4..0: Reserved, set 0  : 0x00
//MaxPower                 : 0x14 (40 mA)
    0x09,0x02,LE_ARRAY(UAC1_CONFIG_DESC_LEN),UAC1_INTERFACE_NUM,0x01,0x00,POWER_CONFIG,
};	

code DESCRIPTOR_INFO config_desc_table1[] = 
{
    { 9,    						    uac1_config_header }, 
    { 9,         					    uac1_audio_control_default }, 
    { UAC1_AUDIO_CONTROL_HEADER_LEN,    uac1_audio_control_header }, 
    { UAC1_AUDIO_CONTROL_LEN,           uac1_audio_control }, 
    { UAC1_AUDIO_STREAMING_LEN,   	    uac1_audio_streaming }, 
#if (USB_HID_ENABLE == 1)
    { USB_HID_INTERFACE_LEN,            usb_hid_interface }, 
#endif
#if (USB_IAP2_ENABLE == 1) 
    { USB_IAP2_DESC_LEN,                usb_iap2_interface },
#endif 
};
#define UAC1_CONFIG_MAX_COUNT           (sizeof(config_desc_table1)/sizeof(config_desc_table1[0]))     


// UAC2 Device Descriptor Data
/* USB Standard Device Descriptor */
code BYTE uac2_device_desc_buffer[] = {
    0x12,                               /* bLength */
    0x01,                               /* bDescriptorType */
    LOBYTE(USB_TYPE),HIBYTE(USB_TYPE),  /* bcdUSB (1.10/2.00) */
    0xEF,                               /* bDeviceClass */
    0x02,                               /* bDeviceSubClass */
    0x01,                               /* bDeviceProtocol */
    0x40,                               /* bMaxPacketSize0 (64) */
    LOBYTE(VID2),HIBYTE(VID2),            /* idVendor */
    LOBYTE(PID2),HIBYTE(PID2),            /* idProduct */
    0x01,0x02,                          /* bcdDevice (1.00) */
    0x01,                               /* iManufacturer */
    0x02,                               /* iProduct */
    0x03,                               /* iSerialNumber */
    0x01                                /* bNumConfigurations */
};
#define     CT_UAC2_DEVICE_DESC_LEN   sizeof(uac2_device_desc_buffer)

// UAC2 Device Qualify Descriptor Data
code BYTE uac2_dev_qualify_buffer[]={
    0x0A,0x06,0x00,0x02,0xEF,0x02,0x01,0x40,0x01,0x00,                                 // Base = 0x06E4 - 0x06E6
};
#define     CT_UAC2_DEV_QUALIFY_DESC_LEN   sizeof(uac2_dev_qualify_buffer)

// UAC2 Other Speed Config Descriptor Data
code BYTE uac2_os_config_buffer[]={
    0x09, 0x07, 0x71, 0x00, 0x03, 0x01, 0x00, 0xC0, 0x00, 
    0x09, 0x04, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 
    0x09, 0x24, 0x01, 0x00, 0x01, 0x28, 0x00, 0x01, 0x01, 
    0x0C, 0x24, 0x02, 0x01, 0x01, 0x01, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 
    0x0A, 0x24, 0x06, 0x03, 0x01, 0x01, 0x03, 0x02, 0x02, 0x00, 
    0x09, 0x24, 0x03, 0x04, 0x01, 0x03, 0x00, 0x03, 0x00, 
    0x09, 0x04, 0x01, 0x00, 0x00, 0x01, 0x02, 0x00, 0x04, 
    0x09, 0x04, 0x01, 0x01, 0x01, 0x01, 0x02, 0x00, 0x00, 
    0x07, 0x24, 0x01, 0x01, 0x01, 0x01, 0x00, 
    0x0E, 0x24, 0x02, 0x01, 0x02, 0x02, 0x10, 0x02, 0x44, 0xAC, 0x00, 0x80, 0xBB, 0x00, 
    0x09, 0x05, 0x01, 0x09, 0xF0, 0x00, 0x01, 0x00, 0x00,
    0x07, 0x25, 0x01, 0x01, 0x00, 0x01, 0x00, 
};
#define     CT_UAC2_OS_CONFIG_DESC_LEN   sizeof(uac2_os_config_buffer)

code DESCRIPTOR_INFO string_table2[] =
{
    { MANUFACTURER_NAME_LEN2,   MANUFACTURER_NAME2 },
    { PRODUCT_NAME_LEN2,        PRODUCT_NAME2 },
    { SERIAL_NUMBER_LEN2,       SERIAL_NUMBER2 },
    { PLAYBACK_NAME_LEN,        PLAYBACK_NAME },
    { RECORD_NAME_LEN,          RECORD_NAME },
    { HID_NAME_LEN,             HID_NAME },
#if(IAP2_ENABLE)
    { IAP_NAME_LEN,             IAP_NAME },
#endif
};

#define 	UAC2_STRINGS_MAX_COUNT          (sizeof(string_table2)/sizeof(string_table2[0]))

//#define     UAC2_INTERFACE_NUM				(UAC2_CONTROL_ENABLE+UAC2_PLAY0_ENABLE+UAC2_REC0_ENABLE+USB_HID_ENABLE+USB_CDC0_ENABLE+USB_CDC1_ENABLE+USB_IAP2_ENABLE)
#define     UAC2_INTERFACE_NUM				(UAC2_CONTROL_ENABLE+UAC2_PLAY0_ENABLE+UAC2_REC0_ENABLE+USB_HID_ENABLE+USB_CDC_ENABLE*2+USB_IAP2_ENABLE)

#define		UAC2_CONFIG_DESC_LEN            (9+USB_AUDIO2_DESC_LEN+USB_HID_DESC_LEN+USB_CDC_DESC_LEN+USB_IAP2_DESC_LEN)

// Configuration Descriptor index 0
code BYTE uac2_config_header[]={
//      ---------------- Configuration Descriptor -----------------
//bLength                  : 0x09 (9 bytes)
//bDescriptorType          : 0x02 (Configuration Descriptor)
//wTotalLength             : 0x00E1 (225 bytes)
//bNumInterfaces           : 0x04
//bConfigurationValue      : 0x01
//iConfiguration           : 0x00 (No String Descriptor)
//bmAttributes             : 0xC0
// D7: Reserved, set 1     : 0x01
// D6: Self Powered        : 0x01 (yes)
// D5: Remote Wakeup       : 0x00 (no)
// D4..0: Reserved, set 0  : 0x00
//MaxPower                 : 0x14 (40 mA)
    0x09,0x02,LE_ARRAY(UAC2_CONFIG_DESC_LEN),UAC2_INTERFACE_NUM,0x01,0x00,POWER_CONFIG,
};

code DESCRIPTOR_INFO config_desc_table2[] =
{
    { 9,                                uac2_config_header },           //Configuration Descriptor
    { 8,                                uac2_iad_descriptor },          //IAD Descriptor
    { 9,                                uac2_audio_control_if0 },       //Interface Descriptor
    { UAC2_AUDIO_CONTROL_HEADER_LEN,    uac2_audio_control_header },
    { UAC2_AUDIO_CONTROL_LEN,           uac2_audio_control },
#if (UAC2_PLAY0_ENABLE)
    { UAC2_AUDIO_STREAMING1_LEN,   	    uac2_audio_streaming_if1 },
#endif
#if (UAC2_REC0_ENABLE)
    { UAC2_AUDIO_STREAMING2_LEN,   	    uac2_audio_streaming_if2 },
#endif
#if (USB_HID_ENABLE)
    { USB_HID_DESC_LEN,                 usb_hid_interface },
#endif
#if (USB_CDC_ENABLE)
    { USB_CDC_IAD_LEN,                  usb_cdc_iad_desc },
    { USB_CDC0_IF_LEN,                  usb_cdc_control_if },
    { USB_CDC1_IF_LEN,                  usb_cdc_data_if },
#endif
#if (USB_IAP2_ENABLE)
    { USB_IAP2_DESC_LEN,                usb_iap2_interface },
#endif
};

#define UAC2_CONFIG_MAX_COUNT           (sizeof(config_desc_table2)/sizeof(config_desc_table2[0]))


#endif //_CTUSB_DESCRIPTOR_C_
#endif //_CTUSB_UAC2_DESCRIPTOR_H_
