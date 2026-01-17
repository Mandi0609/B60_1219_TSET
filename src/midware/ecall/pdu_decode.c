
#include "pdu_decode.h"

#include <stdlib.h>
#include <string.h>

#include <stdio.h>
#include "global.h"
#define size_t  unsigned long
extern char sca_number[];
int convert_hex(uint8_t* dest, int len, const uint8_t* src)
{
    int i,j;
    //int value;
     for (i = 0, j = 0; i < len; i += 2, j++) {
        sscanf(&src[i], "%2hhx", &dest[j]);
       // sscanf(&src[i],"%2hhx", &dest[j]);
    }
/*
    for (i = 0; i < count && sscanf(src + i * 2, "%2x", &value) == 1; i++) {
        dest[i] = value;
    }
    */
    return i;
}



/*****************************************************************************
 *Function   :       hexstr2uint8_t
 *Description:       ex字符串转uint8_t类型数据
 *Notes      :
 * @param addr      字符串首地址
 * @param value     转换结束的值
 * @return  成功返回RT_EOK
 * @return      
 ****************************************************************************/
static int hexstr2uint8_t(const char *addr, uint8_t *value)
{
    uint8_t ret = RT_EOK;
    char *temp = RT_NULL;

    temp = rt_calloc(1, 3);
    if (temp == RT_NULL)
    {
       // LOG_E("no memery for hexstring to uint8_t");
        ret = -RT_ENOMEM;
        goto __exit;
    }
    strncpy(temp, addr, 2);
    //sprintf(value,"%X",temp);
    sscanf(temp, "%2hhx",value);
    //sscanf(temp, "%X", value);
    ret = RT_EOK;

    __exit:
    //
    rt_free(temp);
    return ret;
}




/*****************************************************************************
 *Function   :       decstr2uint8_t
 *Description:        dec字符串转uint8_t类型数据,仅用于处理SCTS时钟数据
 *Notes      :

 * @param addr      字符串首地址
 * @param value     转换结束的值
 * @return  成功返回RT_EOK    
 ***************************************************************************/
static int decstr2uint8_t(char *addr, uint8_t *value)
{
    uint8_t ret = RT_EOK;
    *value = (addr[0] - '0') + (addr[1] - '0') * 10;
    return ret;
}

/*****************************************************************************
 *Function   :       hexstr2number
 *Description:       hex字符串转号码字符串
 *Notes      :
 * @param addr      字符串首地址
 * @param length    字符串长度
 * @return  转换后的号码字符串指针  
 ***************************************************************************/
static char* hexstr2number(const char *addr, uint8_t length)
{
    uint8_t i = 0;
    char *str = RT_NULL;
    str = rt_calloc(1, length + 1);
    for (i = 0; i < length; i = i + 2)
    {
        str[i + 1] = addr[i];
        str[i] = addr[i + 1];
    }
    if (str[i - 1] == 'F')
        str[i - 1] = 0;
    if (str[i - 2] == 'F')
        str[i - 2] = 0;

    return str;

}

/*****************************************************************************
 *Function   :       bit7str2uint8_tstr
 *Description:       bit7压缩格式字符串还原成ascii字串
 *Notes      :
 
 * @param bit7str       待解码的压缩字符串
 * @param uint8_tstr    解码后的字符串
 * @param length        待解码的压缩字符串长度
 * @return  返回转换完成的uint8_tstr字串长度
 ***************************************************************************/
static unsigned long bit7str2uint8_tstr(const uint8_t *bit7str, uint8_t *uint8_tstr, int length)
{
    uint8_t bit_pos = 0;

    uint8_t s7_pos = 0; 
    uint8_t s8_pos = 0; 
    uint8_tstr[s8_pos] = bit7str[s7_pos] & 0x7F;

    for (bit_pos = 1, s8_pos = 1;; s8_pos++, bit_pos++)
    {
        if (s7_pos >= length)
            break;

        if (bit_pos % 8 == 0)   
            bit_pos = 0;
        else
            s7_pos++;         

        uint8_t big = (bit7str[s7_pos] << bit_pos);
        uint8_t small = (bit7str[s7_pos - 1] >> (8 - bit_pos));
        uint8_tstr[s8_pos] = (big | small) & 0x7F;

    }
    return s8_pos;
}




/**
 * 解析SCA短信息中心地址信息
 * @param data  待解析数据首地址
 * @param sca   解析结果
 * @return 解析成功返回RT_EOK
 */
