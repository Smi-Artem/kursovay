#include <stdio.h>
#include "../include/info.h"
#include "../include/input.h"
#include "../include/output.h"

int main() {

    Text text = {0};
    long long int num_command;
    long long int num_arg1; // 1 аргумент команды
    
    start_message();

    if (read_command(&num_command) == EXIT_FAILURE) 
        return EXIT_FAILURE;
    
    if (read_argument(&num_arg1) == EXIT_FAILURE) 
        return EXIT_FAILURE;

    if (read_text(&text) == EXIT_FAILURE) {
        memory_work(&text);
        return EXIT_FAILURE;
    }
    
    
    // switch case
    print_text(&text);


    // подчистка памяти
    memory_work(&text);

    return EXIT_SUCCESS;
}