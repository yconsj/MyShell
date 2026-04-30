#include <string.h>
#include <unistd.h> 
#include <stdlib.h>
#include <stdio.h>
#include "utils.h"
#include "builtins.h"

/*
    List of builtins commands
*/

const builtin_entry_t builtin_entries[] = {
    {"cd", &sh_cd},
    {"help", &sh_help}
};
#define NUM_ENTRIES (sizeof(builtin_entries) / sizeof(builtin_entry_t))
/*
    get builtin function
    args: command
    returns: function if present otherwise NULL
*/
builtin_func_t get_builtin(char** args){
    for(int i=0; i < NUM_ENTRIES; i++ ){
        if(strcmp(args[0], builtin_entries[i].name) == 0){
            return builtin_entries[i].func;
        }
    }
    return NULL;
}

/*
    change directory
*/
int sh_cd(char** args){
    if (args[1] == NULL){
        exit(EXIT_FAILURE);
    }
    chdir(args[1]);
    return 1;
}

/*
    print help message for the shell
*/
int sh_help(char** args){

}