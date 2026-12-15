#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/mman.h>
#include <stdio.h>

void Usage(){
    char buf[] = "Usage: ./catbuf <N> 4 <= N <= 8\n";
    write(2, buf, strlen(buf));
    exit(EXIT_FAILURE);
}

void error_y_exit(char* msg){
    perror(msg);
    exit(EXIT_FAILURE);
}
int main(int argc, char* argv[]){
    if (argc != 2){
        Usage();
    }

    int n = atoi(argv[1]);
    if (n > 8 || n < 4){
        Usage();
    }
    int bytes = n * sizeof(int);
    int *pa = mmap(NULL, bytes, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    if (pa == MAP_FAILED){
        error_y_exit("mmap");
    }

    int n_read;
    while ((n_read = read(0, pa, bytes)) > 0){
        write(1, pa, n_read);
    }
    if (n_read == -1){
        error_y_exit("read");
    }

    munmap(pa, bytes);
    return 0;
}
