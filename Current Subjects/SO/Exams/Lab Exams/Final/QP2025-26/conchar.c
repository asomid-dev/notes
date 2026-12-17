#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

int fd_file = -1;
off_t file_size = 0;
char target_char = '\0';
int num_threads = 0;

long global_count = 0;
pthread_mutex_t count_mutex;

void Usage(){
    char buf[] = "./conchar <NUM> <FILE> <C> (1 < NUM < 5)\n";
    write(2, buf, strlen(buf));
    exit(EXIT_FAILURE);
}

void error_y_exit(char* msg){
    perror(msg);
    exit(EXIT_FAILURE);
}

void *count_in_fragment(void *arg){
    int *order_ptr = (int *)arg;
    int order = *order_ptr;
    free(order_ptr);

    off_t base = file_size / num_threads;
    off_t remainder = file_size % num_threads;
    off_t start = (off_t)order * base + (order < remainder ? (off_t)order : remainder);
    off_t len = base + (order < remainder ? 1 : 0);
    off_t end = start + len;

    char buf[4096];
    long local_count = 0;
    off_t offset = start;

    while (offset < end){
        size_t to_read = (size_t)(end - offset);
        if (to_read > sizeof(buf)){
            to_read = sizeof(buf);
        }
        int n_read = pread(fd_file, buf, to_read, offset);
        if (n_read < 0){
            if (errno == EINTR){
                continue;
            }
            error_y_exit("pread");
        } else if(n_read == 0){
            break;
        }

        for (int i = 0; i < n_read; i++){
            if (buf[i] == target_char){
                local_count++;
            }
        }

        offset += n_read;
    }

    if (pthread_mutex_lock(&count_mutex) != 0){
        error_y_exit("pthread_mutex_lock");
    }
    global_count += local_count;
    if (pthread_mutex_unlock(&count_mutex) != 0){
        error_y_exit("pthread_mutex_unlock");
    }

    return NULL;


}

int main(int argc, char* argv[]){
    if (argc != 4){
        Usage();
    }

    num_threads = atoi(argv[1]);
    if (num_threads > 4 || num_threads < 2){
        Usage();
    }

    char *file_name = argv[2];
    if (argv[3][0] == '\0' || argv[3][1] != '\0'){
        Usage();
    }
    target_char = argv[3][0];
    if ((fd_file = open(file_name, O_RDONLY)) == -1){
        error_y_exit("open");
    }

    struct stat st;
    if (fstat(fd_file, &st) == -1){
        error_y_exit("fstat");
    }
    file_size = st.st_size;

    if (pthread_mutex_init(&count_mutex, NULL) != 0){
        error_y_exit("pthread_mutex_init");
    }

    pthread_t *threads = malloc(num_threads * sizeof(pthread_t));
    if (threads == NULL){
        error_y_exit("malloc");
    }
    for (int i = 0; i < num_threads; i++){
        int* order_arg = malloc(sizeof(int));
        if (order_arg == NULL){
            error_y_exit("malloc");
        }
        *order_arg = i;

        if(pthread_create(&threads[i], NULL, count_in_fragment, order_arg) != 0){
            free(order_arg);
            error_y_exit("pthread_create");
        }
    }

    for (int i = 0; i < num_threads; i++){
        if (pthread_join(threads[i], NULL) != 0){
            error_y_exit("pthread_join");
        }
    }

    char buf[80];
    sprintf(buf, "El carácter '%c' aparece %ld veces en el fichero %s\n", target_char, global_count, file_name);
    write(1, buf, strlen(buf));

    free(threads);
    pthread_mutex_destroy(&count_mutex);
    close(fd_file);

    return 0;
}
