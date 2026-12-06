#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define K 3
#define N 10

sem_t printers;
pthread_mutex_t mutex;
int active = 0;
int max_active = 0;

void* print_job(void* arg) {
    int id = *(int*)arg;
    int ret;

    ret = sem_wait(&printers);
    if (ret != 0) {
        perror("sem_wait");
        exit(1);
    }

    ret = pthread_mutex_lock(&mutex);
    if (ret != 0) {
        perror("pthread_mutex_lock");
        exit(1);
    }
    active++;
    if (active > max_active) {
        max_active = active;
    }
    printf("Thread %d is printing... (printers in use: %d)\n", id, active);
    ret = pthread_mutex_unlock(&mutex);
    if (ret != 0) {
        perror("pthread_mutex_unlock");
        exit(1);
    }

    usleep(200000);

    ret = pthread_mutex_lock(&mutex);
    if (ret != 0) {
        perror("pthread_mutex_lock");
        exit(1);
    }
    active--;
    printf("Thread %d finished (printers in use: %d)\n", id, active);
    ret = pthread_mutex_unlock(&mutex);
    if (ret != 0) {
        perror("pthread_mutex_unlock");
        exit(1);
    }

    ret = sem_post(&printers);
    if (ret != 0) {
        perror("sem_post");
        exit(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N];
    int ret;

    ret = sem_init(&printers, 0, K);
    if (ret != 0) {
        perror("sem_init");
        exit(1);
    }

    ret = pthread_mutex_init(&mutex, NULL);
    if (ret != 0) {
        perror("pthread_mutex_init");
        exit(1);
    }

    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;
        ret = pthread_create(&threads[i], NULL, print_job, &ids[i]);
        if (ret != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    for (int i = 0; i < N; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret != 0) {
            perror("pthread_join");
            exit(1);
        }
    }

    printf("Max printers used at the same time: %d (limit %d)\n", max_active, K);

    ret = sem_destroy(&printers);
    if (ret != 0) {
        perror("sem_destroy");
        exit(1);
    }

    ret = pthread_mutex_destroy(&mutex);
    if (ret != 0) {
        perror("pthread_mutex_destroy");
        exit(1);
    }

    return 0;
}
