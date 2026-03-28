#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 1024
#define NUM_THREADS 4

double a = 2.0;
double x[N], y[N];

typedef struct {
    int start;
    int end;
} ThreadArgs;

void *daxpy(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg;
    for (int i = args->start; i < args->end; i++) {
        y[i] = a * x[i] + y[i];
    }
    return NULL;
}

int main() {
    for (int i = 0; i < N; i++) {
        x[i] = i * 1.0;
        y[i] = i * 2.0;
    }

    pthread_t threads[NUM_THREADS];
    ThreadArgs args[NUM_THREADS];
    int chunk = N / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].start = i * chunk;
        args[i].end = (i + 1) * chunk;
        pthread_create(&threads[i], NULL, daxpy, &args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Daxpy completed!\n");
    printf("y[0] = %f\n", y[0]);
    printf("y[1] = %f\n", y[1]);
    return 0;
}
