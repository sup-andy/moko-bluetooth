#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */
#include <osapi.h>
#include <assert.h>
#include "hash.h"

static item *hash_new_item(void)
{
    item *bucket = NULL;
	bucket = (item *)mallocz(sizeof(item));
	INIT_LIST_HEAD(&bucket->head);

    return bucket;
}

static void hash_free_item(item *bucket, int is_sub)
{
	assert(bucket != NULL);
	
	if(is_sub) {
		safe_free(bucket);
	} else {
		memset(bucket, 0, sizeof(item));
		INIT_LIST_HEAD(&bucket->head);
	}
}

static unsigned int hash_index(uint8_t *mac, size_t hash_size)
{
    unsigned int hash = 0;
    unsigned int x = 0;
    int i = 0; 
    for (i = 0; i < MAC_HEX_LEN; i++) 
	{
        hash = (hash << 4) + (*mac++);
        if ((x = hash & 0xF0000000L) != 0) 
		{
            hash ^= (x >> 24);
            hash &= ~x;
        }
    }
    
    return (hash & 0x7FFFFFFF) % hash_size;
}

int hash_init(hash_table **hash, size_t hash_size) 
{
	int index;
    (*hash) = (hash_table *)mallocz(sizeof(hash_table));
    if ((*hash) == NULL) 
        return -1;
    
    (*hash)->hash_size = hash_size;
    (*hash)->buckets = (item *)mallocz(sizeof(item) * hash_size);
    if ((*hash)->buckets == NULL) 
        return -1;

	pthread_mutex_init(&(*hash)->mutex, NULL);
	for(index = 0; index < hash_size; index++)
		INIT_LIST_HEAD(&((*hash)->buckets[index].head));
	return 0;
}

int hash_find(hash_table *hash, uint8_t *mac, item **result)
{
    assert(mac != NULL);
	assert(hash != NULL);
	assert(result != NULL);
    int index = 0;
    item *bucket = NULL;
	item *pre_bucket = NULL;

	index = hash_index(mac, hash->hash_size);
	bucket = &hash->buckets[index];
    for (pre_bucket = bucket; bucket != NULL; bucket = bucket->next)
	{
        if (bucket->used && !memcmp(mac, bucket->mac, MAC_HEX_LEN)) 
		{
            (*result) = bucket;
            return 1;
        }
		pre_bucket = bucket;
    }
    (*result) = pre_bucket;
    return 0;
}


int hash_insert(item *bucket, uint8_t *mac, struct list_head *list) 
{
	assert(mac != NULL);
    assert(list != NULL);
    assert(bucket != NULL);

	if(!bucket->used)
	{
		bucket->used = 1;
		memcpy(bucket->mac, mac, MAC_HEX_LEN);
		if(bucket->next == NULL)
			bucket->next = hash_new_item();
	}
	list_add_tail(list, &bucket->head);
    return 0;
}


void hash_flush(hash_table *hash, struct list_head *head)
{    
	assert(hash != NULL);
	int index = 0;
	int is_sub = 0;
	//int countx = 0;
	item *bucket = NULL, *pre_bucket = NULL;
	struct list_head *p = NULL, *n = NULL;

	for(index = 0; index < hash->hash_size; index++)
	{
		pthread_mutex_lock(&hash->mutex);
		bucket = &hash->buckets[index];
		if(!bucket->used)
		{
			pthread_mutex_unlock(&hash->mutex);
			continue;
		}
		//countx = 0;
		for (is_sub = 0; bucket != NULL; is_sub++)
		{
			list_for_each_safe(p, n, &bucket->head)
			{
				list_del_init(p);
				if(head != NULL)
					list_add_tail(p, head);
			}
			//countx++;
			pre_bucket = bucket;
			bucket = bucket->next;
			
			hash_free_item(pre_bucket, is_sub);
	    }
		//if(countx != 2)
		//	printf("%s, countx=[%d].\n",__FUNCTION__,countx-1);
		
		pthread_mutex_unlock(&hash->mutex);
	}	
}
#if 0
int hash_insert_value(item *bucket, uint8_t *mac, void *value, size_t size) 
{
    assert(value != NULL);
    assert(bucket != NULL);

	if(!bucket->used) {
		bucket->used = 1;	
		memcpy(bucket->mac, mac, MAC_HEX_LEN);
		if(bucket->value == NULL)
			bucket->value = mallocz(size);
		if(bucket->next == NULL)
			bucket->next = hash_new_item();
	}
	memcpy(bucket->value, value, size);
    return 0;
}

int hash_remove_value(hash_table *hash, uint8_t *mac)
{
    assert(hash != NULL);
    assert(mac != NULL);
	int is_sub = 0;
    int index = hash_index(mac, hash->hash_size);
    item *bucket = &hash->buckets[index];
    item *next_bucket = NULL, *pre_bucket = bucket;
	
	for (is_sub = 0; bucket != NULL; is_sub++)
	{
	    if (bucket->used && !memcmp(mac, bucket->mac, MAC_HEX_LEN)) 
		{			
			if(is_sub)
			{	
				pre_bucket->next = bucket->next;
				safe_free(bucket->value);
				hash_free_item(bucket, is_sub);
				return 1;
			} else {
				if(bucket->next) {
					next_bucket = bucket->next;
					memcpy(bucket, bucket->next, sizeof(item));
					hash_free_item(next_bucket, is_sub + 1);
				} else {
					safe_free(bucket->value);
					hash_free_item(bucket, is_sub);
				}
				return 1;
			}
				
	    }
		pre_bucket = bucket;
		bucket = bucket->next;
	}
    
    return 0;
}

int hash_for_each_value(hash_table *hash, item **bucket)
{
    assert(hash != NULL);
    static int index = 0; 

tonext:
	if((*bucket) == NULL)
	{
		(*bucket) = &hash->buckets[index];
		if((++index) == hash->hash_size)
		{
			index = 0;
			return 0;
		}
	}
	else
	{
		(*bucket) = (*bucket)->next;
		if((*bucket) == NULL)
			goto tonext;
	}
	
	if(!(*bucket)->used) {
		goto tonext;
	}
	
	return 1;
}
#endif
void hash_free(hash_table *hash)
{
	assert(hash != NULL);
	hash_flush(hash, NULL);		
	safe_free(hash->buckets);
	safe_free(hash);
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

