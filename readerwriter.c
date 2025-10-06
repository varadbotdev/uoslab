#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

sem_t wrt, mutex;
int readcount = 0;

void* reader(void* arg) {
    sem_wait(&mutex);
    readcount++;
    if (readcount == 1) sem_wait(&wrt);
    sem_post(&mutex);
    printf("Reading\n");
    sem_wait(&mutex);
    readcount--;
    if (readcount == 0) sem_post(&wrt);
    sem_post(&mutex);
    return NULL;
}

void* writer(void* arg) {
    sem_wait(&wrt);
    printf("Writing\n");
    sem_post(&wrt);
    return NULL;
}

int main() {
    sem_init(&wrt, 0, 1);
    sem_init(&mutex, 0, 1);
    pthread_t r, w;
    pthread_create(&r, NULL, reader, NULL);
    pthread_create(&w, NULL, writer, NULL);
    pthread_join(r, NULL);
    pthread_join(w, NULL);
    return 0;
}