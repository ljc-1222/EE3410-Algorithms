// EE3410 HW06 Better Sorts
// 111061220, 林進成
// 2025/04/07

#include <stdio.h>                     // standard I/O
#include <stdlib.h>                    // standard library
#include <string.h>                    // string functions
#include <sys/time.h>                  // for gettimeofday()

int N;                                 // input size
char **data;                           // input data
char **A;                              // array to be sorted
char **B;                              // temporary array for merge sort
const int R = 500;                     // number of repetitions

void readInput(void);                  // Read all inputs
void printArray(char **A);             // Print the content of array A
void copyArray(char **data, char **A); // Copy data to array A
double GetTime(void);                  // Get local time in seconds

// Heap sort
void HeapSort(char **list, int n);
// Heapify list[i:n]
void Heapify(char **list, int i, int n);

// Insertion sort
void InsertionSort(char **list, int low, int high);

// Merge sort
void MergeSort(char **list, int low, int high);
// Merge sort, but perform insertion sort for small size.
void MergeSort1(char **list, int low, int high);
// Merge two sorted lists
void Merge(char **list, int low, int mid, int high);

// Quick sort
void QuickSort(char **list, int low, int high);
// Partition list
int Partition(char **list, int low, int high);
// Swap two elements
void Swap(char **list, int i, int j);
// Quick sort, but perform insertion sort for small size.
void QuickSort1(char **list, int low, int high);
// Randomized quick sort, and also perform insertion sort for small size.
void RQuickSort(char **list, int low, int high);

int main(void)
{
    int i;                                    // loop index
    double t;                                 // for CPU time tracking

    readInput();                              // read input to data array

    printf("N = %d\n", N);                    // print input size

    t = GetTime();                            // initialize time counter

    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);
        HeapSort(A, N);                       // execute heap sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;

    printf("HeapSort CPU time: %g s\n", t);   // print out CPU time

    t = GetTime();                            // initialize time counter

    for (i = 0; i < R; i++) {

        // initialize array for sorting
        copyArray(data, A);
        MergeSort(A, 0, N - 1);               // execute merge sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;

    printf("MergeSort CPU time: %g s\n", t);  // print out CPU time

    t = GetTime();                            // initialize time counter

    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);
        MergeSort1(A, 0, N - 1);              // execute improved merge sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;

    printf("MergeSort1 CPU time: %g s\n", t); // print out CPU time

    t = GetTime();                            // initialize time counter

    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);
        QuickSort(A, 0, N - 1);               // execute quick sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;

    printf("QuickSort CPU time: %g s\n", t);  // print out CPU time

    t = GetTime();                            // initialize time counter
    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);
        QuickSort1(A, 0, N - 1);              // execute improved quick sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;
    printf("QuickSort1 CPU time: %g s\n", t); // print out CPU time

    t = GetTime();                            // initialize time counter

    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);
        RQuickSort(A, 0, N - 1);              // execute randomized quick sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;

    printf("RQuickSort CPU time: %g s\n", t); // print out CPU time

    printArray(A);                             // print sorted result

    // free allocated memory
    for (i = 0; i < N; i++) {
        free(data[i]);                        // free each word
    }
    free(data[N]);                            // free quick-sort sentinel
    free(data);                               // free data array
    free(A);                                  // free A array
    free(B);                                  // free merge-sort buffer

    return 0;
}

void readInput(void)
{
    char word_buffer[100];                 // temporary word buffer
    int i;                                 // loop index
    int len;                               // length of the current word

    scanf("%d", &N);                       // read input size

    // allocate memory for data
    data = (char **)malloc((N + 1) * sizeof(char *));
    // allocate memory for A
    A = (char **)malloc((N + 1) * sizeof(char *));
    // allocate memory for B
    B = (char **)malloc((N + 1) * sizeof(char *));

    for (i = 0; i < N; i++) {
        scanf("%99s", word_buffer);        // read a word into word_buffer

        // get the length of the current word
        len = strlen(word_buffer);

        // allocate memory for current word
        data[i] = (char *)malloc((len + 1) * sizeof(char));

        strcpy(data[i], word_buffer);      // allocate memory for A[i]
    }

    // allocate memory for the last element
    data[N] = (char *)malloc(100 * sizeof(char));
    for (i = 0; i < 99; i++) {
        // fill with 'z' to make it the largest element
        data[N][i] = 'z';
    }
    data[N][99] = '\0';
}

void printArray(char **A)
{
    int i; // loop index

    // print each word in array A
    for (i = 0; i < N; i++) printf("%d %s\n", i + 1, A[i]);
}

void copyArray(char **data, char **A)
{
    int i;                                   // loop index

    for (i = 0; i <= N; i++) A[i] = data[i]; // copy data to array A
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time

    gettimeofday(&tv, NULL);              // get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds
}

void HeapSort(char **list, int n)
{
    int i;                         // Loop index
    char *temp;                    // Temporary pointer

    // Initialize the list to be a heap
    for (i = (n - 1) / 2; i > -1; i--) Heapify(list, i, n);

    for (i = n - 1; i > 0; i--) { // Repeat n - 1 times
        temp = list[i];
        list[i] = list[0];        // Move max to the end
        list[0] = temp;
        Heapify(list, 0, i);      // Heapify list[0 : i - 1]
    }
}

