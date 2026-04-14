/*
 * Name: Yousof Osman
 * Program: Mirror Sum Array (Project 4 - Task #2)
 * Description: Reads an integer array and creates an output array
 *              where each element is the sum of the first and last,
 *              second and second-to-last, and so on. If the input
 *              array length is odd, the middle element is copied unchanged.
 */

#include <stdio.h>

/*
 * Computes the mirrored sum array.
 * Uses pointer arithmetic only.
 */
void compute(int *a1, int n1, int *a2, int n2)
{
    int *front = a1;
    int *back = a1 + n1 - 1;
    int *out = a2;

    while (front < back) {
        *out = *front + *back;
        front++;
        back--;
        out++;
    }

    /* If odd length, copy the middle element */
    if (front == back) {
        *out = *front;
    }
}

int main(void)
{
    int n1;
    int i;

    printf("Enter the length of the array: ");
    scanf("%d", &n1);

    int a1[n1];

    printf("Enter the elements of the array: ");
    for (i = 0; i < n1; i++) {
        scanf("%d", &a1[i]);
    }

    /* Calculate output length */
    int n2 = (n1 % 2 == 0) ? (n1 / 2) : (n1 / 2 + 1);

    int a2[n2];

    compute(a1, n1, a2, n2);

    printf("Output: ");
    for (i = 0; i < n2; i++) {
        printf("%d ", a2[i]);
    }
    printf("\n");

    return 0;
}