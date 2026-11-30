

#ifndef INPUT
#define INPUT

#include <wchar.h>

#include "info.h"

int read_command(long long int *const command);
int read_argument(long long int *const argument);
int is_end_sentence(wchar_t ch);
int append_char(Sentence *line, wchar_t ch);
int append_sentence(Text *text, Sentence *line);
int read_text(Text *text);
void memory_work(Text *text);

#endif