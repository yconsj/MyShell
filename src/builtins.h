/*
    Builtin commands for the shell
*/

typedef int (*builtin_func_t)(char **);
typedef struct{
    const char *name;
    builtin_func_t func;
} builtin_entry_t;

builtin_func_t get_builtin(char** args);

int sh_cd(char** args);
int sh_help(char** args);