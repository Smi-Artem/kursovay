#include <string.h>
#include <ctype.h>

#include "../include/info.h"
#include "../include/input.h"

#define SENTENCE_START 1
#define SENTENCE_NOT_START 0

int preprocessing_text(Text *text) {

    size_t line_num;
    size_t new_line_num = 0;
    size_t max_line_num = text->real_count - 1;


    for (line_num = 0; line_num < max_line_num + 1; line_num++) {

        int status = SENTENCE_NOT_START; //rename
        size_t index_ch;
        size_t new_index_ch = 0;

        for (index_ch = 0; text->sentences[line_num].chars[index_ch] != '\0'; index_ch++) {

            if (status == SENTENCE_NOT_START) {
                if (isspace(text->sentences[line_num].chars[index_ch])) 
                    continue;
                else
                    status = SENTENCE_START;
            }

            if (is_end_sentence(text->sentences[line_num].chars[index_ch])) {

                if (new_index_ch == 0) {
                    free(text->sentences[line_num].chars);
                    text->sentences[line_num].chars = NULL;
                    break;
                }
                text->sentences[line_num].chars[new_index_ch++] = '\n';
                text->sentences[line_num].chars[new_index_ch] = '\0';
                break;
            }

            text->sentences[line_num].chars[new_index_ch++] = text->sentences[line_num].chars[index_ch];
        }

        if ( text->sentences[line_num].chars == NULL) {
            text->real_count--;
            continue;
        }

        text->sentences[new_line_num++] = text->sentences[line_num]; 


    }

    return 0; 
    // 1234567\n\0
    // 1234567
    // 1234567
    // null
    // null
    // null

    // 3
}