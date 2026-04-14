/*
 * Name: Yousof Osman
 * Program: ASCII Stream Analyzer
 * Description: Reads characters one-by-one using getchar() until '#' is entered.
 *              Ignores newline characters, prints each character with its ASCII code,
 *              classifies it by ASCII range, and converts letter case when applicable.
 */

#include <stdio.h>

/* Prints the required prompt exactly in the specified format. */
void print_prompt(void)
{
    printf("Enter 1 or more characters then ENTER:\n");
    printf("(NOTE: a character # will exit the program):\n");
}

/* Prints the classification label for a character based on its ASCII value. */
void print_class(int ascii_code)
{
    if (ascii_code >= 65 && ascii_code <= 90) {
        printf("Class: Uppercase Letter\n");
    } else if (ascii_code >= 97 && ascii_code <= 122) {
        printf("Class: Lowercase Letter\n");
    } else if (ascii_code >= 48 && ascii_code <= 57) {
        printf("Class: Digit\n");
    } else if (ascii_code >= 32 && ascii_code <= 126) {
        printf("Class: Printable Symbol\n");
    } else {
        printf("Class: Non-printable or extended ASCII\n");
    }
}

/* Returns 1 if the character is a letter, otherwise 0. */
int is_letter(int ascii_code)
{
    if ((ascii_code >= 65 && ascii_code <= 90) || (ascii_code >= 97 && ascii_code <= 122)) {
        return 1;
    }
    return 0;
}

/* Converts letter case if the character is a letter; otherwise returns it unchanged. */
int convert_case(int ch)
{
    int ascii_code = ch;

    if (ascii_code >= 65 && ascii_code <= 90) {
        return ascii_code + 32;   /* Uppercase -> Lowercase */
    }
    if (ascii_code >= 97 && ascii_code <= 122) {
        return ascii_code - 32;   /* Lowercase -> Uppercase */
    }

    return ascii_code;            /* Not a letter */
}

int main(void)
{
    int ch = 0;
    int done = 0;

    do {
        int processed_any = 0;

        print_prompt();

        ch = getchar();

        while (ch != '\n' && ch != '#') {
            int ascii_code = ch;
            int converted = 0;

            processed_any = 1;

            printf("\nYou typed: '%c' (ASCII %d)\n", ch, ascii_code);
            print_class(ascii_code);

            if (is_letter(ascii_code)) {
                converted = convert_case(ch);
                printf("Converted to: '%c'\n", converted);
            } else {
                printf("No conversion done\n");
            }

            ch = getchar();
        }

        if (ch == '#') {
            done = 1;
        } else {
            /* ch is '\n': print a blank line before showing the prompt again (matches examples). */
            if (processed_any) {
                printf("\n");
            }
        }

    } while (!done);

    return 0;
}
