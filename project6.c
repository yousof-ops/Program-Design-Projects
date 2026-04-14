/*
 * Name: Yousof Osman
 * Program: Command Line Text File Splitter
 * Description: Reads a text file and splits it into multiple fragment files
 *              named 1.chunk.txt, 2.chunk.txt, and so on. Each fragment file
 *              contains the number of lines specified by the user, except
 *              possibly the last one.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE_FILENAME 64
#define READ_CHUNK_SIZE 30

/*
 * Returns 1 if the string represents a positive integer, 0 otherwise.
 */
int is_positive_integer(const char *text)
{
    char *end_ptr;
    long value;

    if (text == NULL || *text == '\0') {
        return 0;
    }

    value = strtol(text, &end_ptr, 10);

    if (*end_ptr != '\0' || value <= 0) {
        return 0;
    }

    return 1;
}

/*
 * Returns 1 if the buffer chunk ends with a newline character, 0 otherwise.
 */
int ends_with_newline(const char *buffer)
{
    size_t len = strlen(buffer);

    if (len == 0) {
        return 0;
    }

    return buffer[len - 1] == '\n';
}

int main(int argc, char *argv[])
{
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    char buffer[READ_CHUNK_SIZE + 1];
    char output_name[MAX_SIZE_FILENAME];
    int lines_per_file;
    int current_lines = 0;
    int chunk_number = 1;
    int eof_value;

    /* Error #1: wrong number of arguments */
    if (argc != 3) {
        printf("Usage: ./a.out <input filename> <output file size>\n");
        return 1;
    }

    /* Error #2: second argument is not a positive integer */
    if (!is_positive_integer(argv[2])) {
        printf("Error: 2nd argument must be a positive integer.\n");
        return 2;
    }

    lines_per_file = atoi(argv[2]);

    /* Error #3: unable to open input file */
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file '%s'\n", argv[1]);
        return 3;
    }

    while (fgets(buffer, READ_CHUNK_SIZE + 1, input_file) != NULL) {
        /* Open a new chunk file when needed */
        if (output_file == NULL) {
            sprintf(output_name, "%d.chunk.txt", chunk_number);
            output_file = fopen(output_name, "w");

            /* Error #4: unable to create output file */
            if (output_file == NULL) {
                fclose(input_file);
                printf("Error creating output file: %s\n", output_name);
                return 4;
            }

            current_lines = 0;
        }

        fputs(buffer, output_file);

        /*
         * Count a line only when we reached the newline that ends it,
         * or when EOF is reached after a chunk that did not end with '\n'.
         */
        if (ends_with_newline(buffer)) {
            current_lines++;
        } else {
            eof_value = fgetc(input_file);
            if (eof_value == EOF) {
                current_lines++;
            } else {
                ungetc(eof_value, input_file);
            }
        }

        /*
         * Once the current chunk has reached the required number of lines,
         * close it so the next content goes to the next chunk file.
         */
        if (current_lines == lines_per_file) {
            fclose(output_file);
            output_file = NULL;
            chunk_number++;
        }
    }

    if (output_file != NULL) {
        fclose(output_file);
    }

    fclose(input_file);

    return 0;
}