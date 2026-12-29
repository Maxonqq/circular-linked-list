#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *addNode(struct Node *head, int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = value;
    if (head == NULL) {
        newNode->next = newNode;
        return newNode;
    }
    struct Node *curr = head;
    while (curr->next != head) {
        curr = curr->next;
    }
    newNode->next = head;
    curr->next = newNode;

    return head;
}

struct Node *deleteNode(struct Node *head, int value) {
    if (head == NULL) return NULL;

    struct Node *curr = head;
    struct Node *prev = head;

    while (curr->data != value && curr->next != head) {
        prev = curr;
        curr = curr->next;
    }

    if (curr->data != value) return head;
    if (curr == prev) {
        if (curr->next == head) {
            free(head);
            return NULL;
        }
        while (prev->next != head) {
            prev = prev->next;
        }
        head = head->next;
        free(curr);
        prev->next = head;
        return head;
    }
    prev->next = curr->next;
    free(curr);
    return head;
}

struct Node *searchNode(struct Node *head, int value) {
    if (head == NULL) return NULL;
    struct Node *curr = head;

    while (curr->data != value && curr->next != head) {
        curr = curr->next;
    }
    if (curr->data == value) return curr;
    return NULL;
}

void printList(struct Node *head) {
    if (head != NULL) {
        struct Node *curr = head;

        do {
            printf("%d ", curr->data);
            curr = curr->next;
        } while (curr != head);
    } else {
        printf("Список пуст.");
    }
}

int countNodes(struct Node *head) {
    if (head == NULL) return 0;

    int res = 0;
    struct Node *curr = head;

    do {
        res++;
        curr = curr->next;
    } while (curr != head);

    return res;
}

void freeList(struct Node *head) {
    if (head == NULL) return;

    struct Node *curr = head;
    struct Node *temp;

    while (curr->next != head) {
        temp = curr->next;
        free(curr);
        curr = temp;
    }

    free(curr);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    struct Node *head = NULL;

    const char *menu[] = {
        "Добавить элемент",
        "Удалить элемент",
        "Найти элемент",
        "Вывести список",
        "Количество элементов",
        "Выход"
    };

    int menuSize = 6;
    int selected = 0;
    int value;

    while (1) {
        system("cls");

        printf("=== ЦИКЛИЧЕСКИЙ ОДНОСВЯЗНЫЙ СПИСОК ===\n");
        printf("(Стрелки Вверх/Вниз, Enter - выбор)\n\n");

        for (int i = 0; i < menuSize; i++) {
            if (i == selected)
                printf(" -> %s\n", menu[i]);
            else
                printf("    %s\n", menu[i]);
        }

        int key = _getch();

        if (key == 224 || key == 0) {
            key = _getch();

            if (key == 72) {
                selected--;
                if (selected < 0) selected = menuSize - 1;
            } else if (key == 80) {
                selected++;
                if (selected >= menuSize) selected = 0;
            }
        }
        else if (key == 13) {
            system("cls");

            switch (selected) {
                case 0:
                    printf("Введите значение: ");

                    if (scanf("%d", &value) == 1) {
                        while (getchar() != '\n');
                        head = addNode(head, value);
                        printf("\nЭлемент добавлен.\n");
                    } else {
                        printf("\nОшибка: нужно ввести целое число!\n");
                        while (getchar() != '\n');
                    }
                    break;

                case 1:
                    printf("Введите значение для удаления: ");

                    if (scanf("%d", &value) == 1) {
                        while (getchar() != '\n');

                        if (searchNode(head, value) != NULL) {
                            head = deleteNode(head, value);
                            printf("\nЭлемент удален.\n");
                        } else {
                            printf("\nТакого элемента нет.\n");
                        }
                    } else {
                        printf("\nОшибка: нужно ввести целое число!\n");
                        while (getchar() != '\n');
                    }
                    break;

                case 2:
                    printf("Введите значение для поиска: ");

                    if (scanf("%d", &value) == 1) {
                        while (getchar() != '\n');

                        if (searchNode(head, value) != NULL)
                            printf("\nЭлемент найден.\n");
                        else
                            printf("\nЭлемент не найден.\n");
                    } else {
                        printf("\nОшибка: нужно ввести целое число!\n");
                        while (getchar() != '\n');
                    }
                    break;

                case 3:
                    printf("Список: ");
                    printList(head);
                    printf("\n");
                    break;

                case 4:
                    printf("Количество элементов: %d\n", countNodes(head));
                    break;

                case 5:
                    freeList(head);
                    printf("Память освобождена. Выход...\n");
                    return 0;
            }

            printf("\nНажмите любую клавишу для возврата в меню...");
            _getch();
        }
    }

    return 0;
}
