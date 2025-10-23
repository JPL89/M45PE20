// @File		M45PE20.C		
// @Author		JOSIMAR PEREIRA LEITE
// @country		Brazil
// @Date		20/10/25
//
//
// Copyright (C) 2024  JOSIMAR PEREIRA LEITE
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
#include "m45pe16.h"

void M45PE20_spi_write(unsigned char data)
{
    for(unsigned char i = 0; i < 8; i++)
    {            
        if(data & 0x80) 
            M45PE20_SDI = 1; 
        else 
            M45PE20_SDI = 0;  
        
        data = (unsigned char)(data << 1);
        
        __asm__ __volatile__("nop"); 
        M45PE20_SCK = 1;
        __asm__ __volatile__("nop");        
        M45PE20_SCK = 0;    
        __asm__ __volatile__("nop");
    }    
}
//----------------------------------------------
//
//
//
unsigned char M45PE20__spi_read(void)
{
    unsigned char data = 0;
    
    for(unsigned char i = 0; i < 8; i++)
    {
        data <<= 1;
        if(M45PE20_SDO) data |= 1;
        
        __asm__ __volatile__("nop");
        M45PE20_SCK = 1;
        __asm__ __volatile__("nop");
        M45PE20_SCK = 0;        
        __asm__ __volatile__("nop");
    }
    
    return ((unsigned char) data);
}
//----------------------------------------------
//
//
//
unsigned long M45PE20_get_sector_number(unsigned char sector)
{
	return ((unsigned long)(65536 * sector));
}
//----------------------------------------------
//
//
//
unsigned long M45PE20_get_page_number(unsigned char page)
{
    return ((unsigned long)(256 * page));
}
//----------------------------------------------
//
//
//
void M45PE20_write_enable(void)
{
    M45PE20_CS = 0;    
    M45PE20_spi_write(M45PE20_COMMAND_WRITE_ENABLE);
    M45PE20_CS = 1;
}
//----------------------------------------------
//
//
//
void M45PE20_write_disable(void)
{
    M45PE20_CS = 0;    
    M45PE20_spi_write(M45PE20_COMMAND_WRITE_DISABLE);
    M45PE20_CS = 1;
}
//----------------------------------------------
//
//
//
unsigned char M45PE20_read_status_register(void)
{                     
    unsigned char data = 0;
    
    M45PE20_CS = 0;    
    M45PE20_spi_write(M45PE20_COMMAND_READ_STATUS);
    data = M45PE20__spi_read();
    M45PE20_CS = 1;        
    return ((unsigned char) data);
}
//----------------------------------------------
//
//
//
void M45PE20_sector_erase(unsigned long address)
{
    M45PE20_write_enable();    
    M45PE20_CS = 0;
    M45PE20_spi_write(M45PE20_COMMAND_SETOR_ERASE); 
    M45PE20_spi_write((unsigned char)((address >> 16) & 0xFF));
    M45PE20_spi_write((unsigned char)((address >> 8) & 0xFF));
    M45PE20_spi_write((unsigned char)(address & 0xFF));
    M45PE20_CS = 1;    
    M45PE20_write_disable();    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }
}
//----------------------------------------------
//
//
//
void M45PE20_page_erase(unsigned long address)
{
    M45PE20_write_enable();    
    M45PE20_CS = 0;
    M45PE20_spi_write(M45PE20_COMMAND_PAGE_ERASE); 
    M45PE20_spi_write((unsigned char)((address >> 16) & 0xFF));
    M45PE20_spi_write((unsigned char)((address >> 8) & 0xFF));
    M45PE20_spi_write((unsigned char)(address & 0xFF));
    M45PE20_CS = 1;    
    M45PE20_write_disable();    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }
}
//----------------------------------------------
//
//
//
void M45PE20_write_status_register(unsigned char data)
{
    M45PE20_write_enable();
    
    M45PE20_CS = 0;
    M45PE20_spi_write(M45PE20_COMMAND_WRITE_STATUS);
    M45PE20_spi_write((unsigned char)data);
    M45PE20_CS = 1;
    
    M45PE20_write_disable();
    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }
}
//----------------------------------------------
//
//
//
// DEVICE ID 2 BYTE; MANUFACTURER: C2H, MEMORY TYPE: 20H
// DEVICE INDIVIDUAL  13H for IDM45PE20
void M45PE20_read_identification(unsigned char *manufacturer,
unsigned char *Memory_type, unsigned char *Memory_capacity,
unsigned char *CFD_length, unsigned char *CFD_content)
{
    M45PE20_write_disable();
    
    M45PE20_CS = 0;    
    M45PE20_spi_write(0x9F);
    *manufacturer = M45PE20__spi_read();
    *Memory_type = M45PE20__spi_read();
    *Memory_capacity = M45PE20__spi_read();
    M45PE20__spi_read();
    M45PE20__spi_read();
    M45PE20_CS = 1;
    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }
    
}
void M45PE20_read_bytes_at_higher_speed(unsigned long address, int size, unsigned char buf[])
{                     
    M45PE20_CS = 0;    
    M45PE20_spi_write(M45PE20_COMMAND_READ_BYTES_AT_HIGHER_SPEED);    
    
    M45PE20_spi_write((unsigned char)((address >> 16) & 0xFF));
    M45PE20_spi_write((unsigned char)((address >> 8) & 0xFF));
    M45PE20_spi_write((unsigned char)(address & 0xFF));

    for(int i = 0; i < size; i++)
    {            
        buf[i] = M45PE20__spi_read(); 
    }    
    M45PE20_CS = 1;
    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }
}
//----------------------------------------------
//
//
//
void M45PE20_read_bytes(unsigned long address, int size, unsigned char buf[])
{                     
    M45PE20_CS = 0;    
    M45PE20_spi_write(M45PE20_COMMAND_READ_DATA);    
    
    M45PE20_spi_write((unsigned char)((address >> 16) & 0xFF));
    M45PE20_spi_write((unsigned char)((address >> 8) & 0xFF));
    M45PE20_spi_write((unsigned char)(address & 0xFF));

    for(int i = 0; i < size; i++)
    {            
        buf[i] = M45PE20__spi_read(); 
    }    
    M45PE20_CS = 1;
    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }
}
//----------------------------------------------
//
//
//
void M45PE20_page_program(unsigned long address, unsigned char buf[])
{
    M45PE20_write_enable();
        
    M45PE20_CS = 0;     
    M45PE20_spi_write(M45PE20_COMMAND_PAGE_PROGRAM);        
    M45PE20_spi_write((unsigned char)((address >> 16) & 0xFF));
    M45PE20_spi_write((unsigned char)((address >> 8) & 0xFF));
    M45PE20_spi_write((unsigned char)(address & 0xFF));
    for(int i = 0; i < 256; i++)
    {                
        M45PE20_spi_write(buf[i]);
    }    
    M45PE20_CS = 1; 
    M45PE20_write_disable();
    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }  
}
//----------------------------------------------
//
//
//
void M45PE20_page_write(unsigned long address, unsigned char buf[])
{
    M45PE20_write_enable();      
    M45PE20_CS = 0;     
    M45PE20_spi_write(M45PE20_COMMAND_PAGE_WRITE);    
    M45PE20_spi_write((unsigned char)((address >> 16) & 0xFF));
    M45PE20_spi_write((unsigned char)((address >> 8) & 0xFF));
    M45PE20_spi_write((unsigned char)(address & 0xFF));
    for(int i = 0; i < 256; i++)  M45PE20_spi_write(buf[i]);  
    M45PE20_CS = 1;     
    M45PE20_write_disable();    
    // CHECK BUSY
    unsigned char status = 1;
    while(status)
    {        
        status = M45PE20_read_status_register();
        status &= 0x1;
    }  
}
//----------------------------------------------
//
//
//
void M45PE20_page_write_nocmd(unsigned long address, unsigned char data)
{

}
//----------------------------------------------
//
//
//
void M45PE20_deep_power_down(void)
{
    M45PE20_CS = 0;
    M45PE20_spi_write(M45PE20_COMMAND_DEEP_POWER_DOWN);
    M45PE20_CS = 1;
}
//----------------------------------------------
//
//
//
void M45PE20_release_from_deep_power_down(void)
{
    M45PE20_CS = 0;
    M45PE20_spi_write(M45PE20_COMMAND_RELEASE_FROM_DEEP_POWER_DOWN);
    M45PE20_CS = 1;
}
//----------------------------------------------
//
//
//
void M45PE20_init(void)
{
    M45PE20_SCK_TRIS = 0;
    M45PE20_SDI_TRIS = 0;
    M45PE20_SDO_TRIS = 1;
    M45PE20_CS_TRIS = 0;
    
    M45PE20_CS = 1;
}