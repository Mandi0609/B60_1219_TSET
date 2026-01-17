#ifndef INCLUDE_RING_BUFFER_EX_H_
#define INCLUDE_RING_BUFFER_EX_H_

#include <stdio.h>
#include <FreeRTOS.h>
//#include <board.h>
//#include <clock_cfg.h>
//#include <debug.h>
//#include <irq.h>
//#include <irq_num.h>
//#include <pinmux_cfg.h>
//#include <regs_base.h>
//#include <reset_cfg.h>
//#include <task.h>
//#include <types.h>
#include <string.h>


typedef struct {
    uint8_t *source;  //缓冲区指针
    uint32_t br;      //读指针
    uint32_t bw;      //写指针
    uint32_t btoRead; //可用字节数
    uint32_t length;  //缓冲区大小
}ringbuffer_t;


static inline void create_ringBuffer(ringbuffer_t *ringBuf, uint8_t *buf, uint32_t buf_len)
{
	ringBuf->br         = 0;
	ringBuf->bw         = 0;
	ringBuf->btoRead    = 0;
	ringBuf->source     = buf;
	ringBuf->length     = buf_len;
//	printf("create ringBuffer->length = %d\n", ringBuf->length);
}

static inline void clear_ringBuffer(ringbuffer_t *ringBuf)
{
	ringBuf->br         = 0;
	ringBuf->bw         = 0;
	ringBuf->btoRead    = 0;

	//no need do this casue r_ptr and w_prt has change
//	memset((uint8_t *)ringBuf->source, 0, ringBuf->length);
}


static inline uint32_t write_ringBuffer(uint8_t *buffer, uint32_t size, ringbuffer_t *ringBuf)
{
	uint32_t len            = 0;
	uint32_t ringBuf_bw     = ringBuf->bw;
	uint32_t ringBuf_len    = ringBuf->length;
	uint8_t *ringBuf_source = ringBuf->source;

	if( (ringBuf_bw + size) <= ringBuf_len  )
	{
		memcpy(ringBuf_source + ringBuf_bw,buffer, size);
	}
	else
	{
		len = ringBuf_len - ringBuf_bw;
		memcpy(ringBuf_source + ringBuf_bw, buffer, len);
		memcpy(ringBuf_source, buffer + len, size - len);
	}

	ringBuf->bw = (ringBuf->bw + size) % ringBuf_len;
	ringBuf->btoRead += size;

	return size;
}


static inline uint32_t read_ringBuffer(uint8_t *buffer, uint32_t size, ringbuffer_t *ringBuf)
{
	uint32_t len            = 0;
	uint32_t ringBuf_br     = ringBuf->br;
	uint32_t ringBuf_len    = ringBuf->length;
    uint8_t *ringBuf_source = ringBuf->source;

    if(ringBuf->btoRead == 0) return 0;
    if(size > ringBuf->btoRead) size = ringBuf->btoRead;

	if( (ringBuf_br + size ) <= ringBuf_len )
	{
		memcpy(buffer, ringBuf_source + ringBuf_br, size);
	}
	else
	{
		len = ringBuf_len - ringBuf_br;
		memcpy(buffer, ringBuf_source + ringBuf_br, len);
		memcpy(buffer + len, ringBuf_source, size - len);
	}

	ringBuf->br = (ringBuf->br + size) % ringBuf_len;
	ringBuf->btoRead -= size;

	return size;
}


static inline uint32_t get_ringBuffer_btoRead(ringbuffer_t *ringBuf)
{
	return ringBuf->btoRead;
}


static inline uint32_t get_ringBuffer_length(ringbuffer_t *ringBuf)
{
	return ringBuf->length;
}


#endif /* INCLUDE_RING_BUFFER_EX_H_ */
