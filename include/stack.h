#ifndef WEB_BROWSER_SIMULATOR_STACK_H
#define WEB_BROWSER_SIMULATOR_STACK_H
#include "common.h"
#define MAX 100
#define max_url_len URL_LEN

typedef struct stack {
    char data[MAX][max_url_len];
    int top;
}Stack;

void stack_init(Stack *stack);
int stack_empty(const Stack *stack);
int stack_full(const Stack *stack);
int stack_size(const Stack *stack);
int stack_push(Stack *stack,const char *url);
int stack_pop(Stack *stack,char *url);
int stack_peek(Stack *stack,char *url);
void stack_clear(Stack *stack);

void showHistory(const Stack *back, const Stack *forward, const char *current);

#endif //WEB_BROWSER_SIMULATOR_STACK_H