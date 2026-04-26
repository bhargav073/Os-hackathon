#include "rw_lock.h"
void init_rwlock(ReadWriteLock *rw) {
    rw->readers = 0;
    pthread_mutex_init(&rw->lock, NULL);
    pthread_mutex_init(&rw->write_lock, NULL);
}
void acquire_read(ReadWriteLock *rw) {
    pthread_mutex_lock(&rw->lock);
    rw->readers++;
    if (rw->readers == 1) pthread_mutex_lock(&rw->write_lock);
    pthread_mutex_unlock(&rw->lock);
}
void release_read(ReadWriteLock *rw) {
    pthread_mutex_lock(&rw->lock);
    rw->readers--;
    if (rw->readers == 0) pthread_mutex_unlock(&rw->write_lock);
    pthread_mutex_unlock(&rw->lock);
}
void acquire_write(ReadWriteLock *rw) { pthread_mutex_lock(&rw->write_lock); }
void release_write(ReadWriteLock *rw) { pthread_mutex_unlock(&rw->write_lock); }
