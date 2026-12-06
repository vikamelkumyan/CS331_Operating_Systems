#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

void* no_lock(void* arg) {
    for (int i = 0; i < M; i++) {
        counter++;
    }
    return NULL;
}

void* with_mutex(void* arg) {
    for (int i = 0; i < M; i++) {
        if (pthread_mutex_lock(&mutex) != 0) {
            perror("pthread_mutex_lock");
            exit(1);
        }
        counter++;
        if (pthread_mutex_unlock(&mutex) != 0) {
            perror("pthread_mutex_unlock");
            exit(1);
        }
    }
    return NULL;
}

void* with_spin(void* arg) {
    for (int i = 0; i < M; i++) {
        if (pthread_spin_lock(&spinlock) != 0) {
            perror("pthread_spin_lock");
            exit(1);
        }
        counter++;
        if (pthread_spin_unlock(&spinlock) != 0) {
            perror("pthread_spin_unlock");
            exit(1);
        }
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s none|mutex|spin\n", argv[0]);
        return 1;
    }

    void* (*func)(void*);
    if (strcmp(argv[1], "none") == 0) {
        func = no_lock;
    } else if (strcmp(argv[1], "mutex") == 0) {
        func = with_mutex;
    } else if (strcmp(argv[1], "spin") == 0) {
        func = with_spin;
    } else {
        printf("Unknown mode: %s\n", argv[1]);
        return 1;
    }

    int ret;
    pthread_t threads[N];

    ret = pthread_mutex_init(&mutex, NULL);
    if (ret != 0) {
        perror("pthread_mutex_init");
        exit(1);
    }

    ret = pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);
    if (ret != 0) {
        perror("pthread_spin_init");
        exit(1);
    }

    for (int i = 0; i < N; i++) {
        ret = pthread_create(&threads[i], NULL, func, NULL);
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

    printf("Mode:     %s\n", argv[1]);
    printf("Expected: %d\n", N * M);
    printf("Actual:   %lld\n", counter);

    ret = pthread_mutex_destroy(&mutex);
    if (ret != 0) {
        perror("pthread_mutex_destroy");
        exit(1);
    }

    ret = pthread_spin_destroy(&spinlock);
    if (ret != 0) {
        perror("pthread_spin_destroy");
        exit(1);
    }

    return 0;
}
