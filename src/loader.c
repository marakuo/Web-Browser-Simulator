#include <stdio.h>
#include <time.h>
#include "loader.h"

static void delay_ms(int ms)
{
    clock_t start = clock();

    while ((double)(clock() - start) * 1000 / CLOCKS_PER_SEC < ms);
}

void enqueuePageFiles(Queue *q, const char *url)
{
    char f[QUEUE_URL_LEN];

    snprintf(f, QUEUE_URL_LEN, "%s/index.html", url);
    enqueue(q, f);

    snprintf(f, QUEUE_URL_LEN, "%s/style.css", url);
    enqueue(q, f);

    snprintf(f, QUEUE_URL_LEN, "%s/script.js", url);
    enqueue(q, f);
}

void processOne(Queue *q)
{
    char f[QUEUE_URL_LEN];

    if (!dequeue(q, f))
    {
        printf("  (queue is empty)\n");
        return;
    }

    printf("  Loading %-28s [", f);
    fflush(stdout);

    for (int i = 0; i < 10; i++)
    {
        putchar('#');
        fflush(stdout);
        delay_ms(10);
    }

    printf("] done\n");
}

void processAll(Queue *q)
{
    if (q->size == 0)
    {
        printf("  (queue is empty)\n");
        return;
    }

    while (q->size > 0)
        processOne(q);
}

void showQueue(const Queue *q)
{
    if (q->size == 0)
    {
        printf("  Queue is empty.\n");
        return;
    }

    printf("  FRONT -> ");

    for (QNode *p = q->front; p; p = p->next)
        printf("%s%s", p->file, p->next ? " -> " : "");

    printf(" <- REAR  (%d waiting)\n", q->size);
}
