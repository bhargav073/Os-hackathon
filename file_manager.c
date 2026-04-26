#include <stdio.h>
#include <string.h>
#include "file_manager.h"
#include "logger.h"
void init_file_manager(FileManager *fm, const char *filename) {
    strcpy(fm->filename, filename);
    init_rwlock(&fm->lock);
    FILE *f = fopen(filename, "w");
    fprintf(f, "Initial Data\n");
    fclose(f);
}
void read_file(FileManager *fm, const char *thread_name) {
    acquire_read(&fm->lock);
    char msg[200];
    sprintf(msg, "%s is READING", thread_name);
    log_message(msg);
    FILE *f = fopen(fm->filename, "r");
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), f)) {
        sprintf(msg, "%s read: %s", thread_name, buffer);
        log_message(msg);
    }
    fclose(f);
    release_read(&fm->lock);
}
void write_file(FileManager *fm, const char *thread_name, const char *data) {
    acquire_write(&fm->lock);
    char msg[200];
    sprintf(msg, "%s is WRITING", thread_name);
    log_message(msg);
    FILE *f = fopen(fm->filename, "a");
    fprintf(f, "%s\n", data);
    fclose(f);
    sprintf(msg, "%s wrote: %s", thread_name, data);
    log_message(msg);
    release_write(&fm->lock);
}
