// Q4 EE3410 Algorithms midterm exam 1
// u111061220, 林進成
// 2025/04/07

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int N;
double *A;
int Low, High;

// find D3(A)
double D3(double *A, int N, int *low, int *high);
void readInput(void);                   // read all inputs
double MaxSubArrayBest(double *A, int N, int *low, int *high);

int main(void)
{
    readInput();
    printf("Low: %d, High: %d, Sum: %lf\n", Low + 1, High + 1, D3(A, N, &Low, &High));
}

// find D3(A)
double D3(double *A, int N, int *low, int *high)
{
    int i;
    
    for (i = 0; i < N; i++) {
        A[i] = A[i] * A[i] * A[i];
    }

    return MaxSubArrayBest(A, N, low, high);

}

void readInput(void)
{
    // allocate memory for word buffer
    int i;                                      // loop index
    
    scanf("%d", &N);                            // read input size
    printf("N = %d\n", N);
    A = (double *)malloc(N * sizeof(double));

    for (i = 0; i < N; i++) {
        scanf("%lf", &A[i]);              
    } 
}     

double MaxSubArrayBest(double *A, int n, int *low, int *high)
{
    int i;                        // loop index
    double max, sum;              // maximum earning and sum
    int templow;                  // temporary low index
                 
    max = 0;                      // initialize maximum earning
    sum = 0;                      // initialize sum
    templow = 1;                  // initialize temporary low index

    for (i = 0; i < n; i++) {     // loop through the array
        sum = sum + A[i];         // add the A[i] to sum

        if (sum > max) {          // if sum is greater than max
            max = sum;            // update max
            *low = templow - 1;   // update low index  
            *high = i;            // update high index
        }

        if (sum < 0) {            // if sum is less than 0
            sum = 0;              // reset sum
            templow = i + 1;      // update low index
        }
    }
    return max;                 
}
