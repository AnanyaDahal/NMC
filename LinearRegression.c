//Ananya Dahal
//2408840


#include <stdio.h>

int main() {
    FILE *fptr;

    int i, count = 0, totalcount = 0;
    double sumX = 0, sumY = 0, sumX2 = 0, sumXY = 0;

    for (i = 0; i < 4; i++) {
        char file_name[20];

        sprintf(file_name, "datasetLR%d.txt", i + 1);
        printf("Reading data from %s\n", file_name);

        fptr = fopen(file_name, "r");
        if (fptr == NULL) {
            printf("Error opening file: %s\n", file_name);
            return 1;
        }

        int x, y;
        while (fscanf(fptr, "%d, %d", &x, &y) != EOF) {
            sumX += x;
            sumY += y;
            sumX2 += (x * x);
            sumXY += (x * y);
            count++;
        }
        fclose(fptr);

        if (count == 0) {
            printf("No data in the file.\n\n");
        } else {
            printf("The number of data points in %s = %d\n\n", file_name, count);
            totalcount += count;
            count = 0;
        }
    }

    printf("Total number of data points = %d\n\n", totalcount);


    double A = ((sumY * sumX2) - (sumX * sumXY)) / ((totalcount * sumX2) - (sumX * sumX));
    double B = ((totalcount * sumXY) - (sumX * sumY)) / ((totalcount * sumX2) - (sumX * sumX));

    printf("Intercept (A) = %lf\n", A);
    printf("Slope (B) = %lf\n", B);
    printf("The equation for linear regression is: y = %lfx + %lf\n", B, A);


    double X;
    printf("\nEnter the value of x: ");
    while (scanf("%lf", &X) != 1) {
        printf("Invalid input for x! Enter again: ");
        while (getchar() != '\n');  
    }

    double Y = B * X + A;
    printf("The predicted value of Y is: %lf\n", Y);

    return 0;
}
