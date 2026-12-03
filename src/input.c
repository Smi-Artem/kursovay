#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#include "../include/info.h"
#include "../include/input.h"

// Считывает номер команды пользователя
// Возвращет 1 или 0 в зависимости от успешности выполнения
int read_command(long long int *const command)
{
    if (wscanf(L"%lld", command) != 1) {
        wprintf(L"Error: Failed to read the command.");
        return EXIT_FAILURE;
    }

    if (*command > MAX_COMMAND || *command < MIN_COMMAND) {
        wprintf(L"Error: Enter a command number from %d to %d.", MIN_COMMAND, MAX_COMMAND);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Считывает аргумент для команды
// Возвращет 1 или 0 в зависимости от успешности выполнения
int read_argument(long long int *const argument)
{
    if (wscanf(L"%lld", argument) != 1) {
        wprintf(L"Error: Failed to read the argument.");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Проверяет явл-ся ли символ типа wchar_t символом конца предложения
// Возвращает 1 если символ - символ конца предложения, иначе 0
int is_end_sentence(wchar_t ch)
{
    if (ch == L'.')
        return TRUE;

    if (ch == L'!')
        return TRUE;

    if (ch == L'?')
        return TRUE;

    return FALSE;
}

// Добавляет символ в структуру предложений Sentence
// Возвращет 1 или 0 в зависимости от успешности выполнения
int append_char(Sentence *line, wchar_t ch)
{
    if (line->real_len == line->max_len) {
        if (line->max_len > SIZE_MAX / 2) {
            wprintf(L"Error: The limit for the variable <max_len> in <append_char()> of type size_t has been "
                   "reached.");
            return EXIT_FAILURE;
        }

        if (line->max_len > SIZE_MAX / (2 * sizeof(wchar_t))) {
            wprintf(L"Error: The limit for the variable <max_len> in <append_char()> of type size_t has been "
                   "reached.");
            return EXIT_FAILURE;
        }

        size_t max_len = (line->real_len == 0 ? 16 : line->real_len * 2);
        wchar_t *new_line = realloc(line->chars, max_len * sizeof(wchar_t));

        if (new_line == NULL) {
            wprintf(L"Error: Failed to allocate memory for extending the sentence <line> at <append_char>.");
            return EXIT_FAILURE;
        }

        line->chars = new_line;
        line->max_len = max_len;
    }

    line->chars[line->real_len++] = ch;

    return EXIT_SUCCESS;
}

// Добавляет структуру предлжений Sentenceв в структуру текста Text
// Возвращет 1 или 0 в зависимости от успешности выполнения
int append_sentence(Text *text, Sentence *line)
{
    if (append_char(line, L'\0') == EXIT_FAILURE) {
        wprintf(L"Error: Could not insert <\\0> at the end of the string.");
        return EXIT_FAILURE;
    }

    line->real_len--;

    if (text->real_count == text->max_count) {
        if (text->max_count > SIZE_MAX / (2 * sizeof(Sentence))) {
            wprintf(L"Error: The limit for a variable of type size_t has been reached.");
            return EXIT_FAILURE;
        }

        if (text->max_count > SIZE_MAX / 2) {
            wprintf(L"Error: The limit for a variable of type size_t has been reached.");
            return EXIT_FAILURE;
        }

        size_t max_count = (text->real_count == 0 ? 4 : text->max_count * 2);
        Sentence *new_text = realloc(text->sentences, sizeof(Sentence) * max_count);

        if (new_text == NULL) {
            wprintf(L"Error: The program was unable to allocate memory for new sentences.");
            return EXIT_FAILURE;
        }

        text->max_count = max_count;
        text->sentences = new_text;
    }

    text->sentences[text->real_count++] = *line;
    *line = (Sentence){0};

    return EXIT_SUCCESS;
}

// Считывает текст пользователя из потока stdin в структуру Text
// Возвращет 1 или 0 в зависимости от успешности выполнения
int read_text(Text *text)
{
    wint_t ch;
    wint_t old_ch = 0;

    Sentence real_line = {0};

    while ((ch = getwchar()) != WEOF) {
        if (ch == L'\n' && old_ch == L'\n') {
            break;
        }

        if (append_char(&real_line, (wchar_t)ch) == EXIT_FAILURE) {
            free(real_line.chars);
            return EXIT_FAILURE;
        }
        if (is_end_sentence((wchar_t)ch)) {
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

// Очищает память выделенную для сохранения текста
void memory_work(Text *text)
{
    size_t line_num;

    for (line_num = 0; line_num < text->real_count; line_num++) {
        free(text->sentences[line_num].chars);
    }

    free(text->sentences);
    *text = (Text){0};
}