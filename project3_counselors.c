/*
 * Name: Yousof Osman
 * Program: Counselor Assignment Checker (Project 3 - Task #2)
 * Description: Reads the total number of counselors and the list of counselors
 *              already assigned, then prints the counselor number that has not
 *              been assigned. Uses the required search function.
 */

#include <stdio.h>

/*
 * Searches the array of assigned counselors and returns
 * the counselor number that has not been assigned.
 * n is the total number of counselors.
 */
int search(int counselors[], int n)
{
    int i, j;
    int found;

    for (i = 1; i <= n; i++) {
        found = 0;

        for (j = 0; j < n - 1; j++) {
            if (counselors[j] == i) {
                found = 1;
                break;
            }
        }

        if (!found) {
            return i;
        }
    }

    return -1; /* Should not happen if input is valid */
}

int main(void)
{
    int n;
    int i;
    int missing;

    /* Assumes n will be reasonable; allocate based on n using VLA (no extra libraries). */
    printf("Enter number of counselors: ");
    scanf("%d", &n);

    {
        int counselors[n - 1];

        printf("Enter counselors assigned: ");
        for (i = 0; i < n - 1; i++) {
            scanf("%d", &counselors[i]);
        }

        missing = search(counselors, n);
    }

    printf("Counselor has not been assigned: %d\n", missing);

    return 0;
}