static rt_err_t get_SCA_info(const char *data, SCA_t *sca)
{
    rt_err_t ret = RT_EOK;
    uint8_t number_len = 0;
    
    char *ptr;
    char *temp;
    ptr=(char *)pvPortMalloc(strlen(data)+1);
    temp=ptr;
    memcpy(ptr,data,strlen(data));
     
    hexstr2uint8_t(ptr, &sca->len);
    if (sca->len != 8)                
    {
        ret = RT_EINVAL;
        vPortFree(ptr);
        goto __exit;
    }
    
   

    ptr += 2;
    hexstr2uint8_t(ptr, &sca->type);
    if (sca->type & 0x80 == 0)    
    {
        ret = RT_EINVAL;
        goto __exit;
    }
   

    ptr += 2;
    number_len = sca->len - 1;                              
    sca->number = hexstr2number(ptr, number_len * 2);      
    if (sca->number == RT_NULL)
    {
        ret = RT_EINVAL;
        goto __exit;
    }
   

    __exit:

      vPortFree(temp);
    return ret;

}

/**
 * 解析协议数据单元类型
 * @param data  待解析数据首地址
 * @param pdu   解析结果
 * @return 解析成功返回RT_EOK
 */
static rt_err_t get_PDUType_info(const char *data, PDUType_t *pdu)
{
    rt_err_t ret = RT_EOK;
    char *ptr;
    char *temp;
    ptr=(char *)pvPortMalloc(strlen(data)+1);
    temp=ptr;
    memcpy(ptr,data,strlen(data));
    hexstr2uint8_t(ptr, &pdu->byte);
    vPortFree(temp);
    
    return ret;
}

/**
 * 解析OA/DA发送方地址/接收方地址信息
 * @param data  待解析数据首地址
 * @param oada  解析结果
 * @return 解析成功返回RT_EOK
 */
static rt_err_t get_OADA_info(const char *data, OA_DA_t *oada)
{
    rt_err_t ret = RT_EOK;
    uint8_t number_len = 0;
    char *ptr;
    char *temp;
    ptr=(char *)pvPortMalloc(strlen(data)+1);
    temp=ptr;
    memcpy(ptr,data,strlen(data));

    hexstr2uint8_t(ptr, &oada->len);
    

    ptr += 2;
    hexstr2uint8_t(ptr, &oada->type);
    if (oada->type & 0x80 == 0)    
    {
       ret = RT_EINVAL;
        goto __exit;
    }
    

    ptr += 2;
    number_len = oada->len;                            
    if (number_len % 2)
        number_len += 1;                                    
    oada->number = hexstr2number(ptr, number_len);          
    if (oada->number == RT_NULL)
    {
        ret = RT_EINVAL;
        goto __exit;
    }
   

    __exit:

      vPortFree(temp);
    return ret;

}

/**
 * 解析PID参数
 * @param data  PID参数地址
 * @param pid   解析后的值
 * @return
 */
static rt_err_t get_PID_info(const char *data, PID_t *pid)
{
    rt_err_t ret = RT_EOK;
    char *ptr;
    char *temp;
    ptr=(char *)pvPortMalloc(strlen(data)+1);
    temp=ptr;
    memcpy(ptr,data,strlen(data));
    hexstr2uint8_t(ptr, &pid->byte);
    //LOG_D("pid->byte=>0x%x\n", pid->byte);
    vPortFree(temp);
    return ret;
}

/**
 * 解析DCS参数
 * @param data  DCS参数地址
 * @param dcs   解析后的值
 * @return
 */
static rt_err_t get_DCS_info(const char *data, DCS_t *dcs)
{
    rt_err_t ret = RT_EOK;
    char *ptr;
    char *temp;
    ptr=(char *)pvPortMalloc(strlen(data)+1);
    temp=ptr;
    memcpy(ptr,data,strlen(data));
    hexstr2uint8_t(ptr, &dcs->byte);
    //LOG_D("dcs->byte=>0x%x\n", dcs->byte);
    vPortFree(temp);
    return ret;
}

/**
 * 解析SCTS参数
 * @param data  SCTS参数地址
 * @param scts  解析后的值
 * @return
 */
static rt_err_t get_SCTS_info(const char *data, SCTS_VP_t *scts)
{
    rt_err_t ret = RT_EOK;
    char *ptr;
    char *temp;
    ptr=(char *)pvPortMalloc(strlen(data)+1);
    temp=ptr;
    memcpy(ptr,data,strlen(data));
    decstr2uint8_t(ptr, &scts->year);
    ptr += 2;
    decstr2uint8_t(ptr, &scts->month);
    ptr += 2;
    decstr2uint8_t(ptr, &scts->day);
    ptr += 2;
    decstr2uint8_t(ptr, &scts->hour);
    ptr += 2;
    decstr2uint8_t(ptr, &scts->minute);
    ptr += 2;
    decstr2uint8_t(ptr, &scts->second);
    ptr += 2;
    decstr2uint8_t(ptr, &scts->timezone);
    vPortFree(temp);
    //LOG_D("scts=>%d-%d-%d %d:%d:%d +%d\n", scts->year, scts->month, scts->day, scts->hour, scts->minute, scts->second, scts->timezone);
    
    return ret;
}

