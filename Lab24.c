#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Структуры для Задания 1 (Стек символов на массиве)
typedef struct {
    int top_idx;
    char items[MAX_LEN];
} CharStack;

void init_stack(CharStack* st);
int is_stack_empty(CharStack* st);
int is_stack_full(CharStack* st);
int push_char(CharStack* st, char ch);
char pop_char(CharStack* st);
char peek_char(CharStack* st);
void show_stack(CharStack* st);

// Структуры для Задания 2 (Очередь символов на списке)
typedef struct CharNode {
    char ch;
    struct CharNode* next;
} CharNode;

typedef struct {
    CharNode* head;
    CharNode* tail;
} CharQueue;

void init_cqueue(CharQueue* q);
void put_cqueue(CharQueue* q, char ch);
char get_cqueue(CharQueue* q);

// Структуры для Задания 3, Вариант 6 (Очередь целых чисел)
typedef struct NumNode {
    int val;
    struct NumNode* next;
} NumNode;

typedef struct {
    NumNode* head;
    NumNode* tail;
} NumQueue;

void init_nqueue(NumQueue* q);
void put_nqueue(NumQueue* q, int val);
int get_nqueue(NumQueue* q, int* ok);

int main() {
    char text[MAX_LEN];
    CharStack st;
    CharQueue cq;
    NumQueue nq;
    int count, num, limit, ok;

    system("chcp 1251 > nul");

    // ЗАДАНИЕ 1: Стек символов на массиве
    printf("ЗАДАНИЕ 1: Стек символов\n");
    init_stack(&st);

    printf("Введите строку: ");
    fgets(text, MAX_LEN, stdin);
    text[strcspn(text, "\n")] = '\0';

    for (int i = 0; text[i] != '\0'; i++) {
        push_char(&st, text[i]);
    }

    printf("Содержимое стека (от вершины ко дну):\n");
    show_stack(&st);
    printf("\n\n");

    // ЗАДАНИЕ 2: Очередь символов на связанном списке
    printf("ЗАДАНИЕ 2: Очередь символов\n");
    init_cqueue(&cq);

    for (int i = 0; text[i] != '\0'; i++) {
        put_cqueue(&cq, text[i]);
    }

    printf("Извлечение из очереди (по порядку):\n");
    while (cq.head != NULL) {
        printf("%3c,", get_cqueue(&cq));
    }
    printf("\n\n");

    // ЗАДАНИЕ 3 (Вариант 6): Удаление из очереди чисел меньше заданного
    printf("ЗАДАНИЕ 3 (Вариант 6): Очередь целых чисел\n");
    init_nqueue(&nq);

    printf("Сколько чисел добавить в очередь? ");
    scanf("%d", &count);

    printf("Введите %d целых чисел: ", count);
    for (int i = 0; i < count; i++) {
        scanf("%d", &num);
        put_nqueue(&nq, num);
    }

    printf("Введите пороговое число (удалить все меньшие): ");
    scanf("%d", &limit);

    // Фильтруем очередь, используя только операции постановки и извлечения
    for (int i = 0; i < count; i++) {
        int current = get_nqueue(&nq, &ok);
        if (ok && current >= limit) {
            put_nqueue(&nq, current);
        }
    }

    printf("Очередь после удаления чисел меньше %d:\n", limit);
    if (nq.head == NULL) {
        printf("Очередь пуста.");
    }
    else {
        while (nq.head != NULL) {
            int val = get_nqueue(&nq, &ok);
            printf("%d ", val);
        }
    }
    printf("\n");

    return 0;
}

// Реализация стека
void init_stack(CharStack* st) {
    st->top_idx = 0;
}

int is_stack_empty(CharStack* st) {
    if (st->top_idx == 0) return 1;
    return 0;
}

int is_stack_full(CharStack* st) {
    if (st->top_idx == MAX_LEN - 1) return 1;
    return 0;
}

int push_char(CharStack* st, char ch) {
    if (is_stack_full(st)) return 0;
    st->top_idx++;
    st->items[st->top_idx] = ch;
    return 1;
}

char pop_char(CharStack* st) {
    if (is_stack_empty(st)) return '\0';
    char ch = st->items[st->top_idx];
    st->top_idx--;
    return ch;
}

char peek_char(CharStack* st) {
    if (is_stack_empty(st)) return '\0';
    return st->items[st->top_idx];
}

void show_stack(CharStack* st) {
    int i = st->top_idx;
    while (i > 0) {
        printf("%3c,", st->items[i]);
        i--;
    }
}

// Реализация очереди символов
void init_cqueue(CharQueue* q) {
    q->head = NULL;
    q->tail = NULL;
}

void put_cqueue(CharQueue* q, char ch) {
    CharNode* node = (CharNode*)malloc(sizeof(CharNode));
    if (node == NULL) return;
    node->ch = ch;
    node->next = NULL;

    if (q->tail == NULL) {
        q->head = node;
        q->tail = node;
    }
    else {
        q->tail->next = node;
        q->tail = node;
    }
}

char get_cqueue(CharQueue* q) {
    if (q->head == NULL) return '\0';
    CharNode* temp = q->head;
    char ch = temp->ch;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return ch;
}

// Реализация очереди целых чисел
void init_nqueue(NumQueue* q) {
    q->head = NULL;
    q->tail = NULL;
}

void put_nqueue(NumQueue* q, int val) {
    NumNode* node = (NumNode*)malloc(sizeof(NumNode));
    if (node == NULL) return;
    node->val = val;
    node->next = NULL;

    if (q->tail == NULL) {
        q->head = node;
        q->tail = node;
    }
    else {
        q->tail->next = node;
        q->tail = node;
    }
}

int get_nqueue(NumQueue* q, int* ok) {
    if (q->head == NULL) {
        *ok = 0;
        return 0;
    }
    NumNode* temp = q->head;
    int val = temp->val;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    *ok = 1;
    return val;
}
