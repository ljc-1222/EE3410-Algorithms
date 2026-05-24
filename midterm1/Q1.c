// Q1 EE3410 Algorithms midterm exam 1
// u111061220, 林進成
// 2025/04/07

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int N;
double Z;
double *A;
double Pre;

// find predecessor of z in array A
double Predecessor(double *A, int low, int high, double z);
void readInput(void);                   // read all inputs

int main(void)
{
    readInput();

    Z = 97;

    for (int i = 0; i < N; i++) {
        printf ("%lf\n", A[i]);
    }

    Pre = Predecessor(A, 0, N - 1, Z);

    printf("Pre = %lf\n", Pre);

    return 0;
}

// find predecessor of z in array A
double Predecessor(double *A, int low, int high, double z)
{
    int mid;

    if (low > high) {
        if (high >= 0) return A[high];
        return A[0];
    }

    mid = (low + high) / 2;

    if (A[mid] == z) {
        while (mid >= 0 && A[mid] == z) mid--;
        if (mid >= 0) return A[mid];
        return A[0];
    }

    else if (A[mid] > z) return Predecessor(A, low, mid - 1, z);
    else return Predecessor(A, mid + 1, high, z);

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
