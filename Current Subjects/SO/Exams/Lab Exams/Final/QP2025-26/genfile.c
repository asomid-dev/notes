#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>

void Usage(){
    char buf[] = "Usage: ./genfile <file_name>\n";
    write(2, buf, strlen(buf));
    exit(EXIT_FAILURE);
}

void error_y_exit(char* msg){
    perror(msg);
    exit(EXIT_FAILURE);
}

int write_all(int fd, void* buf, int count){
    int total = 0;
    char* p = (char *)buf;
    while (total < count){
        int aux;
        if ((aux = write(fd, p + total, count - total)) == -1){
            return -1;
        }
        total += aux;
    }
    return total;
}

void child1(int pipefd[2]){
    close(pipefd[0]);

    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGPIPE, &sa, NULL) == -1){
        error_y_exit("sigaction");
    }

    srand(getpid());

    while(1){
        int val = rand() % 26 + 97;
        if (write_all(pipefd[1], &val, sizeof(val)) == -1){
            if (errno == EPIPE){
                close(pipefd[1]);
                exit(11);
            }
            error_y_exit("write");
        }
    }
}

void child2(int pipefd[2]){
    close(pipefd[1]);

    int fd_ff = open("ff", O_WRONLY);
    if (fd_ff == -1){
        error_y_exit("open");
    }

    alarm(1);

    if(dup2(pipefd[0], STDIN_FILENO) == -1){
        error_y_exit("dup2");
    }
    if(dup2(fd_ff, STDOUT_FILENO) == -1){
        error_y_exit("dup2");
    }

    close(pipefd[0]);
    close(fd_ff);

    execlp("./catbuf", "catbuf", "5", (char *)NULL);
    error_y_exit("execl");
}

void child3(int pipefd[2], char* fname){
    close(pipefd[0]);
        close(pipefd[1]);

        int fd_ff = open("ff", O_RDONLY);
        if (fd_ff == -1) {
            error_y_exit("open ff read");
        }

        int fd_out = open(fname, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
        if (fd_out == -1) {
            error_y_exit("open output file");
        }

        int val;
        int n_read;
        while ((n_read = read(fd_ff, &val, sizeof(val))) > 0) {
            if (n_read != sizeof(val)) {
                break;
            }
            char c = (char)val;
            if (write_all(fd_out, &c, 1) == -1) {
                error_y_exit("write output file");
            }
        }

        if (n_read == -1) {
            error_y_exit("read ff");
        }

        close(fd_ff);
        close(fd_out);
        exit(33);
}


int main(int argc, char* argv[]){
    if (argc != 2){
        Usage();
    }

    int pipefd[2];
    if (pipe(pipefd) == -1){
        error_y_exit("pipe");
    }
    if (mkfifo("ff", S_IRUSR | S_IWUSR | S_IWGRP | S_IRGRP) == -1 && errno != EEXIST){
        error_y_exit("mkfifo");
    }

    for (int i = 0; i < 3; i++){
        int pid = fork();
        if (pid == 0){
            if (i == 0){
                child1(pipefd);
            } else if(i == 1){
                child2(pipefd);
            } else{
                child3(pipefd, argv[1]);
            }
        }
    }

    close(pipefd[0]);
    close(pipefd[1]);

    for (int i = 0; i < 3; i++) {
        int status;
        int wpid = waitpid(-1, &status, 0);
        if (wpid == -1) {
            error_y_exit("waitpid");
        }
        if (WIFEXITED(status)) {
            printf("proceso %d acabado con exito con código %d\n", wpid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("proceso %d acabado por signal %d\n", wpid, WTERMSIG(status));
        }
    }

    return 0;
}
