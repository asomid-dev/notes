#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

int win(int a, int b){
    if (a == b) {
        return 0;
    }

    if ((a == 1 && b == 2) ||
        (a == 2 && b == 3) ||
        (a == 3 && b == 1)) {
        return 2;
    }
    return 1;
}

void Usage(){
    char *msg = "Usage: ./rps NRounds movements pipe_name [<N> > 0]\n";
    write(2, msg, strlen(msg));
    exit(EXIT_FAILURE);
}

void error_y_exit(char* msg){
    perror(msg);
    exit(EXIT_FAILURE);
}

int NRounds;
int pids[2];
volatile int lastsig = 0;

void handler_child(int s){
    lastsig = s;
}

void set_handler(){
    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sa.sa_handler = &handler_child;

    if (sigaction(SIGINT, &sa, NULL) == -1 ||
        sigaction(SIGUSR1, &sa, NULL) == -1 ||
        sigaction(SIGUSR2, &sa, NULL) == -1){
        error_y_exit("sigaction");
    }
}

int read_move(int fd_moves, int num_ints){
    int pos = rand() % num_ints;
    if (lseek(fd_moves, pos * sizeof(int), SEEK_SET) == -1){
        error_y_exit("lseek");
    }

    int move = 0;
    int n_read = read(fd_moves, &move, sizeof(int));
    if (n_read == -1){
        error_y_exit("read");
    }
    return move;
}

void child1(int fd_moves, int num_ints, char* pipe_name){
    srand(getpid());
    set_handler();

    int fd_pipe = open(pipe_name, O_WRONLY);
    if (fd_pipe == -1){
        error_y_exit("open");
    }

    int rounds_played = 0;
    int wins = 0;

    while (rounds_played < NRounds){
        int a = read_move(fd_moves, num_ints);

        lastsig = 0;
        if (write(fd_pipe, &a, sizeof(int)) == -1){
            error_y_exit("write");
        }

        while (lastsig == 0){
            pause();
        }

        if (lastsig == SIGUSR1){
            rounds_played++;
        } else if (lastsig == SIGUSR2){
            rounds_played++;
            wins++;
        }
    }

    close(fd_pipe);
    close(fd_moves);
    exit(wins);
}

void child2(int fd_moves, int num_ints, char* pipe_name){
    srand(getpid());
    set_handler();

    int fd_pipe = open(pipe_name, O_RDONLY);
    if (fd_pipe == -1){
        error_y_exit("open");
    }

    int rounds_played = 0;
    int wins = 0;

    while (rounds_played < NRounds){
        int b = read_move(fd_moves, num_ints);
        int a = 0;

        int n_read = read(fd_pipe, &a, sizeof(int));
        if (n_read == -1){
            if (errno == EINTR) continue;
            error_y_exit("read");
        }

        if ((a != 1 && a != 2 && a != 3) || (b != 1 && b != 2 && b != 3)){
            char buf[100];
            sprintf(buf, "Jugada invalida (a=%d, b=%d). Terminando...\n", a, b);
            write(2, buf, strlen(buf));
            kill(pids[0], SIGKILL);
            kill(getpid(), SIGKILL);
        }

        int res = win(a, b);
        if (res == 0){
            kill(pids[0], SIGINT);
        } else if (res == 2){
            rounds_played++;
            wins++;
            kill(pids[0], SIGUSR1);
        } else {
            rounds_played++;
            kill(pids[0], SIGUSR2);
        }
    }

    close(fd_pipe);
    close(fd_moves);
    exit(wins);
}

int main(int argc, char* argv[]){
    if (argc != 4){
        Usage();
    }

    NRounds = atoi(argv[1]);
    if (NRounds < 1){
        Usage();
    }

    char *moves_file = argv[2];
    char *pipe_name = argv[3];

    int fd_moves = open(moves_file, O_RDONLY);
    if (fd_moves == -1){
        error_y_exit("open");
    }

    int mida = lseek(fd_moves, 0, SEEK_END);
    if (mida == -1){
        close(fd_moves);
        error_y_exit("lseek");
    }
    int num_ints = mida / sizeof(int);
    if (num_ints <= 0){
        close(fd_moves);
        error_y_exit("empty file");
    }

    int mk = mkfifo(pipe_name, S_IRUSR | S_IRGRP | S_IWUSR | S_IWGRP | S_IROTH | S_IWOTH);
    if (mk == -1){
        close(fd_moves);
        error_y_exit("mkfifo");
    }

    pids[0] = fork();
    if (pids[0] == -1){
        unlink(pipe_name);
        error_y_exit("fork");
    }
    if (pids[0] == 0){
        child1(fd_moves, num_ints, pipe_name);
    }

    pids[1] = fork();
    if (pids[1] == -1){
        unlink(pipe_name);
        error_y_exit("fork");
    }
    if (pids[1] == 0){
        child2(fd_moves, num_ints, pipe_name);
    }

    close(fd_moves);

    for (int i = 0; i < 2; i++){
        int status;
        int wpid = waitpid(-1, &status, 0);
        if (wpid == -1){
            error_y_exit("waitpid");
        }

        char buf[100];
        if (WIFSIGNALED(status)){
            sprintf(buf, "Hijo: %d , ha muerto por SIGNAL %d\n", wpid, WTERMSIG(status));
        } else if (WIFEXITED(status)){
            sprintf(buf, "Hijo: %d , ha terminado normalmente; rondas ganadas: %d\n", wpid, WEXITSTATUS(status));
        }
        write(1, buf, strlen(buf));
    }

    unlink(pipe_name);
    return 0;
}
