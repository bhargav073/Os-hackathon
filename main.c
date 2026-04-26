#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include "file_manager.h"
FileManager fm;
void *reader(void *arg) {
    char *name = (char *)arg;
    for (int i = 0; i < 3; i++) {
        read_file(&fm, name);
        sleep(1);
    }
    return NULL;
}
void *writer(void *arg) {
    char *name = (char *)arg;
    char data[100];
    for (int i = 0; i < 3; i++) {
        sprintf(data, "Data from %s %d", name, i);
        write_file(&fm, name, data);
        sleep(2);
    }
    return NULL;
}
int main() {
    init_file_manager(&fm, "shared.txt");
    pthread_t threads[5];
    pthread_create(&threads[0], NULL, reader, "Reader-1");
    pthread_create(&threads[1], NULL, reader, "Reader-2");
    pthread_create(&threads[2], NULL, reader, "Reader-3");
    pthread_create(&threads[3], NULL, writer, "Writer-1");
    pthread_create(&threads[4], NULL, writer, "Writer-2");
    for (int i = 0; i < 5; i++) pthread_join(threads[i], NULL);
    printf("Simulation Complete\n");
    return 0;
}
