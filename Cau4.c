#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Bien dung chung
int x = 0;

// Khai bao Mutex
pthread_mutex_t mutex_x = PTHREAD_MUTEX_INITIALIZER;

// Ham cua luong Process A
void* processA(void* arg) {
    while (1) {

        pthread_mutex_lock(&mutex_x);

        x = x + 1;

        if (x == 20) {
            x = 0;
        }
        printf("Process A: x = %d\n", x);

        pthread_mutex_unlock(&mutex_x);

        usleep(10);
    }
    return NULL;
}

// Ham cua luong Process B
void* processB(void* arg) {
    while (1) {

        pthread_mutex_lock(&mutex_x);

        x = x + 1;

        if (x == 20) {
            x = 0;
        }
        printf("Process B: x = %d\n", x);

        pthread_mutex_unlock(&mutex_x);

        usleep(10);
    }
    return NULL;
}

int main() {
    pthread_t threadA, threadB;

    printf("--- BAI TAP 4: DONG BO HOA BANG MUTEX (2 HAM RIENG) ---\n");
    printf("Nhan Ctrl+C de ket thuc.\n\n");

    if (pthread_create(&threadA, NULL, processA, NULL) != 0) {
        perror("Lỗi tạo Thread A");
        return 1;
    }

    if (pthread_create(&threadB, NULL, processB, NULL) != 0) {
        perror("Lỗi tạo Thread B");
        return 1;
    }

    pthread_join(threadA, NULL);
    pthread_join(threadB, NULL);

    pthread_mutex_destroy(&mutex_x);

    return 0;
}