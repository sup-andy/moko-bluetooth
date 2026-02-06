#ifndef __HASH_H__
#define __HASH_H__

typedef struct _bucket 
{
	int8_t              used;
    uint8_t 			mac[MAC_HEX_LEN];
	struct list_head 	head;
	void*				value; 				
    struct _bucket* 	next;
} item;

typedef struct{
	pthread_mutex_t mutex;
    item* buckets;
	size_t hash_size;
} hash_table;



int hash_init(hash_table **hash, size_t hash_size);
int hash_find(hash_table *hash, uint8_t *mac, item **result);
int hash_insert(item *bucket, uint8_t *mac, struct list_head *list);
void hash_flush(hash_table *hash, struct list_head *head);
void hash_free(hash_table *hash);
#endif
