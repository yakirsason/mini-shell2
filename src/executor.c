#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "executor.h"

void execute_command(char **args)
{   
    if(args[0]==NULL){
        return;
    }
    if(is_builtin(args)){
        run_builtin(args);
        return;
    }
    
    int background=0;
    int last=0;
    while(args[last]!=NULL)
        last++;
    if(last>0&&strcmp(args[last-1],"&")==0){
        background=1;
        args[last-1]=NULL;
    }

    pid_t pid=fork();
    if(pid==0)
    {
        execvp(args[0],args);
        perror("execvp failed");
        exit(1);
    }
    else
    {
        if(!background)
        {
            waitpid(pid,NULL,0);
        }
        else{
            printf("[running in background] pid=%d\n",pid);
        }
       
    }
}
int is_builtin(char **args)
{
    if(args[0]==NULL)
        return 1;
    
    if(strcmp(args[0],"cd")==0)
        return 1;

    if(strcmp(args[0],"help")==0)
        return 1;

    if(strcmp(args[0],"clear")==0)
        return 1;

    return 0;
}

void run_builtin(char **args){
    if(strcmp(args[0],"cd")==0){
        if(args[1]==NULL){
            printf("cd:missing argument\n");
        }
        else{
            if(chdir(args[1])!=0)
                perror("cd failed");
        }
        return;
    }
    
    if(strcmp(args[0],"help")==0)
    {
        printf("Built-in commands\n");
        printf("  cd <dir>   -Change directory\n");
        printf("  clear       - Clear screen\n");
        printf("  help        - Show this message\n");
        printf("  exit        - Exit the shell\n");
        return;
    }
    if(strcmp(args[0],"clear")==0)
    {
        printf("\033[H\033[J");//033 הוא תו מיוחד שלא מודפס על המסך אלא אומר לתרמינל לבצע פעולה מיוחדת 
        return;
    }

    if(strcmp(args[0],"exit")==0){
        exit(0);
    }
}

