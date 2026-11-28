

#ifndef INPUT
#define INPUT

#include "info.h"

int read_command(long long int * const command);
int read_argument(long long int * const argument);
int is_end_sentence(char ch);
int append_char(Sentence *line, char ch);
int append_sentence(Text *text, Sentence *line);
int read_text(Text *text);
void memory_work(Text *text);

#endif