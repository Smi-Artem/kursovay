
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

void print_for_func5(Pair_list *pair_list, size_t k);
int compare_revers_pair_sort(const void *a, const void *b);
void memory_word_pair(Pair_list *pair_array);
void free_two_pairs(WordPair *pair1, WordPair *pair2);
int append_char_to_pair(wchar_t **word, wchar_t ch, size_t *len, size_t *max_len);
int append_pair_to_list(Pair_list *pair_list, WordPair *pair);
long long int check_pair_in(Pair_list *pair_list, WordPair *real_pair);
int function_5(Text *text, long long int k);

#endif