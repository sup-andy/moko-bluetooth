/************************************************************************
#
#  Copyright (c) 2019-2029  MOKOTECHNOLOGY Co., Ltd.
#  All Rights Reserved
#
#  author: lichuanhe
#  create date: 2020-8-7
# 
# Unless you and MOKOTECHNOLOGY execute a separate written software license 
# agreement governing use of this software, this software is licensed 
# to you under the terms of the GNU General Public License version 2 
# (the "GPL"), with the following added to such license:
# 
#    As a special exception, the copyright holders of this software give 
#    you permission to link this software with independent modules, and 
#    to copy and distribute the resulting executable under terms of your 
#    choice, provided that you also meet, for each linked independent 
#    module, the terms and conditions of the license of that module. 
#    An independent module is a module which is not derived from this
#    software.  The special exception does not apply to any modifications 
#    of the software.  
# 
# Not withstanding the above, under no circumstances may you combine 
# this software in any way with any other MOKOTECHNOLOGY software provided 
# under a license other than the GPL, without MOKOTECHNOLOGY's express prior 
# written consent. 
#
# Revision Table
#
*************************************************************************/


#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */

/******************************************************************************
 *                               INCLUDES                                     *
 ******************************************************************************/

#include "shm.h"

void *new_shm(int key, size_t len, bool check_exist)
{	
	int shmid = 0;
	void *shm = NULL;
	if(check_exist)
		shmid = shmget((key_t)key, sizeof(int), 0666|IPC_CREAT|IPC_EXCL);
	else
		shmid = shmget((key_t)key, len, 0666|IPC_CREAT);
	if(shmid == -1)
	{
		if(!check_exist)
			LOG(DLOG_ERR, "shmget error, %s,key=%d, len=%d, check_exist=%d", strerror(errno), key, len, check_exist);
		return NULL;
	}
	shm = shmat(shmid, 0, 0);
	if(shm == (void *)-1)
	{
		LOG(DLOG_ERR, "shmat error, %s", strerror(errno));
		return NULL;
	}
	
	LOG(DLOG_INFO, "new/get shm pid = %d, addr = %x,  key = %x, len=%d", getpid(), shm, key, len);
	return shm;
}

int put_shm(void *shm)
{	
	int ret = 0;
	if((ret = shmdt(shm)) == -1)
	{
		goto exit;
	}
	LOG(DLOG_INFO, "put shm pid = %d, addr = %x", getpid(), shm);
exit:
	return ret;
}


int *new_memint(int key)
{	
	return new_shm(key, sizeof(int), false);
}

int *renew_memint(int key)
{
	return new_shm(key, sizeof(int), true);
}

int set_memint(int *shm, int value)
{
	int ret = -1;
	if(shm == NULL)
		goto exit;
	*shm = value;

	ret = 0;
exit:
	return ret;
}

int get_memint(int *shm)
{
	int ret = -1;
	if(shm == NULL)
		goto exit;

	ret = *shm;
exit:
	return ret;
}

int put_memint(int *shm)
{
	return put_shm(shm);
}

shm_queue *init_shm_queue(uint32_t unit_size, uint32_t unit_num, int key)
{
	shm_queue *queue = NULL;
	size_t len = sizeof(shm_queue) + unit_size * unit_num;

	queue = (shm_queue *)new_shm(key, len, false);
	queue->key = key;
    queue->head = 0;
    queue->tail = 0;
	queue->unit_size=unit_size;
    queue->total = unit_num;

	return queue;
}

shm_queue *get_shm_queue(uint32_t unit_size, uint32_t unit_num, int key)
{
	shm_queue *queue = NULL;
	size_t len = sizeof(shm_queue) + unit_size * unit_num;

	queue = (shm_queue *)new_shm(key, len, false);
	if(queue->key != key)
		queue = NULL;
	return queue;
}

int free_shm_queue(shm_queue *queue)
{
	return put_shm(queue);
}

bool shm_queue_push(shm_queue *queue, void *unit)
{
	uint32_t tail;
	uint8_t *ptr = NULL;
	//printf("--------push---head=%d-tail=%d-----\n",queue->head,queue->tail);
	if(shm_queue_full(queue))
		return false;
	
	tail = queue->tail;
	ptr = queue->buffer + tail * queue->unit_size;
	//printf("%x %x %x %x, %d %d\n", queue, queue->buffer, unit, ptr, queue->tail, queue->unit_size);
	memcpy(ptr, unit, queue->unit_size);
	tail = (tail + 1) % queue->total;
	queue->tail = tail;
	return true;
}

bool shm_queue_pop(shm_queue *queue, void *unit)
{
	uint32_t head, newhead;
	uint8_t *ptr = NULL;
	//printf("--------pop---head=%d-tail=%d-----\n",queue->head,queue->tail);
	if(shm_queue_empty(queue))
		return false;

	head = queue->head;
	//printf("%x, %x %x %x, %d %d\n", queue, queue->buffer, unit, ptr, queue->head, queue->unit_size);
	ptr = queue->buffer + head * queue->unit_size;
	//printf("%p, %p %p %p, %u %u\n", queue, queue->buffer, unit, ptr, queue->head, queue->unit_size);
	memcpy(unit, ptr, queue->unit_size);
	newhead = (head + 1) % queue->total;
	//printf("YYY\n");
	//queue->head = newhead;
	__sync_bool_compare_and_swap(&queue->head, head, newhead);
	return true;
}

bool shm_queue_empty(shm_queue *queue)
{
	return (queue->tail == queue->head);
}

bool shm_queue_full(shm_queue *queue)
{
	return (((queue->tail + 1) %  queue->total) == queue->head);
}

int shm_queue_used(shm_queue *queue)
{
	uint32_t head = queue->head;
	uint32_t tail = queue->tail;
	return tail >= head ? tail - head : queue->total - head + tail;
}
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */


