#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define N 5

sem_t semA, semB, semC;

void* thread_A(void* arg) {
    int ret;
    for (int i = 0; i < N; i++) {
        ret = sem_wait(&semA);
        if (ret != 0) {
            perror("sem_wait");
            exit(1);
        }
        printf("Thread A: A %d\n", i);
        ret = sem_post(&semB);
        if (ret != 0) {
            perror("sem_post");
            exit(1);
        }
    }
    return NULL;
}

void* thread_B(void* arg) {
    int ret;
    for (int i = 0; i < N; i++) {
        ret = sem_wait(&semB);
        if (ret != 0) {
            perror("sem_wait");
            exit(1);
        }
        printf("Thread B: B %d\n", i);
        ret = sem_post(&semC);
        if (ret != 0) {
            perror("sem_post");
            exit(1);
        }
    }
    return NULL;
}

void* thread_C(void* arg) {
    int ret;
    for (int i = 0; i < N; i++) {
        ret = sem_wait(&semC);
        if (ret != 0) {
            perror("sem_wait");
            exit(1);
        }
        printf("Thread C: C %d\n", i);
        ret = sem_post(&semA);
        if (ret != 0) {
            perror("sem_post");
            exit(1);
        }
    }
    return NULL;
}

int main() {
    pthread_t a, b, c;
    int ret;

    ret = sem_init(&semA, 0, 1);
    if (ret != 0) {
        perror("sem_init");
        exit(1);
    }

    ret = sem_init(&semB, 0, 0);
    if (ret != 0) {
        perror("sem_init");
        exit(1);
    }

    ret = sem_init(&semC, 0, 0);
    if (ret != 0) {
        perror("sem_init");
        exit(1);
    }

    ret = pthread_create(&a, NULL, thread_A, NULL);
    if (ret != 0) {
        perror("pthread_create");
        exit(1);
    }

    ret = pthread_create(&b, NULL, thread_B, NULL);
    if (ret != 0) {
        perror("pthread_create");
        exit(1);
    }

    ret = pthread_create(&c, NULL, thread_C, NULL);
    if (ret != 0) {
        perror("pthread_create");
        exit(1);
    }

    ret = pthread_join(a, NULL);
    if (ret != 0) {
        perror("pthread_join");
        exit(1);
    }

    ret = pthread_join(b, NULL);
    if (ret != 0) {
        perror("pthread_join");
        exit(1);
    }

    ret = pthread_join(c, NULL);
    if (ret != 0) {
        perror("pthread_join");
        exit(1);
    }

    ret = sem_destroy(&semA);
    if (ret != 0) {
        perror("sem_destroy");
        exit(1);
    }

    ret = sem_destroy(&semB);
    if (ret != 0) {
        perror("sem_destroy");
        exit(1);
    }

    ret = sem_destroy(&semC);
    if (ret != 0) {
        perror("sem_destroy");
        exit(1);
    }

    return 0;
}
