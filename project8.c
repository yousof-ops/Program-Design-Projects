/*
 * project8.c
 * Author: Yousof
 * Description: A Command Line Interface RPN (Reverse Polish Notation)
 *              calculator that evaluates arithmetic expressions using
 *              a singly linked list to store operands.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* -------------------------------------------------
 * Defining the Linked List Structure and data type:
 * ------------------------------------------------- */
typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* ---------------------------------------------
 * The following functions are for you to write:
 * --------------------------------------------- */

/* Appends a new node with the given value at the end of the list.
 * Returns the (possibly unchanged) head. Exits on allocation failure. */
Node *add_end(Node *head, int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        exit(EXIT_FAILURE);
    }
    new_node->value = value;
    new_node->next  = NULL;

    /* If the list is empty, the new node becomes the head */
    if (head == NULL) {
        return new_node;
    }

    /* Otherwise, walk to the last node and link the new one */
    Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    return head;
}

/* Removes the last node, stores its value in *out, and returns the new head.
 * If the list is empty, *out is unchanged and the (NULL) head is returned.
 * Exits with an error message if out is NULL. */
Node *remove_last(Node *head, int *out) {
    if (out == NULL) {
        printf("Function remove_last called without proper arguments\n");
        exit(EXIT_FAILURE);
    }

    /* Empty list: nothing to remove */
    if (head == NULL) {
        return NULL;
    }

    /* Single-node list: remove it and return NULL */
    if (head->next == NULL) {
        *out = head->value;
        free(head);
        return NULL;
    }

    /* Walk to the second-to-last node */
    Node *current = head;
    while (current->next->next != NULL) {
        current = current->next;
    }

    *out = current->next->value;
    free(current->next);
    current->next = NULL;
    return head;
}

/* Prints the list in the format "The linked list contains:[a][b][c]"
 * followed by a newline. Prints only the prefix for an empty list. */
void print_list(Node *head) {
    printf("The linked list contains:");
    Node *current = head;
    while (current != NULL) {
        printf("[%d]", current->value);
        current = current->next;
    }
    printf("\n");
}

/* Frees every node in the list and sets *head to NULL. */
void clear_list(Node **head) {
    if (head == NULL) return;
    Node *current = *head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

/* ----------------------------------------------------
 * The following functions are already provided to you:
 * ---------------------------------------------------- */

/* Returns 1 if s is a valid integer (no extra characters), puts value in *out */
int parse_int_strict(const char *s, int *out) {
    char *endptr = NULL;
    long val = strtol(s, &endptr, 10);
    if (s[0] == '\0' || *endptr != '\0') return 0;
    *out = (int)val;
    return 1;
}

/* Returns 1 if s is exactly one of + - * / */
int is_operator(const char *s) {
    return (strlen(s) == 1 && (s[0] == '+' || s[0] == '-' || s[0] == '*' || s[0] == '/'));
}

/* -------------------------------------
 * Main function (also provided to you):
 * ------------------------------------- */
int main(void) {
    Node *list = NULL;
    char token[128];

    printf("Welcome to our RPN calculator!\n");

    for (;;) {
        printf("\nEnter an operand or operator: ");

        /* Read a single word (no spaces) */
        if (scanf("%127s", token) != 1) break;

        /* Empty the rest of the line as required */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { /* discard */ }

        /* Exit command */
        if (strcmp(token, "exit") == 0) {
            printf("\nThank you for using the RPN calculator!\n");
            break;
        }

        /* If token is an integer, append and print list */
        int value;
        if (parse_int_strict(token, &value)) {
            list = add_end(list, value);
            print_list(list);
            continue;
        }

        /* If token is an operator, attempt to apply to last two values */
        if (is_operator(token)) {
            if (list == NULL) {
                printf("--> ERROR: Not Enough Operands entered so far\n");
                continue;
            } else if (list->next == NULL) {
                printf("--> ERROR: Not Enough Operands entered so far\n");
                continue;
            }

            /* We know there are at least two operands, so we can safely remove them */
            int b, a;
            list = remove_last(list, &b);
            list = remove_last(list, &a);

            int result = 0;
            switch (token[0]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0) {
                        printf("--> ERROR: Invalid Input: \"%s\"\n", token);
                        list = add_end(list, a);
                        list = add_end(list, b);
                        continue;
                    }
                    result = a / b;
                    break;
            }

            /* Print operation in the order shown (last, then second-last) */
            printf("Applying operator %c to operands %d and %d for a result of %d\n",
                   token[0], b, a, result);
            list = add_end(list, result);
            print_list(list);
            continue;
        }

        /* Otherwise: invalid input */
        printf("--> ERROR: Invalid Input: \"%s\"\n", token);
    }

    clear_list(&list);
    return EXIT_SUCCESS;
}
