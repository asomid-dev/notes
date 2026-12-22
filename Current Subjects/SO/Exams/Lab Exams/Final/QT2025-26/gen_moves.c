#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>

void Usage(){
    char *msg = "Usage: ./gen_moves N file_dest [<N> % 3 == 0]\n";
    write(2, msg, strlen(msg));
    exit(EXIT_FAILURE);
}

void error_y_exit(char* msg){
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]){
    if (argc != 3){
        Usage();
    }
    int N = atoi(argv[1]);
    if (N % 3 != 0){
        Usage();
    }

    int pipefd[2];
    if(pipe(pipefd) == -1){
        error_y_exit("pipe");
    }


    int N_child = N/3;
    char moves[] = {'R', 'P', 'S'};

    for (int i = 0; i < 3; i++){
        int pid = fork();
        if (pid == -1){
            error_y_exit("fork");
        }
        if (pid == 0){
            close(pipefd[0]);

            for(int j = 0; j < N_child; j++){
                if (write(pipefd[1], &moves[j], sizeof(char)) == -1){
                    error_y_exit("write");
                }
            }

            close(pipefd[1]);
            exit(EXIT_SUCCESS);
        }
    }

    close(pipefd[1]);

    int fd = open(argv[2], O_CREAT | O_TRUNC | O_WRONLY, S_IRUSR | S_IWUSR);
    if (fd == -1){
        error_y_exit("open");
    }

    int *size_moves = malloc(N * sizeof(int));
    if (size_moves == NULL){
        error_y_exit("malloc");
    }

    char c;
    for (int i = 0; i < N; i++){
        int n_read = read(pipefd[0], &c, sizeof(char));
        if (n_read == -1){
            error_y_exit("read");
        }

        if (c == 'R'){
            size_moves[i] = 1;
        } else if(c == 'P'){
            size_moves[i] = 2;
        } else if(c == 'S'){
            size_moves[i] = 3;
        }
    }
    if (write(fd, size_moves, sizeof(size_moves)) == -1){
        error_y_exit("write");
    }

    close(pipefd[0]);
    free(size_moves);

    for (int i = 0; i < 3; i++){
        if (waitpid(-1, NULL, 0) == -1){
            error_y_exit("waitpid");
        }
    }

    return 0;
}
