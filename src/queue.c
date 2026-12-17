#include <stdlib.h>
#include <string.h>
#include "queue.h"
void queue_init(Queue *q) {
    q ->front = NULL;
    q -> rear = NULL;
    q -> size = 0 ;
}

bool queue_empty(const Queue *q) {
    return q->front == NULL;
}
int queue_size(const Queue *q) {
    return q->size;
}

bool enqueue(Queue *q, const char *file) {
    struct QNode* n = malloc(sizeof(struct QNode));
    if (n == NULL) {
        return false;
    }
    strncpy(n->file, file, QUEUE_URL_LEN - 1);
    n->file[QUEUE_URL_LEN - 1] = '\0';
    n->next=NULL;
    if (queue_empty(q)) {
        q->front = q->rear = n;
    } else {
        q->rear->next = n;
        q->rear = n;
    }
    q->size++;
    return true ;
}

bool dequeue(Queue *q, char *out) {
    if(queue_empty(q))
    {
        return false;
    }
    struct QNode* temp = q->front;
    strncpy(out , temp->file, QUEUE_URL_LEN - 1);
    out[QUEUE_URL_LEN - 1] = '\0';
    q->front= q->front->next;
    if(q->front==NULL)
        q->rear = NULL;

    free(temp);
    q->size--;
    return true;
}

bool queue_peek(const Queue *q, char *out) {
    if (queue_empty(q)) {
        return false;
    }
    struct QNode* temp = q->front;
    strncpy(out , temp->file, QUEUE_URL_LEN - 1);
    out[QUEUE_URL_LEN - 1] = '\0';
    return true;
}

void queue_clear(Queue *q) {

    char tmp[QUEUE_URL_LEN];
    while (!queue_empty(q))
    {
        dequeue(q,tmp);
    }
}