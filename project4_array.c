/*
 * Name: Yousof Osman
 * Program: Union of Two Arrays (Project 4 - Task #1)
 * Description: Reads two integer arrays and prints all distinct elements
 *              from both arrays (union). The find_elements function uses
 *              pointer arithmetic only.
 */

#include <stdio.h>

/*
 * Returns the number of distinct elements stored in c.
 * Pointer arithmetic only (no [] and no index variables) in this function.
 */
int find_elements(int *a, int n1, int *b, int n2, int *c)
{
    int count = 0;
    int *pa = a;
    int *pb = b;
    int *pc;
    int found;

    /* Copy all elements of a into c */
    while (pa < a + n1) {
        *(c + count) = *pa;
        count++;
        pa++;
    }

    /* Add elements of b if not already in c */
    while (pb < b + n2) {
        found = 0;
        pc = c;

        while (pc < c + count) {
            if (*pc == *pb) {
                found = 1;
                break;
            }
            pc++;
        }

        if (!found) {
            *(c + count) = *pb;
            count++;
        }

        pb++;
    }

    return count;
}

int main(void)
{
    int n1, n2;
    int i;
    int total;

    printf("Enter the length of the first array: ");
    scanf("%d", &n1);

    int a[n1];

    printf("Enter elements in the first array: ");
    for (i = 0; i < n1; i++) {
        scanf("%d", &a[i]);
    }

    printf("Enter the length of the second array: ");
    scanf("%d", &n2);

    int b[n2];

    printf("Enter elements in the second array: ");
    for (i = 0; i < n2; i++) {
        scanf("%d", &b[i]);
    }

    int c[n1 + n2];

    total = find_elements(a, n1, b, n2, c);

    printf("Output: ");
    for (i = 0; i < total; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", c[i]);
    }
    printf("\n");

    return 0;
}