#include <wchar.h>
#include <wctype.h>
#include <stdlib.h>

#include "../include/info.h"
#include "../include/functions.h"

#define IN_WORD 1
#define OUT_WORD 0


void print_for_func5(Pair_list *pair_list, size_t k) {

    for (size_t num_pair = 0; num_pair < k && num_pair < pair_list->pair_count; num_pair++) {
        wprintf(L"%ls %ls: %zu\n", pair_list->pair[num_pair].first_word, pair_list->pair[num_pair].second_word, pair_list->pair[num_pair].count);
    }

}

int compare_revers_pair_sort (const void * a, const void * b) {
    
    WordPair pair1 = *(WordPair*)a;
    WordPair pair2 = *(WordPair*)b;
    
    if ( pair1.count < pair2.count ) return 1;
    if ( pair1.count > pair2.count ) return -1;   

    int cmp = wcscmp(pair1.first_word, pair2.first_word);

    if (cmp != 0)
        return cmp;

    return wcscmp(pair1.second_word, pair2.second_word);
}


// тут изменил
int append_char_to_pair(wchar_t **word, wchar_t ch, size_t *len, size_t *max_len) {


    if (*len + 1 >= *max_len) {
        size_t new_max_len = (*max_len == 0 ? 16: *max_len * 2);
        wchar_t *tmp_word = realloc(*word, sizeof(wchar_t) *  new_max_len);
        // изменил из за добавления **word вместо *word

        if (tmp_word == NULL) {
            printf("Error: не удалось выделить память под расширение слова.");
            return EXIT_FAILURE;
        }

        *word = tmp_word; //изменил из за **word
        tmp_word = NULL;
        *max_len = new_max_len;
    }
    // изменил из за **word
    (*word)[(*len)++] = towlower(ch);
    (*word)[*len] = L'\0';

    return EXIT_SUCCESS;
}

int append_pair_to_list(Pair_list* pair_list, WordPair* pair) {
    
    if (pair_list->pair_count == pair_list->max_count) {
        
        size_t max_cnt = pair_list->max_count;

        max_cnt = (max_cnt == 0 ? 4 : max_cnt * 2);      

    
        WordPair *tmp_list = realloc(pair_list->pair, max_cnt * sizeof(WordPair));

        if (tmp_list == NULL) {
            printf("Error: Не удалось выделить память под новый список пар.");
            return EXIT_FAILURE;
        }

        pair_list->max_count = max_cnt;

        pair_list->pair = tmp_list;
        tmp_list = NULL;
    }   

    pair_list->pair[pair_list->pair_count++] = *pair;

    return EXIT_SUCCESS;

}

long long int check_pair_in(Pair_list *pair_list, WordPair *real_pair) { 

    for (size_t index_pair = 0; index_pair < pair_list->pair_count; index_pair++) {
        if (!wcscmp (pair_list->pair[index_pair].first_word, real_pair->first_word) && !wcscmp (pair_list->pair[index_pair].second_word, real_pair->second_word)) {
            return index_pair;
        }
    }
    return -1;
}

int function_5(Text *text, long long int k) {

    if (k <= 0) {
        printf("Error: invalid K.");
        return EXIT_FAILURE;     
    }

    Pair_list pair_array = {0};

    for (size_t num_line = 0; num_line < text->real_count; num_line++) {
        
        Pair_list tmp_pair_array = {0};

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

                    long long int index_pair = check_pair_in(&tmp_pair_array, &pair1);
                    
                    if (index_pair != -1) {
                        tmp_pair_array.pair[index_pair].count++;
                        free(pair1.first_word);
                        free(pair1.second_word);          
                    } else {
                        pair1.count = 1;
                        append_pair_to_list(&tmp_pair_array, &pair1);
                    }
                    pair1 = pair2;
                    pair2 = (WordPair){0};
                    count_word++;
                    // добавить слово в список наш или увеличить ++
                    // pair1 add to list || pair1 = pair2 || paar2 = 0

                    // тут нужно подумать или вести временнные переменные типа Sentence
                    // или может по буквам добавлятть и после каждой буквы \0
                    // сохранить слово как второе и первое следующего
                    //qsort по кол-во вхождений
                    
                } else if (is_word_delimiter(text->sentences[num_line].chars[index_ch]) == FALSE) {
                    // добавлять в общий массив
                    if (count_word == 0) {
                        append_char_to_pair(&pair1.first_word, text->sentences[num_line].chars[index_ch], &pair1.len1, &pair1.max_len1);
                    } else {
                        append_char_to_pair(&pair1.second_word, text->sentences[num_line].chars[index_ch], &pair1.len2, &pair1.max_len2);
                        append_char_to_pair(&pair2.first_word, text->sentences[num_line].chars[index_ch], &pair2.len1, &pair2.max_len1);
                    }
        
                }
            }
        }


        qsort(tmp_pair_array.pair, tmp_pair_array.pair_count, sizeof(WordPair), compare_revers_pair_sort);  

        for (size_t index = 0; index < (size_t)k && index < tmp_pair_array.pair_count; index++) {
            long long int index_pair = check_pair_in(&pair_array, &tmp_pair_array.pair[index]);
            
            if (index_pair != -1) {
                if (pair_array.pair[index_pair].count < tmp_pair_array.pair[index].count) {
                    pair_array.pair[index_pair].count = tmp_pair_array.pair[index].count;
                }
                continue;
            }

            if (append_pair_to_list(&pair_array, &tmp_pair_array.pair[index]) == EXIT_FAILURE) {
                free(pair1.first_word);
                free(pair2.first_word);
                free(pair1.second_word);
                free(pair2.second_word);

                pair1 = (WordPair){0};
                pair2 = (WordPair){0};
        

                for (size_t i = 0; i < tmp_pair_array.pair_count; i++) {
                    free(tmp_pair_array.pair[i].first_word);
                    free(tmp_pair_array.pair[i].second_word);
                }
                free(tmp_pair_array.pair);
                tmp_pair_array = (Pair_list){0};
                
                for (size_t num_pair = 0; num_pair < pair_array.pair_count; num_pair++) {
                    free(pair_array.pair[num_pair].first_word);
                    free(pair_array.pair[num_pair].second_word);
                }
                free(pair_array.pair);
                pair_array = (Pair_list){0};

                return EXIT_FAILURE;
            }

            tmp_pair_array.pair[index] = (WordPair){0};
                
        }


        // clean memor
        free(pair1.first_word);
        free(pair2.first_word);
        free(pair1.second_word);
        free(pair2.second_word);

        pair1 = (WordPair){0};
        pair2 = (WordPair){0};
        

        for (size_t i = 0; i < tmp_pair_array.pair_count; i++) {
            free(tmp_pair_array.pair[i].first_word);
            free(tmp_pair_array.pair[i].second_word);
        }
        free(tmp_pair_array.pair);
        tmp_pair_array = (Pair_list){0};
    }

    qsort(pair_array.pair, pair_array.pair_count, sizeof(WordPair), compare_revers_pair_sort);
    print_for_func5(&pair_array, k);

    for (size_t num_pair = 0; num_pair < pair_array.pair_count; num_pair++) {
        free(pair_array.pair[num_pair].first_word);
        free(pair_array.pair[num_pair].second_word);
    }
    free(pair_array.pair);
    pair_array = (Pair_list){0};

    return EXIT_SUCCESS;
}