#ifndef INFO
#define INFO
#include <stdlib.h>
#include <wchar.h>

#define GRADE 5 // оценка курсовой (для вывода)
#define MIN_COMMAND 0
#define MAX_COMMAND 6

#define TRUE 1
#define FALSE 0

typedef struct {
    wchar_t *chars;
    size_t real_len;
    size_t max_len;
} Sentence;

typedef struct {
    Sentence *sentences;
    size_t real_count;
    size_t max_count;
} Text;

typedef struct {
    wchar_t *first_word;
    wchar_t *second_word;
    size_t max_len1;
    size_t max_len2;
    size_t len1;
    size_t len2;
    size_t count;
} WordPair;

typedef struct {
    WordPair *pair;
    size_t pair_count;
    size_t max_count;
} Pair_list;

#endif