/*
 * Name: Yousof Osman
 * Program: Command Line Word Replacement with Pointers
 * Description: Replaces every occurrence of a given word in a sentence
 *              with another word of the same length, using pointer-based
 *              string processing without <string.h>.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

#define MAX_STRING_LEN 50

/* Copies source into destination using pointers only. */
void my_strcpy(char* destination, char* source) {
    char* src = source;
    char* dst = destination;
    size_t count = 0;

    if (destination == NULL || source == NULL) {
        return;
    }

    while (*src != '\0') {
        if (count >= MAX_STRING_LEN) {
            fputs("Unable to find end of string or string too long\n", stdout);
            exit(EXIT_FAILURE);
        }
        *dst = *src;
        dst++;
        src++;
        count++;
    }

    *dst = '\0';
}

/* Returns the length of a string, or 0 if the pointer is NULL. */
size_t my_strlen(const char* s) {
    const char* start = s;
    const char* p = s;

    if (s == NULL) {
        return 0;
    }

    while (*p != '\0') {
        if ((size_t)(p - start) >= MAX_STRING_LEN) {
            fputs("Unable to find end of string or string too long\n", stdout);
            exit(EXIT_FAILURE);
        }
        p++;
    }

    return (size_t)(p - start);
}

/* Returns true if sentence starts with word, false otherwise. */
bool starts_with_word(char* sentence, char* word) {
    char* p_sentence = sentence;
    char* p_word = word;

    if (sentence == NULL || word == NULL) {
        return false;
    }

    if (my_strlen(sentence) < my_strlen(word)) {
        return false;
    }

    while (*p_word != '\0') {
        if (*p_sentence != *p_word) {
            return false;
        }
        p_sentence++;
        p_word++;
    }

    return true;
}

/* Overwrites the string starting at start with replacement. */
bool overwrite_with_word(char* start, char* replacement) {
    char* p_start = start;
    char* p_replace = replacement;

    if (start == NULL || replacement == NULL) {
        return false;
    }

    if (my_strlen(start) < my_strlen(replacement)) {
        return false;
    }

    while (*p_replace != '\0') {
        *p_start = *p_replace;
        p_start++;
        p_replace++;
    }

    return true;
}

/* Replaces all occurrences of word in sentence with replacement. */
void overwrite_all_words(char* sentence, char* word, char* replacement) {
    char* p = sentence;
    size_t len_sentence;
    size_t len_word;
    size_t len_replacement;

    if (sentence == NULL || word == NULL || replacement == NULL) {
        return;
    }

    len_sentence = my_strlen(sentence);
    len_word = my_strlen(word);
    len_replacement = my_strlen(replacement);

    if (len_word != len_replacement) {
        return;
    }

    if (len_word > len_sentence || len_replacement > len_sentence) {
        return;
    }

    while (*p != '\0') {
        bool at_word_start = false;
        char* after_word;

        if (p == sentence || *(p - 1) == ' ') {
            at_word_start = true;
        }

        if (at_word_start && starts_with_word(p, word)) {
            after_word = p + len_word;

            if (*after_word == '\0' || *after_word == ' ') {
                overwrite_with_word(p, replacement);
                p = after_word;
                continue;
            }
        }

        p++;
    }
}

/* This function iterates over a string until it reaches the end
or finds a newline character. If it finds a newline, it replaces
it with a null terminator and return immediately.
*/
void remove_end_newline(char* s){
    char* p = s;
    while (*p != '\0') {
        if (*p == '\n') {
            *p = '\0';
            break;
        }
        ++p;
    }
}

/* This main function provides 2 modes of operation: interactive and command-line.
In interactive mode, the user is prompted to enter a sentence, a word to
replace,
and a replacement word.
In command-line mode, the user provides these three pieces of information as
command-line arguments when running the program. That's the mode required by
the instuctions, but the interactive mode is provided for your convenience
while
testing.
The program then validates the input according to the specifications and
performs
the word replacement in the sentence, finally printing the modified sentence to
standard output.
*/
int main(int argc, char** argv) {
    char sentence[MAX_STRING_LEN * 2 + 1]; // the sentence to be worked on
    char word[MAX_STRING_LEN * 2 + 1]; // the word to be replaced
    char replacement[MAX_STRING_LEN * 2 + 1]; // the replacement word
    bool interactive = false; // whether to run in interactive mode or command-line mode

    if (argc == 1) {
        // if we have no command-line arguments, run in interactive mode
        interactive = true;
    } else if (argc != 4) {
        // if we don't have exactly 3 command-line arguments, print usage
        // message and exit with failure
        fputs("Usage: ./a.out \"<sentence>\" \"<word>\" \"<replacement>\"\n",
              stdout);
        fputs(" or: ./a.out\n", stdout);
        exit(EXIT_FAILURE);
    }

    if(interactive){
        printf("Original sentence (max length %d): ", MAX_STRING_LEN);
        // The fgets function is another way to read an entire line
        fgets(sentence, (int)sizeof(sentence), stdin);
        // fgets reads everything on the line, including the newline
        // character at the end. We don't want that, so we call this
        // helper function to remove it.
        remove_end_newline(sentence);
        fputs("\nWord to replace: ", stdout);
        fgets(word, (int)sizeof(word), stdin);
        remove_end_newline(word);
        fputs("\nReplacement: ", stdout);
        fgets(replacement, (int)sizeof(replacement), stdin);
        remove_end_newline(replacement);
    } else {
        // In non-interactive mode, we use the command line arguments
        my_strcpy(sentence, argv[1]);
        my_strcpy(word, argv[2]);
        my_strcpy(replacement, argv[3]);
    }

    /* Validate according to spec */
    size_t len_sentence = my_strlen(sentence);
    size_t len_word = my_strlen(word);
    size_t len_replacement = my_strlen(replacement);

    if (len_sentence == 0 || len_word == 0 || len_replacement == 0) {
        fputs("Unable to process your input\n", stdout);
        exit(EXIT_FAILURE);
    }
    if (len_word != len_replacement) {
        fputs("Unable to process your input\n", stdout);
        exit(EXIT_FAILURE);
    }
    if (len_sentence < len_word || len_sentence < len_replacement) {
        fputs("Unable to process your input\n", stdout);
        exit(EXIT_FAILURE);
    }

    // we call our primary function:
    overwrite_all_words(sentence, word, replacement);

    // Display a message before the resulting string (only in interactive mode):
    if(interactive) {
        fputs("\nModified string: ", stdout);
    }

    // Displays the modified sentence:
    fputs(sentence, stdout);
    fputc('\n', stdout);

    return EXIT_SUCCESS;
}