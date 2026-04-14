#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 1000
#define MAX_STR 101

struct customer {
    char email[MAX_STR];
    int purchases;
    char name[MAX_STR];
};

int search(struct customer list[], int n, int num, struct customer result[]);

int main() {

    FILE *inputFile;
    FILE *outputFile;

    struct customer customers[MAX_CUSTOMERS];
    struct customer result[MAX_CUSTOMERS];

    int count = 0;
    int threshold;
    int matches;

    inputFile = fopen("customers.csv", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    /* Read customers from file */
    while (fscanf(inputFile, "%[^,],%d,%[^\n]\n",
                  customers[count].email,
                  &customers[count].purchases,
                  customers[count].name) == 3) {

        count++;

        if (count >= MAX_CUSTOMERS)
            break;
    }

    fclose(inputFile);

    printf("Enter number of purchases: ");
    scanf("%d", &threshold);

    matches = search(customers, count, threshold, result);

    outputFile = fopen("result.csv", "w");

    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }

    for (int i = 0; i < matches; i++) {
        fprintf(outputFile, "%s, %d, %s\n",
                result[i].email,
                result[i].purchases,
                result[i].name);
    }

    fclose(outputFile);

    printf("Output file name: result.csv\n");

    return 0;
}

int search(struct customer list[], int n, int num, struct customer result[]) {

    int count = 0;

    for (int i = 0; i < n; i++) {

        if (list[i].purchases > num) {

            result[count] = list[i];
            count++;
        }
    }

    return count;
}