#ifndef __GENERAL__QUEUE__H__
#define __GENERAL__QUEUE__H__

#include "stdint.h"
#include "stdbool.h"
#include "string.h"
#include "stdio.h"


typedef struct {
    uint16_t in;
    uint16_t out;
    uint16_t max_queue_size;
	uint16_t queue_data_size;
    uint8_t *buf;
} general_queue_t;

typedef general_queue_t* general_queue_handle ;

/*
 * @brief		创建通用队列
 *
 * @param[in]	max_queue_size,队列size
 * @param[in]	queue_data_size,队列中每个数据的数据长度
 *
 * @retval		queue句柄，如果为NULL则队列创建失败
*/
general_queue_handle general_queue_create(uint16_t max_queue_size,uint16_t queue_data_size);

/*
 * @brief		队列添加1个数据
 *
 * @param[in]	queue,队列句柄
 * @param[in]	queue_data,添加的队列数据
 *
 * @retval		0/1
*/
bool general_queue_in(general_queue_handle queue, void *queue_data);


/*
 * @brief		队列强制添加1个数据，如果队列满，则删除队列的第一个数据
 *
 * @param[in]	queue,队列句柄
 * @param[in]	queue_data,添加的队列数据
 *
*/
void general_queue_force_in(general_queue_handle queue, void *queue_data);

/*
 * @brief		获取队列中数据数量
 *
 * @param[in]	queue,队列句柄
 *
 * @retval		队列数据数量
*/
uint16_t general_queue_len(general_queue_handle queue);

/*
 * @brief		从队列中读取数据，读取后数据从队列中删除
 *
 * @param[in]	queue,队列句柄
 * @param[out]	queue_data,获取队列数据指向的指针
 *
 * @retval		函数执行结果0/1
*/
bool general_queue_out(general_queue_handle queue, void *queue_data);

/*
 * @brief		队列写多个数据
 *
 * @param[in]	queue,队列句柄
 * @param[in]	queue_data,添加的队列数据
 * @param[in]	queue_size,添加的队列数据数量
 *
*/
void general_queue_write(general_queue_handle queue, void *queue_data, uint16_t queue_size);

/*
 * @brief		从队列中读取多个数据，读取后数据从队列中删除
 *
 * @param[in]	queue,队列句柄
 * @param[out]	queue_data,获取队列数据指向的指针
 * @param[out]	queue_size,获取队列数据的数量
 *
 * @retval		实际获取队列数据数量
*/
uint16_t general_queue_read(general_queue_handle queue, void *queue_data, uint16_t queue_size);

/*
 * @brief		清除队列所有数据
 *
 * @param[in]	queue,队列句柄
*/
void general_queue_flush(general_queue_handle queue);

/*
 * @brief		获取队列可用/可写数量
 *
 * @param[in]	queue,队列句柄
 *
 * @retval		数量
*/
uint16_t general_queue_usable_len(general_queue_handle queue);



/*
 * @brief		获取队列指定index数据
 * @note		index为实际队列数据个数index，而不是数据在队列的index。比如队列有100个数据，则index 0表示这100个数据的第一个数据，而不是队列的index0
 *
 * @param[in]	queue,队列句柄
 * @param[in]	index,队列中可用数据index
 * @param[out]	queue_data,获取队列数据指向的指针
 * 
 * @retval		执行结果，0/1
*/
bool general_queue_get_index_data(general_queue_handle queue,uint16_t index,void *queue_data);


/*
 * @brief		删除队列指定index数据
 * @note		index为实际队列数据个数index，而不是数据在队列的index。比如队列有100个数据，则index 0表示这100个数据的第一个数据，而不是队列的index0
 *
 * @param[in]	queue,队列句柄
 * @param[in]	index,队列中可用数据index
*/
void general_queue_del_index_data(general_queue_handle queue,uint16_t index);


/*
 * @brief		删除队列，释放队列资源
 *
 * @param[in]	queue,队列句柄
*/
void general_queue_delete(general_queue_handle *queue);


#endif



