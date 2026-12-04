#include <wchar.h>
#include <wctype.h>

#include "../include/functions.h"
#include "../include/info.h"

#define SUM_FOR_DELETE 13

// Удаляет предложение где сумма цифр = SUM_FOR_DELETE
void function_4(Text *text)
{
    size_t count_null = 0;

    for (size_t line_num = 0; line_num < text->real_count; line_num++) {
        size_t sum = 0;

        for (size_t index = 0; index < text->sentences[line_num].real_len; index++)
            if (iswdigit(text->sentences[line_num].chars[index]))
                sum += (text->sentences[line_num].chars[index] - L'0');

        if (sum == SUM_FOR_DELETE) {
            free(text->sentences[line_num].chars);
            text->sentences[line_num] = (Sentence){0};
            count_null++;
        }
    }

    if (count_null > 0) {
        size_t new_line_num = 0;

        for (size_t line_num = 0; line_num < text->real_count; line_num++)
            if (text->sentences[line_num].chars != NULL)
                text->sentences[new_line_num++] = text->sentences[line_num];

        text->real_count = text->real_count - count_null;
    }
}