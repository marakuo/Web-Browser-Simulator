

#include "bookmarks.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void bmInit(Bookmarks *b)
{
    // set the bookmark with size = 0 and capacity = 2
    b ->capacity = 2;
    b ->size = 0;
    b->items = calloc(b->capacity , sizeof(*b->items));

    // check if memory allocation is successfully
    if (b->items == NULL)
    {
        printf("Memory allocation Fail ! \n");
        b->capacity = 0;
    }

}

int  bmAdd(Bookmarks *b, const char *url)
{
    // check if memory allocation is successfully 
    if (b->items == NULL)
    {
        printf("memory allocation fail !\n");
        return -1;
    }
    // check if url is repeated
    if (bmFind(b,url) >= 0)
    {
        printf("Please Try a different one! \n");
        return 0;
    }
    
    // check if dynamic array is full
    if(b->size == b->capacity)
    {
        int old_capacity = b->capacity;
        void* temp = realloc(b->items  , 2 * b->capacity * sizeof(*b->items));
        if(temp == NULL)
        {
            printf("Memory allocation Failed !\n");
            return -1;
        }
        b->capacity = 2 * b->capacity;
        b->items = temp;
        memset(b->items + old_capacity, 0, (b->capacity - old_capacity) * sizeof(*b->items));
        printf("Size is doubled successfully ! \n");
    }

    // add url to the dynamic array
    strncpy(b->items[b->size],url, URL_LEN - 1);
    b->items[b->size][URL_LEN - 1] = '\0';
    b->size++;
    return 1;
}

int  bmFind(const Bookmarks *b, const char *url)
{
    // check if memory allocation is successfully 
    if (b->items == NULL)
    {
        return -2;
    }

    // find the url in the dynamic array
    for(int i = 0; i < b->size; i++)
    {
        if(strcmp(b->items[i], url) == 0)
        {
            return i;
        }
    }

    return -1;
}


void bmFree(Bookmarks *b)
{
    free(b->items);
    b->items = NULL;
    b->capacity = 0;
    b->size = 0;
}
void bmShow(const Bookmarks *b) {
    if (b == NULL || b->size <= 0) {
        printf("  No bookmarks yet.\n");
        return;
    }

    for (int i = 0; i < b->size; i++) {
        printf("  %d. * %s\n", i + 1, b->items[i]);
    }
}

int bmDelete(Bookmarks *b, int index) {
    if (b == NULL || b->items == NULL) {
        return 0;
    }
    if (index < 1 || index > b->size) {
        return 0;
    }

    for (int i = index - 1; i < b->size - 1; i++) {
        strcpy(b->items[i], b->items[i + 1]);
    }

    b->size--;
    return 1;
}
int bmSaveToFile(const Bookmarks *b, const char *filename) {
    if (b == NULL || filename == NULL) {
        return 0;
    }

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }

    for (int i = 0; i < b->size; i++) {
        fprintf(fp, "%s\n", b->items[i]);
    }

    fclose(fp);
    return 1;
}
int bmLoadFromFile(Bookmarks *b, const char *filename) {
    if (b == NULL || b->items == NULL || filename == NULL) {
        return 0;
    }

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }

    b->size = 0;
    char line[URL_LEN];

    while (b->size < b->capacity && fgets(line, URL_LEN, fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] != '\0') {
            strcpy(b->items[b->size], line);
            b->size++;
        }
    }

    fclose(fp);
    return 1;
}
