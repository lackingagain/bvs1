#include "words.h"

int split_words(char *line, char *words[], int max)
{
    int n = 0;
    char *p = line;

    while (*p != '\0' && n < max) {
        while (*p == ' ' || *p == '\t') {
            *p++ = '\0';
        }
        if (*p == '\0') {
            break;
        }

        words[n++] = p;
        while (*p != '\0' && *p != ' ' && *p != '\t') {
            ++p;
        }
    }

    *p = '\0';             /* end the last word, also when n reached max */
    return n;
}
