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

#endif