/**
 * 解析数据长度及内容
 * @param data  UDL参数地址
 * @param udl   UDL的值
 * @return
 */
static rt_err_t get_UDL_info(const char *data, uint8_t *udl)
{
    rt_err_t ret = RT_EOK;
    char *ptr;
    char *temp;
    ptr=(char *)pvPortMalloc(strlen(data)+1);
    temp=ptr;
    memcpy(ptr,data,strlen(data));
    hexstr2uint8_t(ptr, udl);
    vPortFree(temp);
    return ret;
}

/**
 * 解析数据内容
 * @param data  PDU格式数据指针首地址
 * @param dcs   协议类型
 * @param udl   数据长度
 * @param ud    返回的数据
 * @return  解析成功返回RT_EOK
 */

static rt_err_t get_UD_info(const char *data, DCS_t dcs, const uint8_t udl, char **ud)
{

    int length = strlen(data);

    unsigned char  *hexstr = RT_NULL;    //鍏堟妸ascii鏍煎紡鐨刣ata杞垚hex
    
    hexstr = (unsigned char*)rt_malloc(length + 1);
   // memset(hexstr,0,length + 1);
    hexstr[length] = '\0';
    convert_hex(hexstr, length, data);
 

    LOG_HEX("hexstr", 16, hexstr, strlen(hexstr));

    switch (dcs.dcs_t.Encode)
    {
    case 0: //7bit
        *ud = (char*)pvPortMalloc(udl*sizeof(char)+5);
	memset(*ud,0,udl*sizeof(char));
        bit7str2uint8_tstr(hexstr, *ud, udl);
	(*ud)[udl]='\0';
 /*       
for(int i=0;i<udl;i++)
{
	printf("%c\n",(*ud)[i]);
}
printf("%d\n",strlen(*ud));
        LOG_HEX("7bit", 16, *ud, strlen(*ud));
*/
        break;
    case 2: //USC2
        *ud = rt_calloc(udl, sizeof(char));
        //stmcpy(*ud,hexstr);
        break;
    default:
        break;
    }
    rt_free(hexstr);
    return 0;
}

/**
 * 号码转hex字符串
 * @param dsc   转换后存储地址
 * @param src   number地址
 * @return
 */
static rt_err_t number2hexstr(char *dsc, const char *src)
{
    int length = strlen(src);
    int index = 0;
    for (; index < length; index += 2)
    {
        dsc[index] = src[index + 1];
        dsc[index + 1] = src[index];
    }
    if (length % 2) //闀垮害涓哄鏁帮紝鍙渶瑕佽ˉF
    {
        dsc[length - 1] = 'F';
    }
    return RT_EOK;
}



/**
 * 释放sms_data_t指针及成员指针指向的空间
 * @param sms
 */
void sms_submit_free(SMS_Submit_t *sms)
{
    rt_free(sms->sca.number);
    rt_free(sms->da.number);
    rt_free(sms->user_data);
    rt_free(sms);
    //Debug_Printf(PRINT_LEVEL_LOG,"sms_submit_free sms :  = %x\n",sms);
}

/**
 * 释放sms_data_t指针及成员指针指向的空间
 * @param sms
 */
void sms_deliver_free(SMS_Deliver_t *sms)
{
    rt_free(sms->sca.number);
    rt_free(sms->oa.number);
    rt_free(sms->user_data);
    rt_free(sms);
}

/**
 * 解析接收方PDU格式数据
 * @param data      来自短信模块的数据
 * @return  解析后的sms_data_t结构体指针
 */
