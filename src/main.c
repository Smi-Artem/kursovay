#include <stdio.h>
#include "../include/info.h"
#include "../include/input.h"
#include "../include/output.h"

int main() {

    Text text = {0};

    start_message();
    //read_command
    // read_argument
    read_text(&text);
    
    // switch case
    print_text(&text);


    // подчистка памяти

    if (memory_work(&text) == EXIT_FAILURE) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}