

#ifndef INPUT
#define INPUT

#include "info.h"

int is_end_sentence(char ch);
int append_char(Sentence *line, char ch);
int append_sentence(Text *text, Sentence *line);
int read_text(Text *text);
void memory_work(Text *text);

#endif