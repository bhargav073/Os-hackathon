#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H
#include "rw_lock.h"
typedef struct {
    char filename[100];
    ReadWriteLock lock;
} FileManager;
void init_file_manager(FileManager *fm, const char *filename);
void read_file(FileManager *fm, const char *thread_name);
void write_file(FileManager *fm, const char *thread_name, const char *data);
#endif
