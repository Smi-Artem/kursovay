#include <stdio.h>
#include <wchar.h>

#include "../include/info.h"

void start_message()
{
    wprintf(L"Course work for option %d.7, created by Artem Smirnov.\n", GRADE);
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
    wprintf(L"~ AVAILABLE COMMANDS ~\n\n");

    wprintf(L"!!! INPUT FORMAT !!!\n");
    wprintf(L"<command number> [additional arguments]\n");
    wprintf(L"<text to process>\n\n");

    wprintf(L"0. Output of the text after preprocessing.\n\n"); 
                                                            
    wprintf(L"1. Remove sentences that contain no lowercase letters.\n\n");

    wprintf(L"2. Remove sentences in which every word is at most three characters long.\n");
    wprintf(L"Keep sentences that contain no words.\n\n");

    wprintf(L"3. Sort sentences in descending order by the combined length of their first and last words.\n");
    wprintf(L"If a sentence contains only one word, count its length once.\n");
    wprintf(L"If two sentences have the same key, keep them in their original order.\n");
    wprintf(L"The sort key for a sentence with no words is 0.\n");
    wprintf(L"If no sentence contains any words, output the preprocessed text in its original order.\n\n");

    wprintf(L"4. Remove sentences in which the sum of all digits is 13.\n");
    wprintf(L"Include digits that appear inside words.\n\n");

    wprintf(L"5 K. Count occurrences of ordered pairs of adjacent words, ignoring case.\n");
    wprintf(L"Count only pairs within the same sentence. Include overlapping pairs.\n");
    wprintf(L"Print the K most frequent distinct pairs in lowercase, one per line, in the format <word1 word2: "
           "count>.\n");
    wprintf(L"If there are fewer than K pairs, print all of them. If there are no pairs, print nothing.\n");
    wprintf(L"Sort pairs by decreasing frequency. Break ties lexicographically by Unicode code point,\n");
    wprintf(L"comparing the first word and then the second word.\n");
    wprintf(L"K must be greater than 0. Otherwise, print \"Error: invalid K\".\n\n");
    wprintf(L"6. help command\n\n");
    wprintf(L"--This translation was produced with the help of AI and may contain inaccuracies.\n\n");
}