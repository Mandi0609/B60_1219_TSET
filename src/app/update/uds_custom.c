#include <FreeRTOS.h>
#include <task.h>

uint8_t xorData[4] = {0x55, 0x56, 0x5A, 0xA6};

//×Ö½Ú×ªint
static uint32_t bytesToInt(uint8_t *data)
{
    uint32_t value;
    value = (uint32_t)(((data[0] & 0xFF) << 24)
            | ((data[1] & 0xFF) << 16)
            | ((data[2] & 0xFF) << 8)
            | (data[3] & 0xFF));
    return value;
}

uint32_t GetKey_Level1(uint8_t *Seed)
{
    uint8_t calData[4] = {0}, returnKey[4] = {0};
    
    for(int i = 0; i < 4; i++)
    {
        calData[i] = Seed[i] ^ xorData[i];
    }
    
    returnKey[0] = ((calData[3] & 0x0F) << 4) | (calData[3] & 0xF0);
    returnKey[1] = ((calData[1] & 0x0F) << 4) | ((calData[0] & 0xF0) >> 4);
    returnKey[2] = (calData[1] & 0xF0) | ((calData[2] & 0xF0) >> 4);
    returnKey[3] = ((calData[0] & 0x0F) << 4) | (calData[2] & 0x0F);
   
    return bytesToInt(returnKey);
}

uint32_t GetKey_Level3(uint8_t *Seed)
{
    uint8_t calData[4] = {0}, returnKey[4] = {0};
    
    for(int i = 0; i < 4; i++)
    {
        calData[i] = ((Seed[i] & 0xF8) >> 3) ^ xorData[i];
    }
    
    returnKey[0] = ((calData[3] & 0x07) << 5) | ((calData[0] & 0xF8) >> 3);
    returnKey[1] = ((calData[0] & 0x07) << 5) | (calData[2] & 0x1F);
    returnKey[2] = (calData[1] & 0xF8) | ((calData[3] & 0xE0) >> 5);
    returnKey[3] = ((calData[2] & 0xF8) << 4) | (calData[1] & 0x07);
    
    return bytesToInt(returnKey);
}

uint32_t GetKey_Level11(uint8_t *Seed)
{
    uint8_t calData[4] = {0}, returnKey[4] = {0};
    
    for(int i = 0; i < 4; i++)
    {
        calData[i] = Seed[i] ^ xorData[i];
    }
    
    returnKey[0] = ((calData[2] & 0x03) << 6) | ((calData[3] & 0xFC) >> 2);
    returnKey[1] = ((calData[3] & 0x03) << 6) | (calData[0] & 0x3F);
    returnKey[2] = (calData[0] & 0xFC) | ((calData[1] & 0xC0) >> 6);
    returnKey[3] = (calData[1] & 0xFC) | (calData[2] & 0x03);
   
    return bytesToInt(returnKey);
}