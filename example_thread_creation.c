/*######################################
# File: thread_dependency_loop_input.c
# IT007 Operating System
#
######################################*/
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

double w, v, y, z, ans;

sem_t sem_v, sem_w, sem_c_done, sem_d_done, sem_e_done, sem_f_done;
pthread_mutex_t mutex_ans = PTHREAD_MUTEX_INITIALIZER;

double x1, x2, x3, x4, x5, x6;

void* calculate_a(void* arg) {
	sleep(3); // Simulate delay
    w = x1 * x2;
    sem_post(&sem_w);
    sem_post(&sem_w);
	printf("w = %.2f\n", w);
    return NULL;
}

void* calculate_b(void* arg) {
    v = x3 * x4;
    sem_post(&sem_v);
    sem_post(&sem_v);
	printf("v = %.2f\n", v);
    return NULL;
}

void* calculate_c(void* arg) {
    sem_wait(&sem_v);
    y = v * x5;
    sem_post(&sem_c_done);
	printf("y = %.2f\n", y);
    return NULL;
}

void* calculate_d(void* arg) {
    sem_wait(&sem_v);
    z = v * x6;
    sem_post(&sem_d_done);
	printf("z = %.2f\n", z);
    return NULL;
}

void* calculate_e(void* arg) {
    sem_wait(&sem_w);
    sem_wait(&sem_c_done);
    y = w * y;
    sem_post(&sem_e_done);
	printf("Updated y = %.2f\n", y);
    return NULL;
}

void* calculate_f(void* arg) {
    sem_wait(&sem_w);
    sem_wait(&sem_d_done);
    z = w * z;
    sem_post(&sem_f_done);
	printf("Updated z = %.2f\n", z);
    return NULL;
}

void* calculate_g(void* arg) {
    sem_wait(&sem_e_done);
    sem_wait(&sem_f_done);

    pthread_mutex_lock(&mutex_ans);
    ans = y + z;
    pthread_mutex_unlock(&mutex_ans);
    return NULL;
}


void initialize_semaphores() {
    sem_init(&sem_v, 0, 0);
    sem_init(&sem_w, 0, 0);
    sem_init(&sem_c_done, 0, 0);
    sem_init(&sem_d_done, 0, 0);
    sem_init(&sem_e_done, 0, 0);
    sem_init(&sem_f_done, 0, 0);
}

void destroy_semaphores() {
    sem_destroy(&sem_v);
    sem_destroy(&sem_w);
    sem_destroy(&sem_c_done);
    sem_destroy(&sem_d_done);
    sem_destroy(&sem_e_done);
    sem_destroy(&sem_f_done);
}

int main() {
    const int NUM_LOOPS = 30;
    pthread_t threads[7];
    printf("\nInput:\n");

    int result = scanf("%lf %lf %lf %lf %lf %lf", &x1, &x2, &x3, &x4, &x5, &x6);

    if (result != 6) {
        printf("LỖI: Bạn cần nhập 6 giá trị. Thoát chương trình.\n");
        return -1;
    }

    for (int i = 0; i < NUM_LOOPS; i++) {
        printf("---Test:%d----\n", i + 1);

        if (i > 0) {
            destroy_semaphores();
        }
        initialize_semaphores();

        pthread_create(&threads[0], NULL, calculate_a, NULL);
        pthread_create(&threads[1], NULL, calculate_b, NULL);
        pthread_create(&threads[2], NULL, calculate_c, NULL);
        pthread_create(&threads[3], NULL, calculate_d, NULL);
        pthread_create(&threads[4], NULL, calculate_e, NULL);
        pthread_create(&threads[5], NULL, calculate_f, NULL);
        pthread_create(&threads[6], NULL, calculate_g, NULL);

        for (int j = 0; j < 7; j++) {
            pthread_join(threads[j], NULL);
        }
        printf(" % d: ANS = % .2f\n", i + 1, ans);
        printf("----------------------------------------------------------------------\n");
    }

    destroy_semaphores();
    pthread_mutex_destroy(&mutex_ans);

    return 0;
}