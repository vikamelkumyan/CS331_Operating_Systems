#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DEPOSITORS 4
#define WITHDRAWERS 4
#define ITER_SHORT 1000000
#define ITER_LONG 1000

long long balance = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;
int use_spin;
int long_cs;
int iterations;

void lock(void) {
    if (use_spin) {
        if (pthread_spin_lock(&spinlock) != 0) {
            perror("pthread_spin_lock");
            exit(1);
        }
    } else {
        if (pthread_mutex_lock(&mutex) != 0) {
            perror("pthread_mutex_lock");
            exit(1);
        }
    }
}

void unlock(void) {
    if (use_spin) {
        if (pthread_spin_unlock(&spinlock) != 0) {
            perror("pthread_spin_unlock");
            exit(1);
        }
    } else {
        if (pthread_mutex_unlock(&mutex) != 0) {
            perror("pthread_mutex_unlock");
            exit(1);
        }
    }
}

void* deposit(void* arg) {
    for (int i = 0; i < iterations; i++) {
        lock();
        balance++;
        if (long_cs) {
            if (usleep(100) != 0) {
                perror("usleep");
                exit(1);
            }
        }
        unlock();
    }
    return NULL;
}

void* withdraw(void* arg) {
    for (int i = 0; i < iterations; i++) {
        lock();
        balance--;
        if (long_cs) {
            if (usleep(100) != 0) {
                perror("usleep");
                exit(1);
            }
        }
        unlock();
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s mutex|spin short|long\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "mutex") == 0) {
        use_spin = 0;
    } else if (strcmp(argv[1], "spin") == 0) {
        use_spin = 1;
    } else {
        printf("Unknown lock: %s\n", argv[1]);
        return 1;
    }

    if (strcmp(argv[2], "short") == 0) {
        long_cs = 0;
        iterations = ITER_SHORT;
    } else if (strcmp(argv[2], "long") == 0) {
        long_cs = 1;
        iterations = ITER_LONG;
    } else {
        printf("Unknown section: %s\n", argv[2]);
        return 1;
    }

    int ret;
    pthread_t depositors[DEPOSITORS];
    pthread_t withdrawers[WITHDRAWERS];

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

    for (int i = 0; i < DEPOSITORS; i++) {
        ret = pthread_create(&depositors[i], NULL, deposit, NULL);
        if (ret != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    for (int i = 0; i < WITHDRAWERS; i++) {
        ret = pthread_create(&withdrawers[i], NULL, withdraw, NULL);
        if (ret != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    for (int i = 0; i < DEPOSITORS; i++) {
        ret = pthread_join(depositors[i], NULL);
        if (ret != 0) {
            perror("pthread_join");
            exit(1);
        }
    }

    for (int i = 0; i < WITHDRAWERS; i++) {
        ret = pthread_join(withdrawers[i], NULL);
        if (ret != 0) {
            perror("pthread_join");
            exit(1);
        }
    }

    printf("Lock: %s, critical section: %s\n", argv[1], argv[2]);
    printf("Final balance: %lld\n", balance);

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
