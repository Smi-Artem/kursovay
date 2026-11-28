

#include <stdio.h>

#include "../include/info.h"

void start_message() {
    printf("Course work for option <%d.7>, created by Artem Smirnov.\n", GRADE);
}

void print_text(Text *text) {

    size_t line_num;

    for (line_num = 0; line_num < text->real_count; line_num++) {
        printf("%s", text->sentences[line_num].chars);
    }
}