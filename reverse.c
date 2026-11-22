#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

struct Line {
    char *text;
    struct Line *next;
};

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    FILE *output = stdout;

    // Tarkistetaan komentoriviparametrien lukumäärä
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        return 1;
    }

    // Tarkistus että syöte- ja tulostustiedosto ei ole sama tiedosto
    if (argc == 3) {
        struct stat a, b;

        if (strcmp(argv[1], argv[2]) == 0 ||
            (stat(argv[1], &a) == 0 &&
             stat(argv[2], &b) == 0 &&
             a.st_dev == b.st_dev &&
             a.st_ino == b.st_ino)) {
            fprintf(stderr, "Input and output file must differ\n");
            return 1;
        }
    }

    // Syötetiedoston luku (sekä tarkitus onko sellainen annettu)
    if (argc >= 2) {
        input = fopen(argv[1], "r");

        if (input == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            return 1;
        }
    }

    // Tulostetiedoston avaaminen kirjoitusta varten (jos sellainen olemassa)
    if (argc == 3) {
        output = fopen(argv[2], "w");

        if (output == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(input);
            return 1;
        }
    }

    struct Line *head = NULL;
    char *line = NULL;
    size_t capacity = 0;

    // Rivien luku ja lisäys listaan
    while (getline(&line, &capacity, input) != -1) {
        struct Line *node = malloc(sizeof(struct Line));

        if (node == NULL) {
            fprintf(stderr, "malloc failed\n");
            free(line);
            return 1;
        }

        node->text = line;
        node->next = head;
        head = node;

        line = NULL;
        capacity = 0;
    }

    free(line);

    // Käänteisten rivien tulostus + muistinvapautus
    while (head != NULL) {
        struct Line *next = head->next;

        fputs(head->text, output);
        free(head->text);
        free(head);

        head = next;
    }

    //  Tiedostojen sulku
    if (input != stdin) {
        fclose(input);
    }

    if (output != stdout) {
        fclose(output);
    }

    return 0;
}

