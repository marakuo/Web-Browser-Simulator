

#ifndef WEB_BROWSER_SIMULATOR_BOOKMARKS_H
#define WEB_BROWSER_SIMULATOR_BOOKMARKS_H
#include "common.h"
typedef struct { char (*items)[URL_LEN]; int size, capacity; } Bookmarks;
#include "common.h"
void bmInit(Bookmarks *b);
int  bmAdd(Bookmarks *b, const char *url);
int  bmFind(const Bookmarks *b, const char *url);
void bmFree(Bookmarks *b);
int  bmDelete(Bookmarks *b, int index); 
void bmShow(const Bookmarks *b);
int bmSaveToFile(const Bookmarks *b, const char *filename);
int bmLoadFromFile(Bookmarks *b, const char *filename);

#endif //WEB_BROWSER_SIMULATOR_BOOKMARKS_H

