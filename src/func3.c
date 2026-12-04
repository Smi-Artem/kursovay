#include <stdlib.h>

#include "../include/functions.h"
#include "../include/info.h"

#define IN_WORD 1
#define OUT_WORD 0

// Находит сумму двух крайних слов предложения
// (при 1 слове оно учитывается 1 раз)
size_t sum_len_fl_words(const Sentence *line)
{
    int status = OUT_WORD;
    size_t sum = 0;
    size_t end_word_index = 0;

    for (size_t index_ch = 0; index_ch < line->real_len; index_ch++) {
        if (status == OUT_WORD) {
            if (is_word_delimiter(line->chars[index_ch]) == FALSE) {
                status = IN_WORD;
                sum++;
            }

        } else if (status == IN_WORD) {
            if (is_word_delimiter(line->chars[index_ch]) == TRUE) {
                end_word_index = index_ch - 1;
                break;

            } else if (is_word_delimiter(line->chars[index_ch]) == FALSE) {
                sum++;
            }
        }
    }

    status = OUT_WORD;

    for (size_t index_ch = line->real_len - 1; end_word_index < index_ch; index_ch--) {
        if (status == OUT_WORD) {
            if (is_word_delimiter(line->chars[index_ch]) == FALSE) {
                status = IN_WORD;
                sum++;
            }

        } else if (status == IN_WORD) {
            if (is_word_delimiter(line->chars[index_ch]) == TRUE)
                break;

            else if (is_word_delimiter(line->chars[index_ch]) == FALSE)
                sum++;
        }
    }

    return sum;
}

// Компаратор для сортировки двух структур предложений
// по длинам крайних слов
int compare(const void *ptr1, const void *ptr2)
{
    const Sentence *line_1 = (const Sentence *)ptr1;
    const Sentence *line_2 = (const Sentence *)ptr2;

    size_t sum1 = sum_len_fl_words(line_1);
    size_t sum2 = sum_len_fl_words(line_2);

    if (sum1 > sum2)
        return -1;
    if (sum1 == sum2)
        return 0;

    return 1;
}

// сортрует предложения по длинам крайних слов
void function_3(Text *text)
{
    qsort(text->sentences, text->real_count, sizeof(Sentence), compare);
}
