#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char surname[40];
    char name[40];
    char patronymic[40];
    char position[50];
    double salary;
    Date birth;
} Employee;

// Узел односвязного списка сотрудников
typedef struct Node {
    Employee data;
    struct Node* next;
} Node;

// Функции работы со списком
Node* array_to_list(Employee* arr, int size);
void print_cell(char* text, int width);
void print_list(Node* head);
Node* search_by_surname(Node* head, char* surname);
void free_list(Node* head);

// Функции сортировки слиянием
void split_list(Node* source, Node** front, Node** back);
Node* merge_lists(Node* a, Node* b);
void merge_sort(Node** head_ref);

int main() {
    // Исходный массив структур из Работы 21 
    Employee staff[5] = {
        { "Иванов", "Иван", "Иванович", "Инженер", 65000.0,{ 15, 5, 1990 } },
        { "Петров", "Пётр", "Сергеевич", "Менеджер", 52000.0,{ 22, 8, 1988 } },
        { "Сидорова", "Анна", "Олеговна", "Бухгалтер", 58000.0,{ 10, 5, 1995 } },
        { "Кузнецов", "Алексей", "Дмитриевич", "Программист", 95000.0,{ 3, 11, 1992 } },
        { "Смирнова", "Елена", "Викторовна", "Аналитик", 74000.0,{ 19, 2, 1993 } }
    };

    char query[40];

    system("chcp 1251 > nul");

    // 1. Преобразуем массив структур в односвязный список
    Node* head = array_to_list(staff, 5);

    printf("--- Исходный связанный список сотрудников ---\n");
    print_list(head);

    // 2. Поиск сотрудника по фамилии в списке
    printf("\nВведите фамилию для поиска: ");
    scanf("%39s", query);
    Node* found = search_by_surname(head, query);
    if (found != NULL) {
        printf("Найден: %s %s %s, должность: %s, зарплата: %.2lf руб.\n",
            found->data.surname, found->data.name, found->data.patronymic,
            found->data.position, found->data.salary);
    }
    else {
        printf("Сотрудник с фамилией '%s' не найден.\n", query);
    }

    // 3. Сортировка слиянием по возрастанию зарплаты
    merge_sort(&head);

    printf("\nСписок после сортировки слиянием по зарплате\n");
    print_list(head);

    free_list(head);
    return 0;
}

// Преобразование массива в односвязный список
Node* array_to_list(Employee* arr, int size) {
    Node* head = NULL;
    Node* tail = NULL;

    for (int i = 0; i < size; i++) {
        Node* new_node = (Node*)malloc(sizeof(Node));
        if (new_node == NULL) {
            return head;
        }
        new_node->data = arr[i];
        new_node->next = NULL;

        if (head == NULL) {
            head = new_node;
            tail = new_node;
        }
        else {
            tail->next = new_node;
            tail = new_node;
        }
    }
    return head;
}

// Печать ячейки с русским текстом и точным выравниванием до правой стенки
void print_cell(char* text, int width) {
    int len = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if ((text[i] & 0xC0) != 0x80) {
            len++;
        }
    }
    printf(" %s", text);
    for (int i = len; i < width; i++) {
        printf(" ");
    }
    printf(" |");
}

// Печать всего списка с закрытыми стенками таблицы
void print_list(Node* head) {
    Node* cur = head;
    char fio_pos[150];

    printf("+------------+------------+----------------------------------------------+\n");
    printf("| Дата рожд. | Зарплата   | ФИО и должность                              |\n");
    printf("+------------+------------+----------------------------------------------+\n");
    while (cur != NULL) {
        Employee e = cur->data;
        sprintf(fio_pos, "%s %s %s (%s)", e.surname, e.name, e.patronymic, e.position);
        printf("| %02d.%02d.%04d | %10.2lf |", e.birth.day, e.birth.month, e.birth.year, e.salary);
        print_cell(fio_pos, 44);
        printf("\n");
        cur = cur->next;
    }
    printf("+------------+------------+----------------------------------------------+\n");
}

// Линейный поиск по фамилии в списке
Node* search_by_surname(Node* head, char* surname) {
    Node* cur = head;
    while (cur != NULL) {
        if (strcmp(cur->data.surname, surname) == 0) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

// Деление списка на две половины (метод быстрого и медленного указателей)
void split_list(Node* source, Node** front, Node** back) {
    Node* slow = source;
    Node* fast = source->next;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

// Слияние двух отсортированных списков по возрастанию зарплаты
Node* merge_lists(Node* a, Node* b) {
    if (a == NULL) return b;
    if (b == NULL) return a;

    Node* result = NULL;

    if (a->data.salary <= b->data.salary) {
        result = a;
        result->next = merge_lists(a->next, b);
    }
    else {
        result = b;
        result->next = merge_lists(a, b->next);
    }
    return result;
}

// Сортировка слиянием (Merge Sort)
void merge_sort(Node** head_ref) {
    Node* head = *head_ref;
    Node* a;
    Node* b;

    if (head == NULL || head->next == NULL) {
        return;
    }

    split_list(head, &a, &b);
    merge_sort(&a);
    merge_sort(&b);

    *head_ref = merge_lists(a, b);
}

// Освобождение памяти списка
void free_list(Node* head) {
    Node* cur = head;
    while (cur != NULL) {
        Node* next = cur->next;
        free(cur);
        cur = next;
    }
}
