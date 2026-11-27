#ifndef INFO
#define INFO
#include <stdlib.h>


typedef struct {
    char* chars;
    size_t real_len;
    size_t max_len;
} Sentence;

typedef struct {

    Sentence* sentences;
    size_t real_count;
    size_t max_count;

} Text;
#endif