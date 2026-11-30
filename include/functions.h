
#ifndef FUNCTIONS
#define FUNCTIONS

#include <wchar.h>

#include "info.h"

int lower_str_cmp(const wchar_t *str1, const wchar_t *str2);
void delete_ravm_str(Text *text);
void preprocessing_text(Text *text);

void function_0(Text *text);
void function_1(Text *text);

int is_word_delimiter(wchar_t ch);
void function_2(Text *text);

size_t sum_len_fl_words(const Sentence *line);
int compare(const void *ptr1, const void *ptr2);
void function_3(Text *text);

void function_4(Text *text);

#endif