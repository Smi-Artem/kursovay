#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

#include "../include/functions.h"
#include "../include/info.h"

#define IN_WORD 1
#define OUT_WORD 0

// Вывода результата обработки текса 5 функции
void print_for_func5(Pair_list *pair_list, size_t k)
{
    for (size_t num_pair = 0; num_pair < k && num_pair < pair_list->pair_count; num_pair++) {
        wprintf(L"%ls %ls: %zu\n", pair_list->pair[num_pair].first_word,
                pair_list->pair[num_pair].second_word, pair_list->pair[num_pair].count);
    }
}

// Чистка выделенной памяти под список пар
void memory_word_pair(Pair_list *pair_array)
{
    for (size_t num_pair = 0; num_pair < pair_array->pair_count; num_pair++) {
        free(pair_array->pair[num_pair].first_word);
        free(pair_array->pair[num_pair].second_word);
    }
    free(pair_array->pair);
    *pair_array = (Pair_list){0};
}

// Функция компоратор для обратной сортировки пар по количеству их вхождений
int compare_revers_pair_sort(const void *a, const void *b)
{
    WordPair pair1 = *(WordPair *)a;
    WordPair pair2 = *(WordPair *)b;

    if (pair1.count < pair2.count)
        return 1;
    if (pair1.count > pair2.count)
        return -1;

    int cmp = wcscmp(pair1.first_word, pair2.first_word);

    if (cmp != 0)
        return cmp;

    return wcscmp(pair1.second_word, pair2.second_word);
}

// Добавление символа в слово пары
// Возвращет 1 или 0 в зависимости от успешности выполнения
int append_char_to_pair(wchar_t **word, wchar_t ch, size_t *len, size_t *max_len)
{
    if (*len + 1 >= *max_len) {
        size_t new_max_len = (*max_len == 0 ? 16 : *max_len * 2);
        wchar_t *tmp_word = realloc(*word, sizeof(wchar_t) * new_max_len);
        // изменил из за добавления **word вместо *word

        if (tmp_word == NULL) {
            wprintf(L"Error: failed to allocate memory for word expansion.");
            return EXIT_FAILURE;
        }

        *word = tmp_word; // изменил из за **word
        tmp_word = NULL;
        *max_len = new_max_len;
    }
    // изменил из за **word
    (*word)[(*len)++] = towlower(ch);
    (*word)[*len] = L'\0';

    return EXIT_SUCCESS;
}

// Добавление пары в общий список пар
// Возвращет 1 или 0 в зависимости от успешности выполнения
int append_pair_to_list(Pair_list *pair_list, WordPair *pair)
{
    if (pair_list->pair_count == pair_list->max_count) {
        size_t max_cnt = pair_list->max_count;

        max_cnt = (max_cnt == 0 ? 4 : max_cnt * 2);


        WordPair *tmp_list = realloc(pair_list->pair, max_cnt * sizeof(WordPair));

        if (tmp_list == NULL) {
            wprintf(L"Error: Failed to allocate memory for the new list of pairs.");
            return EXIT_FAILURE;
        }

        pair_list->max_count = max_cnt;

        pair_list->pair = tmp_list;
        tmp_list = NULL;
    }

    pair_list->pair[pair_list->pair_count++] = *pair;

    return EXIT_SUCCESS;
}

// Провека встречается ли пара в списке пар
// Возвращает индекс пары, иначе если такой пары нет то -1
long long int check_pair_in(Pair_list *pair_list, WordPair *real_pair)
{
    for (size_t index_pair = 0; index_pair < pair_list->pair_count; index_pair++) {
        if (!wcscmp(pair_list->pair[index_pair].first_word, real_pair->first_word) &&
            !wcscmp(pair_list->pair[index_pair].second_word, real_pair->second_word)) {
            return index_pair;
        }
    }
    return -1;
}

// 5 функция, находит k наиболее встречаемых в тексте пар слов
// Возвращет 1 или 0 в зависимости от успешности выполнения
int function_5(Text *text, long long int k)
{
    if (k <= 0) {
        wprintf(L"Error: invalid K.");
        return EXIT_FAILURE;
    }

    Pair_list pair_array = {0};

    for (size_t num_line = 0; num_line < text->real_count; num_line++) {
        int status = OUT_WORD;
        size_t count_word = 0;

        WordPair pair1 = {0};
        WordPair pair2 = {0};

        for (size_t index_ch = 0; index_ch < text->sentences[num_line].real_len; index_ch++) {
            if (status == OUT_WORD) {
                if (is_word_delimiter(text->sentences[num_line].chars[index_ch]) == TRUE)
                    continue;

                status = IN_WORD;
            }

            if (status == IN_WORD) {
                if (is_word_delimiter(text->sentences[num_line].chars[index_ch]) == TRUE) {
                    status = OUT_WORD;

                    if (count_word == 0) {
                        count_word++;
                        continue;
                    }

                    long long int index_pair = check_pair_in(&pair_array, &pair1);

                    if (index_pair != -1) {
                        pair_array.pair[index_pair].count++;
                        free(pair1.first_word);
                        free(pair1.second_word);
                    } else {
                        pair1.count = 1;
                        if (append_pair_to_list(&pair_array, &pair1) == EXIT_FAILURE) {
                            free(pair1.first_word);
                            free(pair2.first_word);
                            free(pair1.second_word);
                            free(pair2.second_word);
                            memory_word_pair(&pair_array);
                            return EXIT_FAILURE;
                        }
                    }

                    pair1 = pair2;
                    pair2 = (WordPair){0};
                    count_word++;

                } else if (is_word_delimiter(text->sentences[num_line].chars[index_ch]) == FALSE) {
                    if (count_word == 0) {
                        if (append_char_to_pair(&pair1.first_word, text->sentences[num_line].chars[index_ch],
                                                &pair1.len1, &pair1.max_len1) == EXIT_FAILURE) {
                            free(pair1.first_word);
                            free(pair2.first_word);
                            free(pair1.second_word);
                            free(pair2.second_word);
                            memory_word_pair(&pair_array);
                            return EXIT_FAILURE;
                        }
                    } else {
                        if (append_char_to_pair(&pair1.second_word, text->sentences[num_line].chars[index_ch],
                                                &pair1.len2, &pair1.max_len2) == EXIT_FAILURE) {
                            free(pair1.first_word);
                            free(pair2.first_word);
                            free(pair1.second_word);
                            free(pair2.second_word);
                            memory_word_pair(&pair_array);
                            return EXIT_FAILURE;
                        }
                        if (append_char_to_pair(&pair2.first_word, text->sentences[num_line].chars[index_ch],
                                                &pair2.len1, &pair2.max_len1) == EXIT_FAILURE) {
                            free(pair1.first_word);
                            free(pair2.first_word);
                            free(pair1.second_word);
                            free(pair2.second_word);
                            memory_word_pair(&pair_array);
                            return EXIT_FAILURE;
                        }
                    }
                }
            }
        }

        free(pair1.first_word);
        free(pair2.first_word);
        free(pair1.second_word);
        free(pair2.second_word);

        pair1 = (WordPair){0};
        pair2 = (WordPair){0};
    }

    qsort(pair_array.pair, pair_array.pair_count, sizeof(WordPair), compare_revers_pair_sort);
    print_for_func5(&pair_array, k);

    memory_word_pair(&pair_array);

    return EXIT_SUCCESS;
}