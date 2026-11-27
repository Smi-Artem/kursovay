
#include <stdlib.h>
#include <stdio.h>
#include "../include/info.h"



int is_end_sentence(char ch) {

    if (ch == '.')
        return 1;

    if (ch == '!')
        return 1;

    if (ch == '?')
        return 1;

    return 0;

} 

int append_char(Sentence* line, char ch) {


    if (line->real_len == line->max_len) {

        if (line->max_len > SIZE_MAX / 2) {
            printf("Error: Достигнут лимит значения переменной <max_len> в <append_char()> типа size_t.");
            return 1;
        }

        if (line->max_len > SIZE_MAX / (2 * sizeof(char))) {
            printf("Error: Достигнут лимит значения переменной <max_len> в <append_char()> типа size_t.");
            return 1;
        }

        line->max_len = (line->real_len == 0 ? 16 : line->real_len * 2);
        char* new_line = realloc(line->chars, line->max_len * sizeof(char));

        if (new_line == NULL) {
            printf("Error: Не удалось выделить память для расширения предложения <line> в <append_char> .");
            return 1;
        }
        
        line->chars = new_line;
    }

    line->chars[line->real_len++] = ch;

    return 0;

}

int append_sentence(Text* text, Sentence* line) {

    append_char(line, '\0');
    
    if (text->real_count == text->max_count) {
            
            if (text->max_count > SIZE_MAX / (2 * sizeof(Sentence))) {
                printf("Error: Достигнут лимит значения переменной типа size_t.");
                return 1;
            }

            if (text->max_count > SIZE_MAX / 2) {
                printf("Error: Достигнут лимит значения переменной типа size_t.");
                return 1;
            }

            text->max_count = (text->real_count  == 0 ? 4 : text->max_count * 2);
            Sentence* new_text = realloc(text->sentences, sizeof(Sentence) * text->max_count);

            if (new_text == NULL) {
                printf("Error: Программа не смогла выделить память под новые предложения.");
                return 1;
            }

            text->sentences = new_text;
        }
    
    text->sentences[text->real_count++] = *line;

    return 0;
}


int read_text(Text* text) {

    char ch;
    size_t line_number = 0;

    while ((ch = getchar()) != EOF) {
        
        if (text->sentences[line_number].real_len == 0 && ch == '\n') 
            return 0; //ввод закончился
        
        if (is_end_sentence(ch)){
            append_char(&text->sentences[line_number], ch);
            append_sentence(text, &text->sentences[line_number++]);
            continue;
        }

        append_char(&text->sentences[line_number], ch);
         
    }

    return 0;
}
