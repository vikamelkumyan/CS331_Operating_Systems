#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <semaphore.h>


#define P 3
#define C 3
#define BUFFER_SIZE 8
#define K 5
int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;
sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t buffer_mutex;


void* produce(void* arg){
	int ret;
        for (int k = 0; k < K; k++) {
                ret = sem_wait(&empty_slots);
                if (ret != 0){
                        perror("sem_wait");
                        exit(1);
                }
                ret = pthread_mutex_lock(&buffer_mutex);
                if (ret != 0){
                        perror("pthread_mutex_lock");
                        exit(1);
                }

                buffer[in_pos] = k;
                printf("Produced %d at slot %d\n", k, in_pos);
                in_pos = (in_pos + 1) % BUFFER_SIZE;

                ret = pthread_mutex_unlock(&buffer_mutex);
                if (ret != 0){
                        perror("pthread_mutex_unlock");
                        exit(1);
                }

                ret = sem_post(&full_slots);
                if (ret != 0){
                        perror("sem_post");
                        exit(1);
                }
        }

        return NULL;

}



void* consume(void* arg){
        int ret;
        for (int k = 0; k < K; k++) {
                ret = sem_wait(&full_slots);
                if (ret != 0){
                        perror("sem_wait");
                        exit(1);
                }
                ret = pthread_mutex_lock(&buffer_mutex);
                if (ret != 0){
                        perror("pthread_mutex_lock");
                        exit(1);
                }

                int item = buffer[out_pos];
                printf("Consumed %d from slot %d\n", item, out_pos);
                out_pos = (out_pos + 1) % BUFFER_SIZE;
                ret = pthread_mutex_unlock(&buffer_mutex);
                if (ret != 0){
                        perror("pthread_mutex_unlock");
                        exit(1);
                }

                ret = sem_post(&empty_slots);
                if (ret != 0){
                        perror("sem_post");
                        exit(1);
                }
        }

	return NULL;

}

int main(){
	pthread_t producers[P], consumers[C];
	int ret, i;

	ret = sem_init(&empty_slots, 0, BUFFER_SIZE);
	if (ret != 0){
		perror("sem_init");
		exit(1);
	}

        ret = sem_init(&full_slots, 0, 0);
        if (ret != 0){ 
                perror("sem_init");
                exit(1);
        }
	ret = pthread_mutex_init(&buffer_mutex, NULL);
	if (ret != 0) {
        	perror("pthread_mutex_init");
        	exit(1);
	}
	for (i = 0; i < P; i++){
		ret = pthread_create(&producers[i], NULL, produce, NULL);
		if (ret != 0){
			perror("pthread_create");
			exit(1);
		}
	}

        for (i = 0; i < C; i++){ 
                ret = pthread_create(&consumers[i], NULL, consume, NULL);
                if (ret != 0){
                        perror("pthread_create");
                        exit(1);
                }
        }

        for (i = 0; i < P; i++){
                ret = pthread_join(producers[i], NULL);
                if (ret != 0){
                        perror("pthread_join");
                        exit(1);
                }
        }

        for (i = 0; i < C; i++){
                ret = pthread_join(consumers[i], NULL);
                if (ret != 0){
                        perror("pthread_join");
                        exit(1);
                }
        }

        ret = sem_destroy(&empty_slots);
        if (ret != 0){
                perror("sem_destroy");
                exit(1);
        }

        ret = sem_destroy(&full_slots);
        if (ret != 0){
                perror("sem_destroy");
                exit(1);
        }

        ret = pthread_mutex_destroy(&buffer_mutex);
        if (ret != 0){
                perror("pthread_mutex_destroy");
                exit(1);
        }

        printf("All %d items produced and consumed.\n", P * K);
        return 0;


}
