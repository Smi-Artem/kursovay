

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/info.h"
#include "../include/input.h"

#define TRUE 1
#define FALSE 0

int is_end_sentence(char ch)
{
    if (ch == '.')
        return TRUE;

    if (ch == '!')
        return TRUE;

    if (ch == '?')
        return TRUE;

    return FALSE;
}

int append_char(Sentence *line, char ch)
{
    if (line->real_len == line->max_len) {
        if (line->max_len > SIZE_MAX / 2) {
            printf("Error: Достигнут лимит значения переменной <max_len> в <append_char()> типа size_t.");
            return EXIT_FAILURE;
        }

        if (line->max_len > SIZE_MAX / (2 * sizeof(char))) {
            printf("Error: Достигнут лимит значения переменной <max_len> в <append_char()> типа size_t.");
            return EXIT_FAILURE;
        }

        size_t max_len = (line->real_len == 0 ? 16 : line->real_len * 2);
        char *new_line = realloc(line->chars, max_len * sizeof(char));

        if (new_line == NULL) {
            printf("Error: Не удалось выделить память для расширения предложения <line> в <append_char> .");
            return EXIT_FAILURE;
        }

        line->chars = new_line;
        line->max_len = max_len;
    }

    line->chars[line->real_len++] = ch;

    return EXIT_SUCCESS;
}

int append_sentence(Text *text, Sentence *line)
{
    if (append_char(line, '\0') == EXIT_FAILURE) {
        printf("Error: Не удалось вставить <\\0> в конец строки.");
        return EXIT_FAILURE;
    }

    line->real_len--;

    if (text->real_count == text->max_count) {
        if (text->max_count > SIZE_MAX / (2 * sizeof(Sentence))) {
            printf("Error: Достигнут лимит значения переменной типа size_t.");
            return EXIT_FAILURE;
        }

        if (text->max_count > SIZE_MAX / 2) {
            printf("Error: Достигнут лимит значения переменной типа size_t.");
            return EXIT_FAILURE;
        }

        size_t max_count = (text->real_count == 0 ? 4 : text->max_count * 2);
        Sentence *new_text = realloc(text->sentences, sizeof(Sentence) * max_count);

        if (new_text == NULL) {
            printf("Error: Программа не смогла выделить память под новые предложения.");
            return EXIT_FAILURE;
        }

        text->max_count = max_count;
        text->sentences = new_text;
    }

    text->sentences[text->real_count++] = *line;
    *line = (Sentence){0}; 

    return EXIT_SUCCESS;
}

int read_text(Text *text)
{
    int ch;
    int old_ch = 0;
    
    Sentence real_line = {0};

    while ((ch = getchar()) != EOF) {

        // прочитать и если разрешено постобработку делать при считывании а не потом
        // то написать:

        /*
            if(real_line.real_len == 0) {
                if (isspace(ch))
                    continue    
            } 
        
        */

        if (ch == '\n' && old_ch == '\n') {
            break;
        }

        if (append_char(&real_line, (char)ch) == EXIT_FAILURE) {
                free(real_line.chars);
                return EXIT_FAILURE;
        }
        if (is_end_sentence((char)ch)) {

            if (append_sentence(text, &real_line) == EXIT_FAILURE) {
                free(real_line.chars);
                return EXIT_FAILURE;
            }

        } 

        old_ch = ch;
    }

    if (real_line.real_len > 0) {
        if (append_sentence(text, &real_line) == EXIT_FAILURE) {
            free(real_line.chars);
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}

void memory_work(Text *text) {

    size_t line_num;

    for (line_num = 0; line_num < text->real_count; line_num++) {
        free(text->sentences[line_num].chars);
    }

    free(text->sentences);
    *text = (Text){0};
}