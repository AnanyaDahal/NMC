//Ananya Dahal
//2408840



#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct range {
    int* numbers;
    int start;
    int end;
    int prime_count;
};
typedef struct range Data; 

int is_prime(int num) {
    int i;
	if (num < 2) return 0;
    for ( i = 2; i * i <= num; i++) {
        if (num % i == 0){
        	return 0;
		}
    }
    return 1;
}

void* data_slice(void* p) {
    int i;
	Data* data = p;
    for ( i = data->start; i < data->end; i++) {
        if (is_prime(data->numbers[i])) {
            data->prime_count++;
        }
    }
    return NULL;
}

int main() {

    FILE *fptr, *newptr;
    int i, num, count = 0, data_per_file = 0;
  
    int	*all_num = (int *)malloc(sizeof(int));

    for (i = 0; i < 3; i++) {
        char file_name[20];
        
        sprintf(file_name, "PrimeData%d.txt", i + 1);
        printf("Reading data from %s\n", file_name);
        
		fptr = fopen(file_name, "r");
        if (fptr == NULL) {
            printf("Error opening file.\n");
            return 1;
        } else {
        	
            while (fscanf(fptr, "%d", &num) != EOF) {
            	
                all_num = (int*)realloc(all_num, (count + 1) * sizeof(int));
                
                all_num[count++] = num;
                data_per_file++;
            }

            printf("Number of data in file%d = %d\n\n", i+1, data_per_file);
            data_per_file = 0;
            fclose(fptr);
        }
    }

    int num_threads;
    printf("Enter the number of threads:");
    scanf("%d", &num_threads);

    pthread_t *threads = (pthread_t *)malloc(num_threads*sizeof(pthread_t));
    Data *thread_data = (Data *)malloc(num_threads*sizeof(Data));
	
    int elements_per_thread = count / num_threads;
    int remaining_elements = count % num_threads;
    int start_index = 0;
	
    for (i = 0; i < num_threads; i++) {
        int end_index = start_index + elements_per_thread + (i < remaining_elements ? 1 : 0);

        thread_data[i].numbers = all_num;
        thread_data[i].start = start_index;
        thread_data[i].end = end_index;
        thread_data[i].prime_count = 0;
        start_index = end_index;
    }

    for(i=0; i<num_threads; i++){
    	pthread_create(&threads[i], NULL, data_slice, &thread_data[i]);
	}

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_prime_count = 0;
    for (i = 0; i < num_threads; i++) {
        total_prime_count += thread_data[i].prime_count;
    }

    newptr = fopen("PrimeNumbers.txt", "a");
    for (i = 0; i < count; i++) {
        if (is_prime(all_num[i])) {
            fprintf(newptr, "%d\n", all_num[i]);
        }
    }

    fprintf(newptr, "Total number of prime values = %d\n", total_prime_count);
    printf("Total number of prime values = %d\n", total_prime_count);
	printf("Check directory for 'PrimeNumbers.txt' to see output!");
    fclose(newptr);
    free(threads);
    free(thread_data);
    free(all_num);

    return 0;
}
