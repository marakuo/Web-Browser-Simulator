#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stack.h"
#include "queue.h"
#include "tabs.h"
#include "browser.h"
#include "bookmarks.h"
#include "loader.h"
#include "ui.h"

#define LINE_LEN 512

int main(void) {
    TabList tabs;
    Bookmarks bm;
    Queue q;

    /* ---------- 1. Initialization ---------- */
    tabsInit(&tabs);          /* creates the first tab (about:blank) */
    bmInit(&bm);
    bmLoadFromFile(&bm, "bookmarks.txt");
    if (bm.items == NULL) {
        printf("Memory allocation failed.\n");
        freeAllTabs(&tabs);
        return 1;
    }
    queue_init(&q);

    printf("=== Web Browser Simulator ===\n");
    printf("Type 'help' to see the commands.\n");

    char line[LINE_LEN];
    char cmd[64];
    char arg[LINE_LEN];

    /* ---------- 2. Main loop ---------- */
    while (1) {
        drawBar(&tabs);
        printf("> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL)
            break;                       /* EOF (Ctrl+D / Ctrl+Z) */

        if (strchr(line, '\n') == NULL) {   /* line too long: drop the rest */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }

        cmd[0] = '\0';
        arg[0] = '\0';
        /* first word = command, rest of the line = argument */
        if (sscanf(line, "%63s %511[^\n]", cmd, arg) < 1)
            continue;                    /* empty line */

        /* remove trailing spaces from the argument */
        for (size_t n = strlen(arg); n > 0 && strchr(" \t\r", arg[n - 1]); n--)
            arg[n - 1] = '\0';

        if (strcmp(cmd, "visit") == 0) {
            /* README: each successful visit enqueues index.html, style.css, script.js */
            if (visit(&tabs, arg)) {
                /* load the page files through their own queue so the
                   user's 'download' queue is left untouched */
                Queue pageQ;
                queue_init(&pageQ);
                enqueuePageFiles(&pageQ, tabs.active->current);
                processAll(&pageQ);
            }
        }
        else if (strcmp(cmd, "back") == 0) {
            goBack(&tabs);
        }
        else if (strcmp(cmd, "forward") == 0) {
            goForward(&tabs);
        }
        else if (strcmp(cmd, "history") == 0) {
            showHistory(&tabs.active->back, &tabs.active->forward,
                        tabs.active->current);
        }
        else if (strcmp(cmd, "newtab") == 0) {
            Tab *t = openTab(&tabs);
            if (t) printf("  Opened tab %d\n", t->id);
            else   printf("  Could not open a new tab.\n");
        }
        else if (strcmp(cmd, "closetab") == 0) {
            int id = tabs.active->id;            /* default: active tab */
            if (arg[0] != '\0') id = atoi(arg);
            if (close_Tab(&tabs, id)) printf("  Tab %d closed.\n", id);
            else                      printf("  No tab with id %d.\n", id);
        }
        else if (strcmp(cmd, "tabs") == 0) {
            list_Tabs(&tabs);
        }
        else if (strcmp(cmd, "switch") == 0) {
            if (arg[0] == '\0') {
                printf("  Usage: switch <id>\n");
            } else {
                int id = atoi(arg);
                if (switchTab(&tabs, id)) printf("  Switched to tab %d\n", id);
                else                      printf("  No tab with id %d.\n", id);
            }
        }
        else if (strcmp(cmd, "bookmark") == 0) {
            if (strcmp(tabs.active->current, "about:blank") == 0) {
                printf("  Can't bookmark a blank page.\n");
            } else {
                int r = bmAdd(&bm, tabs.active->current);
                if (r == 1) printf("  Bookmarked %s\n", tabs.active->current);
                else if (r == 0) printf("  Already bookmarked.\n");
                else printf("  Could not add bookmark.\n");
            }
        }
        else if (strcmp(cmd, "bookmarks") == 0) {
            bmShow(&bm);
        }
        else if (strcmp(cmd, "delbookmark") == 0) {
            if (arg[0] == '\0') {
                printf("  Usage: delbookmark <n>\n");
            } else if (bmDelete(&bm, atoi(arg))) {
                printf("  Bookmark deleted.\n");
            } else {
                printf("  Invalid bookmark number.\n");
            }
        }
        else if (strcmp(cmd, "download") == 0) {
            if (arg[0] == '\0') printf("  Usage: download <file>\n");
            else if (enqueue(&q, arg)) printf("  Added to queue: %s\n", arg);
            else printf("  Could not add to queue.\n");
        }
        else if (strcmp(cmd, "queue") == 0) {
            showQueue(&q);
        }
        else if (strcmp(cmd, "process") == 0) {
            processOne(&q);
        }
        else if (strcmp(cmd, "help") == 0) {
            help();
        }
        else if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else {
            printf("  Unknown command '%s'. Type 'help'.\n", cmd);
        }
    }

    /* ---------- 3. Cleanup ---------- */
    bmSaveToFile(&bm, "bookmarks.txt");
    bmFree(&bm);
    queue_clear(&q);
    freeAllTabs(&tabs);

    printf("Goodbye!\n");
    return 0;
}