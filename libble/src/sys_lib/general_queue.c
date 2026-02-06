#include <assert.h>
#include <assert.h>
#include <assert.h>
#include "general_queue.h"
#include "sys_lib.h"

/*
	IN==OUT 表示空
	in+1%max_buf==out 表示满，所以队列中最大能存储的数据长度为queue_size-1
	如果要定义实际存储指定长度的队列，定义的时候需要多定义一个data_size的长度
*/

general_queue_handle general_queue_create(uint16_t max_queue_size,uint16_t queue_data_size)
{
	uint32_t malloc_len = sizeof(general_queue_t) + queue_data_size*(max_queue_size+1);
	general_queue_handle queue = (general_queue_t*)malloc(malloc_len);
	if(queue==NULL)
		return NULL;
	memset(queue,0,malloc_len);
	queue->max_queue_size = max_queue_size+1;
	queue->queue_data_size = queue_data_size;
	queue->buf = (uint8_t*)queue+sizeof(general_queue_t);
	return queue;
}

//true: queue is empty
//false: queue have data
static bool general_queue_is_empty(general_queue_handle queue)
{
	assert(queue!=NULL);
    return (queue->in == queue->out) ? true : false;
}


bool general_queue_in(general_queue_handle queue, void *queue_data)
{
    bool ret = true;
	assert(queue!=NULL);
    if (((queue->in + 1) % queue->max_queue_size) == queue->out) //queue is full
	{ 
        ret = false;
    } 
	else 
	{
		memcpy(queue->buf+queue->in*queue->queue_data_size,(uint8_t*)queue_data,queue->queue_data_size);
        queue->in++;
        queue->in %= queue->max_queue_size;
    }

    return ret;
}

void general_queue_force_in(general_queue_handle queue, void *queue_data)
{
	assert(queue!=NULL);
    if (((queue->in + 1) % queue->max_queue_size) == queue->out) //queue is full
	{ 
		//del head data
        queue->out++;
		queue->out %= queue->max_queue_size;
    } 


	memcpy(queue->buf+(uint32_t)queue->in*queue->queue_data_size,(uint8_t*)queue_data,queue->queue_data_size);
    queue->in++;
    queue->in %= queue->max_queue_size;
}


uint16_t general_queue_len(general_queue_handle queue)
{
	assert(queue!=NULL);
    if (queue->in >= queue->out)
        return queue->in - queue->out;

    return queue->in + queue->max_queue_size - queue->out;
}


//true: have data in queue
//false:  no data in queue
bool general_queue_out(general_queue_handle queue, void *queue_data)
{
	assert(queue!=NULL);
    if (queue->in == queue->out) 
	{
        return false;
    }
	else 
	{
		memcpy((uint8_t *)queue_data,queue->buf+queue->out*queue->queue_data_size,queue->queue_data_size);
        queue->out++;
        queue->out %= queue->max_queue_size;

        return true;
    }
}

//write buf
void general_queue_write(general_queue_handle queue, void *queue_data, uint16_t queue_size)
{
	assert(queue!=NULL);
    for (uint16_t i = 0; i < queue_size ; i++) 
	{
        general_queue_in(queue, queue_data+i*queue->queue_data_size);
    }
}




uint16_t general_queue_read(general_queue_handle queue, void *queue_data, uint16_t queue_size)
{
	assert(queue!=NULL);
    uint16_t size = general_queue_len(queue);

    if (size >= queue_size)
        size = queue_size;

    for (uint16_t i = 0 ; i < size ; i++) 
	{
        general_queue_out(queue, (uint8_t*)queue_data + i*queue->queue_data_size);
    }

    return size;
}


void general_queue_flush(general_queue_handle queue)
{
	assert(queue!=NULL);
    queue->in = queue->out;
}


uint16_t general_queue_usable_len(general_queue_handle queue)
{
	assert(queue!=NULL);
    return queue->max_queue_size - general_queue_len(queue);
}

bool general_queue_get_index_data(general_queue_handle queue,uint16_t index,void *queue_data)
{
	assert(queue!=NULL);
	uint16_t queue_len = general_queue_len(queue);
	if(queue_len==0 || queue_len <=index)	
		return 0;
	uint16_t data_index = (index+queue->out)%queue->max_queue_size;
	memcpy(queue_data,queue->buf+data_index*queue->queue_data_size,queue->queue_data_size);
	return 1;
}

void general_queue_del_index_data(general_queue_handle queue,uint16_t index)
{
	assert(queue!=NULL);
	uint16_t queue_len = general_queue_len(queue);
	if(queue_len==0 || queue_len <=index)	
		return ;

	uint16_t data_index = (index+queue->out)%queue->max_queue_size;
	
	if(queue->in>data_index)
	{
		memcpy(queue->buf+data_index*queue->queue_data_size,queue->buf+(data_index+1)*queue->queue_data_size,(queue->in-data_index-1)*queue->queue_data_size);
		queue->in--;
	}
	else
	{
		memcpy(queue->buf+data_index*queue->queue_data_size,queue->buf+(data_index+1)*queue->queue_data_size,(queue->max_queue_size-data_index-1)*queue->queue_data_size);
		if(queue->in)
		{
			memcpy(queue->buf+(queue->max_queue_size-1)*queue->queue_data_size,queue->buf,queue->queue_data_size);
			memcpy(queue->buf,queue->buf+queue->queue_data_size,(queue->in-1)*queue->queue_data_size);
		}
		queue->in = (queue->in+queue->max_queue_size-1)%queue->max_queue_size;
	}
}


void general_queue_delete(general_queue_handle *queue)
{
	if(*queue )
	{
		safe_free(*queue);
		*queue = NULL;
	}
}

