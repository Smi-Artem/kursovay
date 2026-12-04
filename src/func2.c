#include <ctype.h>
#include <wchar.h>
#include <wctype.h>

#include "../include/functions.h"
#include "../include/info.h"

#define IN_WORD 1
#define OUT_WORD 0

// Проверка явл-ся ли символ разделителем слов
// Возвращет 1 или 0 в зависимости от истиности условия
int is_word_delimiter(wchar_t ch)
{
    wchar_t list_ch[] = {L'@', L'$', L'#', L'%', L'^', L'*', L'_', L'№'};

    // Проверка для 4
    if (iswalnum((wint_t)ch) || ch == L'-')
        return FALSE;

    // доп проверка для 5
    for (size_t index = 0; index < (sizeof(list_ch) / sizeof(wchar_t)); index++)
        if (ch == list_ch[index])
            return FALSE;

    return TRUE;
}

// Удаляет предложения с длиной <= 3
void function_2(Text *text)
{
    size_t count_null = 0;

    for (size_t line_num = 0; line_num < text->real_count; line_num++) {
        int status = OUT_WORD;
        size_t count_word = 0;
        size_t count_small_word = 0;
        size_t count_alf = 0;

        for (size_t index = 0; index < text->sentences[line_num].real_len; index++) {
            if (status == OUT_WORD) {
                if (is_word_delimiter(text->sentences[line_num].chars[index]) == FALSE) {
                    status = IN_WORD;
                    count_alf++;
                }

            } else if (status == IN_WORD) {
                if (is_word_delimiter(text->sentences[line_num].chars[index]) == TRUE) {
                    if (count_alf <= 3)
                        count_small_word++;

                    count_word++;
                    count_alf = 0;
                    status = OUT_WORD;
                    continue;
                }
                count_alf++;
            }
        }

        if (status == IN_WORD) {
            if (count_alf <= 3)
                count_small_word++;

            count_word++;
            count_alf = 0;
            status = OUT_WORD;
        }

        if ((count_word == count_small_word) && count_word != 0) {
            free(text->sentences[line_num].chars);
            text->sentences[line_num] = (Sentence){0};
            count_null++;
        }
    }


    if (count_null > 0) {
        size_t new_line_num = 0;

        for (size_t line_num = 0; line_num < text->real_count; line_num++) {
            if (text->sentences[line_num].chars != NULL) {
                text->sentences[new_line_num++] = text->sentences[line_num];
            }
        }

        text->real_count = text->real_count - count_null;
    }
}
