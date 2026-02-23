//Ananya Dahal
//2408840



#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int iterations, num_threads;
double pi_sum = 0.0;
pthread_mutex_t lock;

void *calculate_pi(void *arg) {
    int thread_id = *(int *)arg;  
    double local_sum = 0.0; 

    int start = (iterations / num_threads) * thread_id;
    int end = (thread_id == num_threads - 1) ? iterations : (iterations / num_threads) * (thread_id + 1);

    for (int i = start; i < end; i++) {
        local_sum += (i % 2 == 0 ? 1.0 : -1.0) / (2 * i + 1);
    }

    
    pthread_mutex_lock(&lock);
    pi_sum += local_sum;
    pthread_mutex_unlock(&lock);

    free(arg);  
    return NULL;
}

int main() {
    printf("Enter number of iterations: ");
    scanf("%d", &iterations);
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    pthread_t threads[num_threads];
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < num_threads; i++) {
        int *thread_id = malloc(sizeof(int));  
        *thread_id = i;
        pthread_create(&threads[i], NULL, calculate_pi, thread_id);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    double pi = pi_sum * 4.0;
    printf("Approximated Pi value: %.15f\n", pi);

    return 0;
}
