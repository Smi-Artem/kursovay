#include <wchar.h>
#include <wctype.h>

#include "../include/functions.h"
#include "../include/info.h"

// Удаление предложений без строчных букв
void function_1(Text *text)
{
    for (size_t num_line = 0; num_line < text->real_count; num_line++) {
        int status_lower_in_line = FALSE;

        for (size_t index_ch = 0; index_ch < text->sentences[num_line].real_len; index_ch++) {
            if (iswlower((wint_t)text->sentences[num_line].chars[index_ch]) != FALSE) {
                status_lower_in_line = TRUE;
                break;
            }
        }

        if (status_lower_in_line == FALSE) {
            free(text->sentences[num_line].chars);
            text->sentences[num_line] = (Sentence){0};
        }
    }

    size_t old_index;
    size_t new_index = 0;
    size_t count_deleted_lines = 0;

    for (old_index = 0; old_index < text->real_count; old_index++) {
        if (text->sentences[old_index].chars != NULL) {
            text->sentences[new_index++] = text->sentences[old_index];

        } else if (text->sentences[old_index].chars == NULL) {
            count_deleted_lines++;
            continue;
        }
    }

    text->real_count = text->real_count - count_deleted_lines;
}