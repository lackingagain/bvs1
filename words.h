#ifndef BVS1_WORDS_H
#define BVS1_WORDS_H

/*
 * Provided scaffold (CP3): split a line into words.
 *
 * split_words() works in place: it replaces the spaces between words by
 * '\0' and stores a pointer to the start of each word in words[]. It
 * returns the number of words, at most max; further words are ignored.
 */

int split_words(char *line, char *words[], int max);

#endif
