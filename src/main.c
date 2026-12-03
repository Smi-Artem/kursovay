#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/functions.h"
#include "../include/info.h"
#include "../include/input.h"
#include "../include/output.h"

int main()
{   
    if (setlocale(LC_ALL, "ru_RU.UTF-8") == NULL && setlocale(LC_ALL, "C.UTF-8") == NULL) {
        wprintf(L"Error: UTF-8 locale not found.\n");
        return EXIT_SUCCESS;
    }

    Text text = {0};
    long long int num_command;
    long long int num_arg1; // 1 аргумент команды

    start_message();

    if (read_command(&num_command) == EXIT_FAILURE)
        return EXIT_SUCCESS;

    switch (num_command) {
        case 5:
            if (read_argument(&num_arg1) == EXIT_FAILURE)
                return EXIT_SUCCESS;
            break;
        case 6:
            help();
            return EXIT_SUCCESS;
    }

    if (read_text(&text) == EXIT_FAILURE) {
        memory_work(&text);
        return EXIT_SUCCESS;
    }

    preprocessing_text(&text);

    switch (num_command) {
        case 0:
            function_0(&text);
            memory_work(&text);
            return EXIT_SUCCESS;
        case 1:
            function_1(&text);
            break;
        case 2:
            function_2(&text);
            break;
        case 3:
            function_3(&text);
            break;
        case 4:
            function_4(&text);
            break;
        case 5:
            if (function_5(&text, num_arg1) == EXIT_FAILURE) {
                memory_work(&text);
                return EXIT_SUCCESS;
            };

            memory_work(&text);
            return EXIT_SUCCESS;
    }

    print_text(&text);
    memory_work(&text);

    return EXIT_SUCCESS;
}