void Heapify(char **list, int i, int n)
{
    int j = i;                        // Initialize j as the root i
    char *item;                       // Temporary pointer
    char *temp;                       // Temporary pointer

    while (2 * j + 2 <= n - 1) {      // While j has a rchild
        // If lchild > rchild, move to lchild
        if (strcmp(list[2 * j + 1], list[2 * j + 2]) > 0) j = 2 * j + 1;
        else j = 2 * j + 2;           // Else, j to rchild
    }

    // lchild exists, move to it
    if (2 * j + 1 <= n - 1) j = 2 * j + 1;

    // Find place for list[i]
    while (strcmp(list[i], list[j]) > 0) j = (j - 1) / 2;

    item = list[j];                   // Save list[i] to item
    list[j] = list[i];                // Move list[i] to list[j]

    while (j > i) {                   // Move all nodes up along the path
        j = (j - 1) / 2;              // Move to parent
        temp = list[j];               // Swap list[j] and item
        list[j] = item;
        item = temp;
    }
}

void InsertionSort(char **list, int low, int high)
{
    int i, j;                           // Loop index
    char *item;                         // Temporary pointer

    for (j = low + 1; j <= high; j++) { // Check for every low <= j <= high
        item = list[j];                 // Compare list[i] and list[j], i < j.
        i = j - 1;

        // Make room for item = list[j]
        while (i >= low && strcmp(item, list[i]) < 0) {
            list[i + 1] = list[i];
            i = i - 1;
        }
        list[i + 1] = item;             // Store item
    }
}

void MergeSort(char **list, int low, int high)
{
    int mid;                            // Midpoint of the list

    if (low < high) {                   // If list has more than 1 element
        mid = (low + high) / 2;         // Find midpoint
        MergeSort(list, low, mid);      // Sort left half
        MergeSort(list, mid + 1, high); // Sort right half
        Merge(list, low, mid, high);    // Merge the two halves
    }
}

void Merge(char **list, int low, int mid, int high)
{
    int i, j, k, h;                         // Loop indices

    // Initialize looping indices
    h = low;
    i = low;
    j = mid + 1;


    while ((h <= mid) && (j <= high)) {      // Stores smaller one to temp[i]
        if (strcmp(list[h], list[j]) <= 0) { // list[h] is smaller
            B[i] = list[h];
            h = h + 1;
        }
        else {                               // list[j] is smaller
            B[i] = list[j];
            j = j + 1;
        }
        i = i + 1;
    }

    if (h > mid) {                           // list[j : high] remaining
        for (k = j; k <= high; k++) {
            B[i] = list[k];
            i = i + 1;
        }
    }
    else {
        for (k = h; k <= mid; k++) {
            B[i] = list[k];
            i = i + 1;
        }
    }

    for (k = low; k <= high; k++) {          // Copy temp array back to list
        list[k] = B[k];
    }
}

void MergeSort1(char **list, int low, int high)
{
    int mid; // Midpoint of the list

    // When list is small, perform insertion sort
    if (high - low < 15) {
        InsertionSort(list, low, high);
    }
    // For large list, divide and conquer merge sort
    else {
        mid = (low + high) / 2;
        MergeSort1(list, low, mid);
        MergeSort1(list, mid + 1, high);
        Merge(list, low, mid, high);
    }
}

void QuickSort(char **list, int low, int high)
{
    int mid;                                  // Midpoint of the list

    if (low < high) {                         // If it has more than 1 element
        mid = Partition(list, low, high + 1); // Partition the list
        QuickSort(list, low, mid - 1);        // Sort left half
        QuickSort(list, mid + 1, high);       // Sort right half
    }
}

int Partition(char **list, int low, int high)
{
    int i, j;                             // Loop index
    char *v;                              // Pivot element

    // Initialize
    v = list[low];
    i = low;
    j = high;

    do {
        // Find i such that list[i] > v
        do {
            i = i + 1;
        } while (strcmp(list[i], v) < 0);

        do {
            j = j - 1;
        } while (strcmp(list[j], v) > 0);

        // Exchange list[i] and list[j]
        if (i < j) Swap(list, i, j);

    } while (i < j); // Repeat until i >= j

    // Move v to the right position
    list[low] = list[j];
    list[j] = v;

    return j;
}

void Swap(char **list, int i, int j)
{
    char *temp;                           // Temporary pointer

    temp = list[i];                       // Swap list[i] and list[j]
    list[i] = list[j];
    list[j] = temp;
}

void QuickSort1(char **list, int low, int high)
{
    int mid;                                  // Midpoint of the list

    // When list is small, perform insertion sort
    if (high - low < 15) {
        InsertionSort(list, low, high);
    }
    // For large list, divide and conquer quick sort
    else {
        mid = Partition(list, low, high + 1); // Partition the list
        QuickSort1(list, low, mid - 1);       // Sort left half
        QuickSort1(list, mid + 1, high);      // Sort right half
    }
}

void RQuickSort(char **list, int low, int high)
{
    int mid;                                  // Midpoint of the list

    // When list is small, perform insertion sort
    if (high - low < 15) {
        InsertionSort(list, low, high);
    }
    else {
        if (high - low > 5) Swap(list, rand() % (high - low + 1) + low, low);

        mid = Partition(list, low, high + 1); // Partition the list
        RQuickSort(list, low, mid - 1);       // Sort left half
        RQuickSort(list, mid + 1, high);      // Sort right half
    }
}
