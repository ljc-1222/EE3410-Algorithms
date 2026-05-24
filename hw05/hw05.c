// EE3410 HW05 Trading Stock
// 111061220, 林進成
// 2025/03/31

#include <stdio.h>    // standard I/O
#include <stdlib.h>   // standard library
#include <string.h>   // string functions
#include <sys/time.h> // for gettimeofday()

typedef struct sSTKprice {
    int year, month, day;
    double price, change;
} STKprice;

int N;                // input size
STKprice *A;          // array to be sorted
const int R = 1000;   // number of repetitions

int Low, High;        // buy and sell date
double Earning;       // maximum earning
void readInput(void); // read all inputs
double GetTime(void); // get local time in seconds

// Brute-force approach
double MaxSubArrayBF(STKprice *A, int N, int *low, int *high);

// Divide and Conquer
double MaxSubArray(STKprice *A, int begin, int end, int *low, int *high);

// Cross boundary case
double MaxSubArrayXB(STKprice *A, int begin, int mid, int end,
                     int *low, int *high);

// Improved brute-force approach
double MaxSubArrayImproved(STKprice *A, int N, int *low, int *high);

// Best approach
double MaxSubArrayBest(STKprice *A, int N, int *low, int *high);

int main(void)
{
    int i;                    // loop index
    double t;                 // for CPU time tracking

    readInput();              // read input to data array

    printf("N = %d\n", N);    // print input size

    // Brute-force approach
    t = GetTime();            // initialize time counter

    for (i = 0; i < R; i++) { // repeat R times
        // find max subarray
        Earning = MaxSubArrayBF(A, N, &Low, &High);
    }

    printf("Brute-force approach: CPU time %g s\n",
            (GetTime() - t) / R);
    printf("  Buy:     %d/%d/%d at %lf\n",
            A[Low].year, A[Low].month, A[Low].day, A[Low].price);
    printf("  Sell:    %d/%d/%d at %lf\n",
            A[High].year, A[High].month, A[High].day, A[High].price);
    printf("  Earning: %lf per share.\n\n", Earning);

    // Divide and Conquer
    t = GetTime();            // initialize time counter

    for (i = 0; i < R; i++) { // repeat R times
        // find max subarray
        Earning = MaxSubArray(A, 0, N - 1, &Low, &High);
    }

    printf("Divide and Conquer: CPU time %g s\n",
            (GetTime() - t) / R);
    printf("  Buy:     %d/%d/%d at %lf\n",
            A[Low].year, A[Low].month, A[Low].day, A[Low].price);
    printf("  Sell:    %d/%d/%d at %lf\n",
            A[High].year, A[High].month, A[High].day, A[High].price);
    printf("  Earning: %lf per share.\n\n", Earning);

    // Improved brute-force approach
    t = GetTime();            // initialize time counter

    for (i = 0; i < R; i++) { // repeat R times
        // find max subarray
        Earning = MaxSubArrayImproved(A, N, &Low, &High);
    }

    printf("Improved brute-force approach: CPU time %g s\n",
            (GetTime() - t) / R);
    printf("  Buy:     %d/%d/%d at %lf\n",
            A[Low].year, A[Low].month, A[Low].day, A[Low].price);
    printf("  Sell:    %d/%d/%d at %lf\n",
            A[High].year, A[High].month, A[High].day, A[High].price);
    printf("  Earning: %lf per share.\n\n", Earning);

    // Best Algorithm
    t = GetTime();            // initialize time counter

    for (i = 0; i < R; i++) { // repeat R times
        // find max subarray
        Earning = MaxSubArrayBest(A, N, &Low, &High);
    }

    printf("Best Algorithm: CPU time %g s\n",
            (GetTime() - t) / R);
    printf("  Buy:     %d/%d/%d at %lf\n",
            A[Low].year, A[Low].month, A[Low].day, A[Low].price);
    printf("  Sell:    %d/%d/%d at %lf\n",
            A[High].year, A[High].month, A[High].day, A[High].price);
    printf("  Earning: %lf per share.\n\n", Earning);

    free(A);                  // free memory for A

    return 0;
}

