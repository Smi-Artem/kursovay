#include <wchar.h>
#include <wctype.h>
#include <stdlib.h>

#include "../include/info.h"
#include "../include/functions.h"

#define IN_WORD 1
#define OUT_WORD 0

typedef struct {
    wchar_t *first_word;
    wchar_t *second_word;
    size_t count;
} WordPair;

typedef struct {
    WordPair *pair;
    size_t pair_count;
    size_t max_count;
} Pair_list;

void print_for_func5() {}

void append_char_to_pair(wchar_t *word, wchar_t ch) {


    // if pair_count == max_count

    size_t len = wcslen(word);
    // просто доьавляю символ и потом \0



}

int append_pair_to_list(Pair_list* pair_list, WordPair* pair) {
    
    if (pair_list->pair_count == pair_list->max_count) {
        
        size_t max_cnt = pair_list->max_count;

        max_cnt = (max_cnt == 0 ? 4 : max_cnt * 2);      

        Pair_list *tmp_list = realloc(pair_list->pair, max_cnt * sizeof(WordPair));

        if (tmp_list == NULL) {
            printf("Error: Не удалось выделить память под новый список пар.");
            return EXIT_FAILURE;
        }

        pair_list->max_count = max_cnt;

        pair_list = tmp_list;
        tmp_list = NULL;
    }   

    pair_list->pair[pair_list->pair_count++] = *pair;

    return EXIT_SUCCESS;

}

size_t check_pair_in(Pair_list *pair_list, WordPair *real_pair) { //index иначе

    for (size_t index_pair = 0; index_pair < pair_list->pair_count; index_pair++) {
        if (!wcscoll (pair_list->pair[index_pair].first_word, real_pair->first_word) && !wcscoll (pair_list->pair[index_pair].second_word, real_pair->second_word)) {
            return index_pair;
        }
    }
    return -1;
}

void function_5(Text *text, long long int k) {

    if (k <= 0) {
        printf("Error: invalid K.");
        return;     
    }

    Pair_list pair_array = {0};
    pair_array.pair = calloc(k, sizeof(WordPair));

    if (pair_array.pair == NULL) {
        printf("Error: Не удалось выделить память под кучу с парами.");
        return;
    }
    
    for (size_t num_line = 0; num_line < text->real_count; num_line++) {
        
        WordPair *tmp_pair_array = calloc(k, sizeof(WordPair));

        // tmp_pair_array == NULL проверка

        int status = OUT_WORD; 
        size_t count_word = 0;

        for (size_t index_ch = 0; index_ch < text->sentences[num_line].real_len; index_ch++) {

            if (status == OUT_WORD) {

                if (is_word_delimiter(text->sentences[num_line].chars[index_ch]) == TRUE) 
                    continue;
                
                status = IN_WORD;
            }

            if (status == IN_WORD)
                if (is_word_delimiter(text->sentences[num_line].chars[index_ch]) == TRUE) {
                    status = OUT_WORD;
                    count_word++;
                    // тут нужно подумать или вести временнные переменные типа Sentence
                    // или может по буквам добавлятть и после каждой буквы \0
                    // сохранить слово как второе и первое следующего
                    //qsort по кол-во вхождений

                }
        
            //  for до счетчика пар
            //  если пара есть то +1 иначе append_pair()

            
            
          






        }

        






    }


}