#include <stdio.h>
#include <wchar.h>

#include "../include/info.h"

void start_message()
{
    printf("Course work for option %d.7, created by Artem Smirnov.\n", GRADE);
}

// Выводит на экран текст из структуры Text
void print_text(Text *text)
{
    size_t line_num;

    for (line_num = 0; line_num < text->real_count; line_num++) {
        wprintf(L"%ls", text->sentences[line_num].chars);
    }
}

// Выводит справку по командам
void help()
{
    printf("~ AVAILABLE COMMANDS ~\n\n");

    printf("!!! INPUT FORMAT !!!\n");
    printf("<command number> [additional arguments]\n");
    printf("<text to process>\n\n");

    printf("0. Output of the text after preprocessing.\n\n"); // вывод текста после первичной обязательной
                                                              // обработки
    printf("1. Remove sentences that contain no lowercase letters.\n\n");

    printf("2. Remove sentences in which every word is at most three characters long.\n");
    printf("Keep sentences that contain no words.\n\n");

    printf("3. Sort sentences in descending order by the combined length of their first and last words.\n");
    printf("If a sentence contains only one word, count its length once.\n");
    printf("If two sentences have the same key, keep them in their original order.\n");
    printf("The sort key for a sentence with no words is 0.\n");
    printf("If no sentence contains any words, output the preprocessed text in its original order.\n\n");

    printf("4. Remove sentences in which the sum of all digits is 13.\n");
    printf("Include digits that appear inside words.\n\n");

    printf("5 K. Count occurrences of ordered pairs of adjacent words, ignoring case.\n");
    printf("Count only pairs within the same sentence. Include overlapping pairs.\n");
    printf("Print the K most frequent distinct pairs in lowercase, one per line, in the format <word1 word2: "
           "count>.\n");
    printf("If there are fewer than K pairs, print all of them. If there are no pairs, print nothing.\n");
    printf("Sort pairs by decreasing frequency. Break ties lexicographically by Unicode code point,\n");
    printf("comparing the first word and then the second word.\n");
    printf("K must be greater than 0. Otherwise, print \"Error: invalid K\".\n\n");
    printf("6. help command\n\n");
    printf("--This translation was produced with the help of AI and may contain inaccuracies.\n\n");
}