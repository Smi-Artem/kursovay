#ifndef INFO
#define INFO
#include <stdlib.h>

#define DEFAULT_COUNT_TEXT 4
#define DEFAULT_LEN_SENTENCE 16

typedef struct {
    char* ch;
    size_t real_len;
    size_t max_len;
} Sentence;

typedef struct {

    Sentence* sentences;
    size_t real_count;
    size_t max_count;

} Text;
#endif