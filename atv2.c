#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *tail;
    size_t size;
} Stack;

void stack_init(Stack *s) {
    s->tail = NULL;
    s->size = 0;
}

bool stack_is_empty(const Stack *s) {
    return s->tail == NULL;
}

size_t stack_size(const Stack *s) {
    return s->size;
}

bool stack_push(Stack *s, int value) {
    Node *n = malloc(sizeof(Node));
    if (!n) return false;
    n->data = value;

    if (s->tail == NULL) {
        n->next = n;
        s->tail = n; 
    } else {
        n->next = s->tail->next;
        s->tail->next = n;
    }
    s->size++;
    return true;
}

bool stack_peek(const Stack *s, int *out) {
    if (s->tail == NULL) return false;
    Node *head = s->tail->next;
    if (out) *out = head->data;
    return true;
}

bool stack_pop(Stack *s, int *out) {
    if (s->tail == NULL) return false;

    Node *head = s->tail->next;
    if (s->tail == head) {
        if (out) *out = head->data;
        free(head);
        s->tail = NULL;
    } else {
        s->tail->next = head->next;
        if (out) *out = head->data;
        free(head);
    }
    s->size--;
    return true;
}

void stack_clear(Stack *s) {
    if (s->tail == NULL) return;
    Node *cur = s->tail->next; 
    Node *next;
    for (size_t i = 0; i < s->size; ++i) {
        next = cur->next;
        free(cur);
        cur = next;
    }
    s->tail = NULL;
    s->size = 0;
}

void stack_print(const Stack *s) {
    if (s->tail == NULL) {
        printf("[vazia]\n");
        return;
    }
    Node *cur = s->tail->next; 
    printf("Topo -> ");
    for (size_t i = 0; i < s->size; ++i) {
        printf("%d ", cur->data);
        cur = cur->next;
    }
    printf("\n");
}
