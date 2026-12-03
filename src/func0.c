#include <wchar.h>
#include <wctype.h>

#include "../include/info.h"
#include "../include/input.h"
#include "../include/output.h"

#define SENTENCE_START 1
#define SENTENCE_NOT_START 0

// Сравнивает две строки без учета регистра
// Возвращает 1 или 0 в зависимости от истиности условия
int lower_str_cmp(const wchar_t *str1, const wchar_t *str2)
{
    size_t len1 = wcslen(str1);
    size_t len2 = wcslen(str2);
    size_t index;

    if (len1 != len2)
        return FALSE;

    for (index = 0; index < len1; index++) {
        if (towlower(str1[index]) != towlower(str2[index]))
            return FALSE;
    }

    return TRUE;
}

// Удаляет равные строки
void delete_ravm_str(Text *text)
{
    size_t line_num1 = 0;
    size_t line_num2;
    while (line_num1 < text->real_count) {
        long long int index_doubl = -1;

        for (line_num2 = line_num1 + 1; line_num2 < text->real_count; line_num2++) {
            if (lower_str_cmp(text->sentences[line_num1].chars, text->sentences[line_num2].chars) == TRUE) {
                free(text->sentences[line_num2].chars);
                text->sentences[line_num2] = (Sentence){0};
                if (index_doubl == -1) {
                    index_doubl = line_num2;
                }
            }
        }

        if (index_doubl != -1) {
            size_t count_null = 1;
            for (size_t index = index_doubl + 1; index < text->real_count; index++) {
                if (text->sentences[index].chars != NULL) {
                    text->sentences[index_doubl++] = text->sentences[index];
                } else
                    count_null++;
            }
            text->real_count = text->real_count - count_null;
        }

        line_num1++;
    }
}

// Предварительная обработка текста
void preprocessing_text(Text *text)
{
    size_t line_num;
    size_t new_line_num = 0;
    size_t max_line_num = text->real_count - 1;


    for (line_num = 0; line_num < max_line_num + 1; line_num++) {
        int status = SENTENCE_NOT_START;
        size_t index_ch;
        size_t new_index_ch = 0;

        for (index_ch = 0; text->sentences[line_num].chars[index_ch] != '\0'; index_ch++) {
            if (status == SENTENCE_NOT_START) {
                if (iswspace(text->sentences[line_num].chars[index_ch])) {
                    if (text->sentences[line_num].real_len == 1) {
                        free(text->sentences[line_num].chars);
                        text->sentences[line_num].chars = NULL;
                        break;
                    }

                    text->sentences[line_num].real_len--;
                    continue;
                } else
                    status = SENTENCE_START;
            }

            if (is_end_sentence(text->sentences[line_num].chars[index_ch])) {
                if (new_index_ch == 0) {
                    free(text->sentences[line_num].chars);
                    text->sentences[line_num].chars = NULL;
                    break;
                }

                text->sentences[line_num].chars[new_index_ch++] = text->sentences[line_num].chars[index_ch];
                break;
            }

            if (text->sentences[line_num].chars[index_ch] == L'\n') {
                text->sentences[line_num].chars[new_index_ch++] = L' ';
                continue;
            }

            text->sentences[line_num].chars[new_index_ch++] = text->sentences[line_num].chars[index_ch];
        }

        if (text->sentences[line_num].chars == NULL) {
            text->real_count--;
            continue;
        }

        text->sentences[line_num].real_len = new_index_ch;

        append_char(&text->sentences[line_num], L'\n');
        append_char(&text->sentences[line_num], L'\0');

        if (new_line_num != line_num) {
            text->sentences[new_line_num] = text->sentences[line_num];
            text->sentences[line_num] = (Sentence){0};
        }

        new_line_num++;
    }
    delete_ravm_str(text);
}

// Вывод предварительно обработанного текста
void function_0(Text *text)
{
    preprocessing_text(text);
    print_text(text);
}