SMS_Deliver_t* sms_deliver_parse(const char *data)
{

    uint8_t err_code = 0;
    SMS_Deliver_t *sms = RT_NULL;
    sms = rt_calloc(1, sizeof(SMS_Deliver_t));
    if (sms == RT_NULL)
    {
        err_code = 1;
        goto __exit;
    }

    if (get_SCA_info(data, &sms->sca) != RT_EOK)
    {
        err_code = 2;
        goto __exit;
    }

    data += (sms->sca.len + 1) * 2;
    if (get_PDUType_info(data, &sms->pdu) != RT_EOK)
    {
        err_code = 3;
        goto __exit;
    }

    data += 2;
    if (get_OADA_info(data, &sms->oa) != RT_EOK)
    {
        err_code = 4;
        goto __exit;
    }

    data += 4;
    data += (sms->oa.len % 2) ? (sms->oa.len + 1) : sms->oa.len;    
    if (get_PID_info(data, &sms->pid) != RT_EOK)
    {
        err_code = 5;
        goto __exit;
    }

    data += 2;
    if (get_DCS_info(data, &sms->dcs) != RT_EOK)
    {
        err_code = 6;
        goto __exit;
    }

    data += 2;
    if (get_SCTS_info(data, &sms->scts) != RT_EOK)
    {
        err_code = 7;
        goto __exit;
    }

    data += 14;
    if (get_UDL_info(data, &sms->user_data_length) != RT_EOK)
    {
        err_code = 8;
        goto __exit;
    }

    data += 2;
    if (get_UD_info(data, sms->dcs, sms->user_data_length, &sms->user_data) != RT_EOK)
    {
        err_code = 9;
        goto __exit;
    }

   // LOG_D("parse ok\n");
    __exit:

    if (!err_code)
      sms_deliver_free(sms);
        return sms;

    //LOG_E("sms parse failed,error code %d", err_code);
    sms_deliver_free(sms);
    return NULL;
}


/**
 * 将ASCII码转换为7bit格式的ascii码
 * @param pSrc      ascii码数据
 * @param pDst      编码后的数据
 * @param nSrcLength      ascii码数据长度
 * @return  编码后的7bi数据指针
 */
int   gsmEncode7bit(const   unsigned char*   pSrc,   unsigned   char*   pDst,   int   nSrcLength)  
{  
  int   nSrc; 
  int   nDst; 
  int   nChar; 
  unsigned   char   nLeft; 
  
 
  nSrc   =   0;  
  nDst   =   0;  
  

  while   (nSrc   <=   nSrcLength)  
  {  

    nChar   =   nSrc   &   7;  
    

    if(nChar   ==   0)  
    {  

      nLeft   =   *pSrc;  
    }  
    else  
    {  

      *pDst   =   (*pSrc   <<   (8-nChar))   |   nLeft;  
      

      nLeft   =   *pSrc   >>   nChar;  
      
      

      
      pDst++;  
      nDst++;  
    }  
    

    pSrc++;  
    nSrc++;  
  }  
  

  return   nDst;  
}   

/**
 * 根据编码格式进行编码
 * @param dst      编码后的数据长度
 * @param dcs      编码格式
 * @param datalength      短信内容数据
 * @param userdata      短信内容数据长度
 * @return  编码后的UDA数据指针
 */
static rt_err_t create_UD_info(uint8_t *dst, DCS_t dcs, uint8_t datalength, char *userdata)
{
    int udl = datalength;                
    unsigned char hexstr[350];

    switch (dcs.dcs_t.Encode)
    {
    case 0: //7bit

        udl=gsmEncode7bit(userdata,hexstr,datalength);
        break;
    case 2: //USC2
        datalength = datalength > 70 ? 70 : datalength; 

        break;
    default:
        break;
    }
    for (int i = 0; i < udl; i++)
    {
        sprintf(dst, "%02X", hexstr[i]);
        dst += 2;
    }
    //free(hexstr);
    return RT_EOK;
}
/**
 * 生成DA格式数据
 * @param data      DA的数据
 * @param da      DA数据的长度
 * @return  
 */
static rt_err_t create_DA_info(char* data, OA_DA_t da)
{
    char *ptr = data;
    sprintf(ptr, "%02X", da.len);
    ptr += 2;
    sprintf(ptr, "%02X", da.type);
    ptr += 2;
    number2hexstr(ptr, da.number);
}
/**
 * 生成短信格式信息结构体
 * @param sms      存储生成的结构体
 * @param date      短信内容
 * @return  
 */
