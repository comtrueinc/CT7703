#ifndef _CT_DESCRIPTOR_H_
#define _CT_DESCRIPTOR_H_

#include "settings.h" 

#ifdef	_CT_DESCRIPTOR_C_
    WORD    desc_curr_addr;	
#else
    extern WORD    desc_curr_addr;	
#endif 

void DescriptDevice(void);
void DescriptDevQualify(void);
void DescriptHidReport(void);
void DescriptStrings(BYTE index);
void DescriptStringTable(void);
void DescriptConfiguration();
#endif  //_CTUSB_DESCRIPTOR_H_