void readInput(void)
{
    int i;                                        // loop index

    scanf("%d", &N);                              // read input size

    A = (STKprice *)malloc(N * sizeof(STKprice)); // allocate memory for A

    for (i = 0; i < N; i++) {                     // read all inputs

        scanf("%d %d %d %lf", &A[i].year, &A[i].month, &A[i].day, &A[i].price);

        if (i == 0) {
            A[i].change = 0; // No change for the first element
        }
        else {
            A[i].change = A[i].price - A[i - 1].price;
        }
    }
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time

    gettimeofday(&tv, NULL);              // get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds
}

double MaxSubArrayBF(STKprice *A, int n, int *low, int *high)
{
    int i, j, k;                       // loop indices
    double max, sum;                   // maximum earning and sum

    max = 0;                           // initialize maximum earning
    *low = 0;                          // initialize buy date
    *high = n - 1;                     // initialize sell date

    // Try all possible ranges: A[j:k].change
    for (j = 0; j < n; j++) {
        for (k = j; k < n; k++) {
            sum = 0;
            for (i = j; i <= k; i++) { // Summation for A[j:k].change
                sum = sum + A[i].change;
            }
            if (sum > max) {           // Record the maximum value and range
                max = sum;
                *low = j - 1;
                *high = k;
            }
        }
    }
    return max;
}

double MaxSubArray(STKprice *A, int begin, int end, int *low, int *high)
{
    // indices of the middle, left, right, and cross boundary
    int mid, llow, lhigh, rlow, rhigh, xlow, xhigh;

    // sum of left, right, and cross boundary
    double lsum, rsum, xsum;

    // termination condition
    if (begin == end) {
        *low = begin;
        *high = end;
        return A[begin].change;
    }

    mid = (begin + end) / 2;                                 // middle index
    lsum = MaxSubArray(A, begin, mid, &llow, &lhigh);        // left region
    rsum = MaxSubArray(A, mid + 1, end, &rlow, &rhigh);      // right region
    xsum = MaxSubArrayXB(A, begin, mid, end, &xlow, &xhigh); // cross boundary

    // lsum is the largest
    if (lsum >= rsum && lsum >= xsum) {
        *low = llow;
        *high = lhigh;
        return lsum;
    }
    // rsum is the largest
    else if (rsum >= lsum && rsum >= xsum) {
        *low = rlow;
        *high = rhigh;
        return rsum;
    }
    // cross boundary is the largest
    else {
        *low = xlow;
        *high = xhigh;
        return xsum;
    }
}

double MaxSubArrayXB(STKprice *A, int begin, int mid, int end,
    int *low, int *high)
{
    int i;                             // loop index
    double sum, lsum, rsum;            // sum, left sum, right sum

    lsum = 0;                          // Initialize for lower half
    *low = mid;
    sum = 0;

    for (i = mid; i >= begin; i--) {   // Find low to maximize ΣA[low:mid]

        sum = sum + A[i].change;       // Continue to add

        if (sum > lsum) {              // Record if larger
            lsum = sum;
            *low = i - 1;
        }
    }

    rsum = 0;                          // Initialize for higher half
    *high = mid + 1;
    sum = 0;

    for (i = mid + 1; i <= end; i++) { // Find high to maximize ΣA[mid+1:high]

        sum = sum + A[i].change;       // Continue to add

        if (sum > rsum) {              // Record if larger
            rsum = sum;
            *high = i;
        }
    }
    return lsum + rsum;                // Overall sum
}

double MaxSubArrayImproved(STKprice *A, int n, int *low, int *high)
{
    int j, k;                          // loop indices
    double max, sum;                   // maximum earning and sum

    max = 0;                           // initialize maximum earning
    *low = 0;                          // initialize buy date
    *high = n - 1;                     // initialize sell date

    for (j = 0; j < n; j++) {          // Try all possible ranges: A[j:k]
        for (k = j; k < n; k++) {

            // Calculate the change directly
            sum = A[k].price - A[j].price + A[j].change;

            if (sum > max) {           // Record the maximum value and range
                max = sum;
                *low = j - 1;
                *high = k;
            }
        }
    }
    return max;
}

double MaxSubArrayBest(STKprice *A, int n, int *low, int *high)
{
    int i;                        // loop index
    double max, sum;              // maximum earning and sum
    int templow;                  // temporary low index

    max = 0;                      // initialize maximum earning
    sum = 0;                      // initialize sum
    templow = 1;                  // initialize temporary low index

    for (i = 1; i < n; i++) {     // loop through the array
        sum = sum + A[i].change;  // add the change to sum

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
