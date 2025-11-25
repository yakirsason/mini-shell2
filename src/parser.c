#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

#define MAX_TOKENS 64

char **parse_input(char*input)
{
    char **args=malloc(sizeof(char*)*MAX_TOKENS);
    int index=0;

    char *token=strtok(input," ");

    while(token!=NULL)
    {
        args[index++]=strdup(token);
        token=strtok(NULL," ");
    }
    args[index]=NULL;
    return args;
    
}

void free_args(char**args)
{
    for(int i=0;args[i]!=NULL;i++)
    {
        free(args[i]);
    }
    free(args);
}