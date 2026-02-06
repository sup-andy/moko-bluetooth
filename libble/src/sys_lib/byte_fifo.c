#include "byte_fifo.h"



void queue_lock_enable(STU_BYTE_QUEUE *Queue)
{
    while(1 == Queue->lock) {
        //wait
    }
    Queue->lock = 1;
}


void queue_lock_disable(STU_BYTE_QUEUE *Queue)
{
    Queue->lock = 0;
}


void queue_byte_init(STU_BYTE_QUEUE *Queue, uint8_t *pbuf, uint16_t buf_len)
{
    Queue->lock = 0;
    Queue->in = 0;
    Queue->out = 0;
    Queue->max_buf = buf_len;
    Queue->buf = pbuf;
}

//true: queue is empty
//false: queue have data
bool queue_byte_is_empty(STU_BYTE_QUEUE *Queue)
{
    return (Queue->in == Queue->out) ? true : false;
}


bool queue_byte_in(STU_BYTE_QUEUE *Queue, uint8_t datain)
{
    bool ret = true;

    if (((Queue->in + 1) % Queue->max_buf) == Queue->out) { //queue is full
        ret = false;
    } else {
        Queue->buf[Queue->in] = datain;
        Queue->in++;
        Queue->in %= Queue->max_buf;
    }

    return ret;
}

uint16_t queue_data_len(STU_BYTE_QUEUE *Queue)
{
    if (Queue->in >= Queue->out)
        return Queue->in - Queue->out;

    return Queue->in + Queue->max_buf - Queue->out;
}


//true: have data in queue
//false:  no data in queue
bool queue_byte_out(STU_BYTE_QUEUE *Queue, uint8_t *pdata)
{
    if (Queue->in == Queue->out) {
        return false;
    } else {
        *pdata = Queue->buf[Queue->out];
        Queue->out++;
        Queue->out %= Queue->max_buf;

        return true;
    }
}

//write buf
void queue_buf_write(STU_BYTE_QUEUE *Queue, uint8_t *buf, uint16_t buflen)
{
    for (uint16_t i = 0; i < buflen ; i++) {
        queue_byte_in(Queue, buf[i]);
    }
}

bool queue_buf_refetch(STU_BYTE_QUEUE *Queue, uint8_t *buf, uint16_t refetch_len)
{
    uint16_t index = Queue->out;

    if (refetch_len > queue_data_len(Queue))
        return false;

    for (uint16_t i = 0 ; i < refetch_len ; i++) {
        if (Queue->in == index) {
            return false;
        } else {
            buf[i] = Queue->buf[index];
            index++;
            index %= Queue->max_buf;
        }
    }

    return true;
}


uint16_t queue_buf_read(STU_BYTE_QUEUE *Queue, uint8_t *buf, uint16_t read_len)
{
    uint16_t len = queue_data_len(Queue);

    if (len >= read_len)
        len = read_len;

    for (uint16_t i = 0 ; i < len ; i++) {
        queue_byte_out(Queue, buf + i);
    }

    return len;
}


void queue_flush(STU_BYTE_QUEUE *Queue)
{
    Queue->in = Queue->out;
}


uint16_t queue_usable_len(STU_BYTE_QUEUE *Queue)
{
    //return Queue->max_buf - queue_data_len(Queue);
    return Queue->max_buf -1 - queue_data_len(Queue);
}


