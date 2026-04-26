#ifndef RW_LOCK_H
#define RW_LOCK_H
#include <pthread.h>
typedef struct {
    int readers;
    pthread_mutex_t lock;
    pthread_mutex_t write_lock;
} ReadWriteLock;
void init_rwlock(ReadWriteLock *rw);
void acquire_read(ReadWriteLock *rw);
void release_read(ReadWriteLock *rw);
void acquire_write(ReadWriteLock *rw);
void release_write(ReadWriteLock *rw);
#endif
