#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>    
#include <sys/types.h>
#include <sys/wait.h>  

int main(void)
{
    int fd[2];

    //приклад двох команд які виконуються
    char *cmd1[] = {"ls", "-l", NULL};
    char *cmd2[] = {"grep", "\\.c$", NULL};
    printf("Виконання конвеєру ls -l | grep .c\n");

    pipe(fd);
    
    pid_t pid1 = fork();
    if (pid1 == 0) {
        dup2(fd[1], STDOUT_FILENO);

        close(fd[0]);
        close(fd[1]);
        execvp(cmd1[0], cmd1);
        exit(1);
    }
    
    pid_t pid2 = fork();

    if (pid2 == 0) {
        dup2(fd[0], STDIN_FILENO);

        close(fd[0]);
        close(fd[1]);
        
        execvp(cmd2[0], cmd2);
        exit(1);
    }

    close(fd[0]);
    close(fd[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    return 0;
}

