//Ananya Dahal
//2408840



#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "lodepng.h"

unsigned char *image, *output_image;
unsigned width, height;

struct ThreadData {
    int start_row;
    int end_row;
};

void apply_blur(int x, int y) {
    int sumR = 0, sumG = 0, sumB = 0, sumA = 0, count = 0;
    
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                int index = (ny * width + nx) * 4;
                sumR += image[index];
                sumG += image[index + 1];
                sumB += image[index + 2];
                sumA += image[index + 3];
                count++;
            }
        }
    }

    int idx = (y * width + x) * 4;
    output_image[idx] = sumR / count;
    output_image[idx + 1] = sumG / count;
    output_image[idx + 2] = sumB / count;
    output_image[idx + 3] = sumA / count;  
}

void *blur_section(void *arg) {      
    struct ThreadData *data = (struct ThreadData *)arg;

    for (int y = data->start_row; y < data->end_row; y++) {
        for (int x = 0; x < width; x++) {
            apply_blur(x, y);
        }
    }
    return NULL;
}

int main() {
    unsigned error;
    int num_threads;

    error = lodepng_decode32_file(&image, &width, &height, "bird.png");
    if (error) {
        printf("Error loading image! %u: %s\n", error, lodepng_error_text(error));
        return 1;
    }
    printf("Image loaded. Dimensions: Width = %d, Height = %d\n", width, height);

    output_image = (unsigned char *)malloc(width * height * 4 * sizeof(unsigned char));
    if (!output_image) {
        printf("Memory allocation failed!\n");
        free(image);
        return 1;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads <= 0) {
        printf("Invalid number of threads!\n");
        free(image);
        free(output_image);
        return 1;
    }

    pthread_t threads[num_threads];
    struct ThreadData thread_data[num_threads];

    int rows_per_thread = height / num_threads;
    int remaining_rows = height % num_threads;

    int start_row = 0;
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].start_row = start_row;
        thread_data[i].end_row = start_row + rows_per_thread + (i < remaining_rows ? 1 : 0);
        start_row = thread_data[i].end_row;

        pthread_create(&threads[i], NULL, blur_section, &thread_data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    error = lodepng_encode32_file("outputbird.png", output_image, width, height);
    if (!error) {
        printf("Blurred image saved as outputbird.png\n");
    } else {
        printf("Error encoding image: %s\n", lodepng_error_text(error));
    }

    free(image);
    free(output_image);

    return 0;
}
