#include "main.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "builtins.h"
#include "utils.h"

int main(int argc, char **arv) {

    // run main loop
    sh_loop();

    return EXIT_SUCCESS;
}

void sh_loop() {
    char *line;
    char **args;
    int status;
    do {

        print_prefix();
        line = read_line();
        args = parse_line(line);        
        status = execute(args);


        free(args);
        free(line);

        
    } while (status);
}

#define CWD_BUFFERSIZE 124
void print_prefix(){
    /* get current working directory to display*/
    char* buffer = malloc(sizeof(char) * CWD_BUFFERSIZE);
    getcwd(buffer, CWD_BUFFERSIZE);
    if (buffer == NULL){
        fprintf(stderr, "Working directory name too large!");
        exit(EXIT_FAILURE); //  TODO better handle
    }
    printf("%s: ", buffer);
}


#define RL_BUFFERSIZE 124
/*
    read a line from stdin

    retuns: line read
*/
char* read_line(){
    int bufsize = RL_BUFFERSIZE;
    int position = 0;

    char* buffer = malloc(sizeof(char) * RL_BUFFERSIZE);
    char c;

    if (buffer == NULL){
        fprintf(stderr, "Couldnt allocate buffer!");
        exit(EXIT_FAILURE);
    }

    // read the line
    while(1){
        c = getchar();
        if (c == EOF || c == '\n'){
            buffer[position] = '\0';
            return buffer;
        }
        buffer[position] = c;
        position++;

        // buffer exceeded
        if (position >= RL_BUFFERSIZE){
            //TODO reallocate?
            fprintf(stderr, "Buffer exceeded");
            exit(EXIT_FAILURE);
        }
    }

}

#define TOK_BUFFERSIZE 32
#define TOK_DELIMETERS " \n\r"
/*
    parse a line string into arguments

    args: sting line to parse
    returns: array of sting tokens
*/
char** parse_line(char* line){
    
    char** tokens = malloc(sizeof(char*) * TOK_BUFFERSIZE);
    char* token = strtok(line, TOK_DELIMETERS);
    int position = 0;
    while (token != NULL){
        //todo parse
        tokens[position] = token;
        position++;

        token = strtok(NULL, TOK_DELIMETERS);
    }
    
    return tokens;
    
}

/*
    execute a builtin or launch a process
*/
int execute(char** args){
    builtin_func_t builtin_func = get_builtin(args);

    if(builtin_func != NULL){
        return builtin_func(args);
    }
    return launch(args);
}
/*
    launches a process in child process

    args: array of string arguments for the command
    returns: status (1 success)
*/
int launch(char** args){
    int status;
    int pid;

    pid = fork();
    if ( pid == 0) { // child
        if (execvp(args[0], args) == -1){ //error
            perror("myshell");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    else if (pid > 0) { // parent (caller) wait for completion
        do {
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
    else {
        fprintf(stderr, "Couldn't create child process");
        perror("myshell");
    }

    return 1;
}