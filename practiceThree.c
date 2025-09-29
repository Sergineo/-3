#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <stdbool.h>

// Задание 1

// struct Str1
// {
//   int x;
//   int y;
// };

// struct Str2
// {
//   int z;
//   int w;
// };

// int main()
// {
//   int n;
//   printf("Введите размер массивов по структуре:\n");
//   scanf("%d", &n);

//   struct Str1 *pst1 = (struct Str1 *)malloc(n * sizeof(struct Str1));
//   struct Str2 *pst2 = (struct Str2 *)malloc(n * sizeof(struct Str2));

//   for (int i = 0; i < n; i++)
//   {
//     pst1[i].x = rand();
//     pst1[i].y = rand();
//   }
//   for (int i = 0; i < n; i++)
//   {
//     pst2[i].z = rand();
//     pst2[i].w = rand();
//   }
//   printf("Вывод первого массива:\n");
//   for (int i = 0; i < n; i++)
//   {
//     printf("%d\n", pst1[i].x);
//     printf("%d\n", pst1[i].y);
//   }
//   printf("\nВывод второго массива через первый:\n");
//   for (int i = 0; i < n; i++)
//   {
//     pst1[i].x = pst2[i].z;
//     printf("%d\n", pst1[i].x);
//     pst1[i].y = pst2[i].w;
//     printf("%d\n", pst1[i].y);
//   }
// }

//Индивидуальные задачи
//Задание 1

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct OperList {
    double message;
    struct OperList* next;
} STR;

STR* create_empty_list(void) {
    return NULL;
}

STR* create_node(double value) {
    STR* node = (STR*)malloc(sizeof(STR));
    if (!node) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        exit(EXIT_FAILURE);
    }
    node->message = value;
    node->next = NULL;
    return node;
}

STR* create_list_from_input(void) {
    int n;
    printf("Введите размер списка: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        while (getchar() != '\n');
        printf("Неверный размер\n");
        return NULL;
    }
    if (n == 0) return NULL;

    STR* head = NULL, * tail = NULL;
    for (int i = 0; i < n; ++i) {
        double val;
        printf("Введите элемент %d: ", i + 1);
        if (scanf("%lf", &val) != 1) {
            while (getchar() != '\n');
            printf("Неверный ввод, прервано\n");
            while (head) {
                STR* t = head;
                head = head->next;
                free(t);
            }
            return NULL;
        }
        STR* node = create_node(val);
        if (!head) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void add_page_of_list(STR** head, double value) {
    STR* node = create_node(value);
    if (*head == NULL) {
        *head = node;
        return;
    }
    STR* cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = node;
}

bool remove_value(STR** head, double value) {
    if (!head || !*head) return false;
    STR* cur = *head;
    STR* prev = NULL;

    int count = 0;
    for (STR* p = *head; p; p = p->next) count++;
    if (count < 3) return false;

    while (cur) {
        if (cur->message == value) {
            if (prev == NULL) {
                return false;
            }
            if (cur->next == NULL) {
                return false;
            }
            prev->next = cur->next;
            free(cur);
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void print_list(STR* head) {
    if (!head) {
        printf("Список пуст.\n");
        return;
    }
    printf("Список: ");
    for (STR* p = head; p; p = p->next) {
        printf("%.2f", p->message);
        if (p->next) printf(" -> ");
    }
    printf("\n");
}

void free_list(STR* head) {
    while (head) {
        STR* t = head;
        head = head->next;
        free(t);
    }
}

int main(void) {
    STR* head = NULL;
    while (1) {
        printf("\nВыберите команду:\n"
            "0 - создать список\n"
            "1 - добавить элемент\n"
            "2 - удалить не первый и не последний элемент\n"
            "3 - вывести список\n"
            "4 - выйти\n"
            "Введите номер команды: ");
        int commandNumber;
        if (scanf("%d", &commandNumber) != 1) {
            while (getchar() != '\n');
            printf("Неверный ввод команды\n");
            continue;
        }

        switch (commandNumber) {
        case 0: {
            free_list(head);
            head = create_list_from_input();
            break;
        }
        case 1: {
            double value;
            printf("Введите значение для добавления: ");
            if (scanf("%lf", &value) != 1) {
                while (getchar() != '\n');
                printf("Неверный ввод\n");
                break;
            }
            add_page_of_list(&head, value);
            break;
        }
        case 2: {
            double value;
            printf("Введите значение для удаления (удаляются только внутренние элементы): ");
            if (scanf("%lf", &value) != 1) {
                while (getchar() != '\n');
                printf("Неверный ввод\n");
                break;
            }
            bool ok = remove_value(&head, value);
            if (ok) printf("Элемент удалён.\n");
            else printf("Удаление невозможно (элемент не найден или это первый/последний элемент или список слишком мал).\n");
            break;
        }
        case 3: {
            print_list(head);
            break;
        }
        case 4: {
            free_list(head);
            printf("Выход.\n");
            return 0;
        }
        default:
            printf("Команда неверна!\n");
            break;
        }
    }
    return 0;
}