void sms_submit_create(SMS_Submit_t sms,uint8_t *date)
{
    uint8_t *sms_str ;
    uint8_t *ptr ;
    m_printf("aotu ecall debug - 6-1\r\n");
    sms_str = rt_calloc(256, sizeof(uint8_t));
    if(sms_str ==NULL)
    {
     Debug_Printf(PRINT_LEVEL_LOG,"----->    MALLOC ERROR   \n");
    return;
    }
    m_printf("aotu ecall debug - 6-2\r\n");
    memset(sms_str,0,256);

    ptr = sms_str;
//    create_SCA_info(ptr, sms.sca);
    sprintf(ptr, "%02X", 0);            
    ptr += strlen(ptr);
    sprintf(ptr, "%02X", sms.pdu.byte);
    ptr += 2;
    sprintf(ptr, "%02X", sms.mr.byte);
    ptr += 2;
    create_DA_info(ptr, sms.da); //phone number
    ptr += strlen(ptr);
    sprintf(ptr, "%02X", sms.pid.byte);  //pid
    ptr += 2;
    sprintf(ptr, "%02X", sms.dcs.byte);   //type
    ptr += 2;
    uint32_t temp=0xc4;
    //create_VPrel_info(ptr, temp);
    sprintf(ptr, "%02X", temp);
    ptr += 2;
    sprintf(ptr, "%02X", sms.user_data_length);
    ptr += 2;
    m_printf("aotu ecall debug - 6-3\r\n");
    //uint8_t temp_2[300];
    //printf("sms.user_data:%s\n",sms.user_data);
    //binary2pdu(sms.user_data, strlen(sms.user_data), temp_2);
   // printf("DATE:%s\n",temp_2);
   // sprintf(ptr, "%s", temp_2);
    create_UD_info(ptr, sms.dcs, sms.user_data_length, sms.user_data);
    //Debug_Printf(PRINT_LEVEL_LOG,"----->%s   11\n",__func__);
    memcpy(date,sms_str,strlen(sms_str));
    m_printf("aotu ecall debug - 6-4\r\n");
    //Debug_Printf(PRINT_LEVEL_LOG,"----->%s   12\n",__func__);
    vPortFree(sms_str);
    //Debug_Printf(PRINT_LEVEL_LOG,"----->%s   312n",__func__);
    return ;

}
/**
 * 生成短信内容的结构体
 * @param da_number      目标发送手机号码
 * @param user_data      短信内容
 * @return  
 */
SMS_Submit_t* sms_submit_create_english_object(const char *da_number, const char *user_data)
{
   // char sca_number[] = "00";
 //   Debug_Printf(PRINT_LEVEL_LOG,"----->sms_sca:%s\n",sca_number);
    Debug_Printf(PRINT_LEVEL_LOG,"----->sms_number:%s\n",da_number);
    SMS_Submit_t *sms_sub = RT_NULL;
    m_printf("aotu ecall debug - 1\r\n");
    sms_sub = rt_calloc(1, sizeof(SMS_Submit_t));
    m_printf("aotu ecall debug - 2\r\n");
    if(sms_sub ==NULL)
    {
     Debug_Printf(PRINT_LEVEL_LOG,"----->    MALLOC ERROR   \n");
     
    }
    sms_sub->sca.len = 8;
    sms_sub->sca.type = 0x91;
    sms_sub->sca.number = rt_calloc(strlen(sca_number) + 1, sizeof(char));
    if(sms_sub->sca.number ==NULL)
    {
     Debug_Printf(PRINT_LEVEL_LOG,"----->    MALLOC ERROR   \n");
     
    }
    
    m_printf("aotu ecall debug - 3\r\n");
    memcpy(sms_sub->sca.number, sca_number, strlen(sca_number));

    sms_sub->pdu.byte = 0x11;
    sms_sub->mr.byte = 0;

    sms_sub->da.len = strlen(da_number);
    sms_sub->da.type = 0;
    m_printf("sms_sub->da.type = %02x\r\n",sms_sub->da.type);
    sms_sub->da.number = rt_calloc(strlen(da_number) + 1, sizeof(char));
    memset(sms_sub->da.number,0,strlen(da_number) + 1);
    m_printf("aotu ecall debug - 4\r\n");
    if(sms_sub->da.number ==NULL)
    {
     Debug_Printf(PRINT_LEVEL_LOG,"----->    MALLOC ERROR   \n");
     
    }
    
    memcpy(sms_sub->da.number, da_number, strlen(da_number));
    sms_sub->pid.byte = 0;
    sms_sub->dcs.byte = 0;  //鑻辨枃
    //dcs_t.Encode

    sms_sub->vp.rel = 1440;
    sms_sub->user_data_length = strlen(user_data);
    sms_sub->user_data = rt_calloc(strlen(user_data) + 1, sizeof(char));
    
    m_printf("aotu ecall debug - 5\r\n");
    if(sms_sub->user_data  ==NULL)
    {
     Debug_Printf(PRINT_LEVEL_LOG,"----->    MALLOC ERROR   \n");
    
    }
    
    
    memcpy(sms_sub->user_data, user_data, strlen(user_data));
    
    //Debug_Printf(PRINT_LEVEL_LOG,"sms_submit_create_english_object sms :  = %x\n",sms_sub);
    return sms_sub;
}
