// Q1 EE3410 Algorithms final exam
// u111061220, 林進成
// 2025/06/02

#include <stdio.h>
#include <stdlib.h>

#define N 100

void FindPrime(int n);

int *Prime;
int NumOfPrime;

int main(void)
{
    int i;

    Prime = (int*)malloc((N + 1) * sizeof(int));
    if (Prime == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    FindPrime(N);

    for (i = 0; i < NumOfPrime; i++) {
        printf("%d\n", Prime[i]);
    }
    printf("Number of primes in %d = %d\n", N, NumOfPrime);

    free(Prime);

    return 0;
}

void FindPrime(int n)
{
    int i, j;
    int *isComposite;

    NumOfPrime = 0;
    if (n < 2) return;

    isComposite = (int*)calloc(n + 1, sizeof(int));
    if (isComposite == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    for (i = 2; i <= n / i; i++) {
        if (isComposite[i] == 0) {
            for (j = i * i; j <= n; j += i) {
                isComposite[j] = 1;
            }
        }
    }

    for (i = 2; i <= n; i++) {
        if (isComposite[i] == 0) {
            Prime[NumOfPrime] = i;
            NumOfPrime++;
        }
    }

    free(isComposite);
}
