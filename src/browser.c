#include <stdio.h>
#include <string.h>
#include "browser.h"

#define BLANK_PAGE "about:blank"

static void set_current(Tab *tab, const char *src) {
    strncpy(tab->current, src, max_url_len - 1);
    tab->current[max_url_len - 1] = '\0';
}

int visit(TabList *t, const char *url) {
    if (!t || !t->active) return 0;
    Tab *tab = t->active;

    if (!url || url[0] == '\0') {
        printf("  Usage: visit <url>\n");
        return 0;
    }
    if (strlen(url) >= max_url_len) {
        printf("  URL is too long (max %d characters).\n", max_url_len - 1);
        return 0;
    }

    int remember = (strcmp(tab->current, BLANK_PAGE) != 0);
    if (remember && stack_full(&tab->back)) {
        printf("  History is full (%d pages): can't visit a new page.\n", MAX);
        return 0;
    }

  
    if (remember) stack_push(&tab->back, tab->current);


    stack_clear(&tab->forward);

    
    set_current(tab, url);
    printf("  Opening %s ...\n", tab->current);
    return 1;
}

int goBack(TabList *t) {
    if (!t || !t->active) return 0;
    Tab *tab = t->active;
    char prev[max_url_len];

   
    if (stack_empty(&tab->back)) {
        printf("  Can't go back: no previous page.\n");
        return 0;
    }

    stack_pop(&tab->back, prev);                 
    stack_push(&tab->forward, tab->current);     
    set_current(tab, prev);
    printf("  <- Back to %s\n", tab->current);
    return 1;
}

int goForward(TabList *t) {
    if (!t || !t->active) return 0;
    Tab *tab = t->active;
    char next[max_url_len];

    if (stack_empty(&tab->forward)) {
        printf("  Can't go forward: no next page.\n");
        return 0;
    }

    stack_pop(&tab->forward, next);             
    stack_push(&tab->back, tab->current);       
    set_current(tab, next);
    printf("  -> Forward to %s\n", tab->current);
    return 1;
}