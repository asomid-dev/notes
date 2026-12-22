#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

void Usage(){
    char *msg = "Usage: ./concat dest fuente1 [fuente2 ... fuenteN]\n";
    write(2, msg, strlen(msg));
    exit(EXIT_FAILURE);
}

void error_y_exit(char* msg){
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]){
    if (argc < 3){
        Usage();
    }

    for (int i = 2; i < argc; i++){
        int pid = fork();
        if (pid == -1){
            error_y_exit("fork");
        }

        if (pid == 0){
            int fd = open(argv[1], O_WRONLY | O_APPEND | O_CREAT, S_IRUSR | S_IWUSR);
            if (fd == -1){
                error_y_exit("open");
            }
            if (dup2(fd, STDOUT_FILENO) == -1){
                error_y_exit("dup2");
            }
            close(fd);

            execlp("cat", "cat", argv[i], (char *)0);
            error_y_exit("execlp");
        }

        if (waitpid(-1, NULL, 0) == -1){
            error_y_exit("waitpid");
        }
    }
}
