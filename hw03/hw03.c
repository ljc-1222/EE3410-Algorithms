// EE3410 HW03 Heap Sorts
// 111061220, 林進成
// 2025/03/17

#include <stdio.h>                         // Standard I/O
#include <stdlib.h>                        // Standard library
#include <string.h>                        // String functions
#include <sys/time.h>                      // For gettimeofday()
#include <time.h>                          // For nanosleep()
#include <stdbool.h>                       // Boolean type

int n;                                     // Input size
char **data;                               // Input data
char **A;                                  // Array to be sorted
int R = 500;                               // Number of repetitions

void readInput(void);                      // Read all inputs
void printArray(char **A);                 // Print the content of array A
void copyArray(char **data, char **A);     // Copy data to array A
double GetTime(void);                      // Get local time in seconds
int compare(char *str1, char *str2);       // Compare two strings
void Heapify(char **list, int i, int n);   // Heapify list[i:n]
void Heapify1(char **list, int i, int n);  // Heapify list[i:n] with compare
void BUHeapify(char **list, int i, int n); // Bottom-up heapify list[i:n]
void BUHeapify1(char **list, int i, int n); // Bottom-up heapify with compare
void HeapSort(char **list, int n);         // Heap sort with strcmp
void BUHeapSort(char **list, int n);       // Bottom-up heap sort with strcmp
void HeapSort1(char **list, int n);        // Heap sort with compare
void BUHeapSort1(char **list, int n);      // Bottom-up heap sort with compare

int main(void)
{
    int i;                                       // Loop index
    double t;                                    // For CPU time tracking

    readInput();                                 // Read input to data array

    printf("N = %d\n", n);                       // Print input size

    t = GetTime();                               // Initialize time counter

    for (i = 0; i < R; i++) {
        // Initialize array for sorting
        copyArray(data, A);
        // Execute heap sort with strcmp
        HeapSort(A, n);
    }

    // Calculate CPU time per iteration
    t = (GetTime() - t) / R;

    // Print out CPU time
    printf("HeapSort with strcmp: %g seconds\n", t);

    t = GetTime();                               // Initialize time counter

    for (i = 0; i < R; i++) {

        // Initialize array for sorting
        copyArray(data, A);
        // Execute bottom-up heap sort with strcmp
        BUHeapSort(A, n);
    }

    // Calculate CPU time per iteration
    t = (GetTime() - t) / R;

    // Print out CPU time
    printf("BUHeapSort with strcmp: %g seconds\n", t);

    t = GetTime();                               // Initialize time counter
    for (i = 0; i < R; i++) {
        // Initialize array for sorting
        copyArray(data, A);
        // Execute heap sort with compare
        HeapSort1(A, n);
    }

    // Calculate CPU time per iteration
    t = (GetTime() - t) / R;

    // Print out CPU time
    printf("HeapSort with compare: %g seconds\n", t);

    t = GetTime();                               // Initialize time counter

    for (i = 0; i < R; i++) {
        // Initialize array for sorting
        copyArray(data, A);
        // Execute bottom-up heap sort with compare
        BUHeapSort1(A, n);
    }

    // Calculate CPU time per iteration
    t = (GetTime() - t) / R;

    // Print out CPU time
    printf("BUHeapSort with compare: %g seconds\n", t);

    printArray(A);                               // Print sorted result

    // Free allocated memory:
    for (i = 0; i < n; i++) {
        free(data[i]);                           // free each element in data
    }

    free(data);                                  // free data
    free(A);                                     // free A

    return 0;
}

void readInput(void)
{
    char word_buffer[100];                      // Temporary word buffer
    int i;                                      // Loop index
    int len;                                    // Length of the word

    scanf("%d", &n);                            // Read input size

    data = (char **)malloc(n * sizeof(char *)); // Allocate memory for data
    A = (char **)malloc(n * sizeof(char *));    // Allocate memory for A

    for (i = 0; i < n; i++) {
        scanf("%99s", word_buffer);             // Read a word into word_buffer

        // Get the length of the current word
        len = strlen(word_buffer);

        // Allocate memory for current word
        data[i] = (char *)malloc((len + 1) * sizeof(char));

        // Copy the word from buffer to data[i]
        strcpy(data[i], word_buffer);
    }
}

void printArray(char **A)
{
    int i; // Loop index

    // Print each word in array A
    for (i = 0; i < n; i++) printf("%d %s\n", i + 1, A[i]);
}

void copyArray(char **data, char **A)
{
    int i;                                  // Loop index

    for (i = 0; i < n; i++) A[i] = data[i]; // Copy data to array A
}

double GetTime(void)
{
    struct timeval tv;                    // Structure to store time

    gettimeofday(&tv, NULL);              // Get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // Return time in seconds
}

int compare(char *str1, char *str2)
{
    struct timespec tim = {0}, tim2 = {0};

    tim.tv_nsec = 10;
    nanosleep(&tim, &tim2);
    return strcmp(str1, str2);
}

// This heap is stored in a zero-based array: lchild = 2*i+1, rchild = 2*i+2.
void Heapify(char **list, int i, int n)
{
    int j = 2 * i + 1;                   // list[j] is the lchild
    char *item = list[i];                // Temporary pointer
    bool done = false;                   // Boolean variable

    while ((j < n) && !done) {
        if (j < n - 1 && strcmp(list[j], list[j + 1]) < 0) {
            j = j + 1;                   // Find the larger child
        }
        // If root is larger than child, done
        if (strcmp(item, list[j]) > 0) done = true;
        else {                           // Otherwise, continue
            list[(j - 1) / 2] = list[j]; // Update parent
            j = 2 * j + 1;               // Move down
        }
    }
    list[(j - 1) / 2] = item;            // Insert the root
}

void Heapify1(char **list, int i, int n)
{
    int j = 2 * i + 1;                   // list[j] is the lchild
    char *item = list[i];                // Temporary pointer
    bool done = false;                   // Boolean variable

    while (j < n && !done) {
        if (j < n - 1 && compare(list[j], list[j + 1]) < 0) {
            j = j + 1;                   // Find the larger child
        }
        // If root is larger than child, done
        if (compare(item, list[j]) > 0) done = true;
        else {                           // Otherwise, continue
            list[(j - 1) / 2] = list[j]; // Update parent
            j = 2 * j + 1;               // Move down
        }
    }
    list[(j - 1) / 2] = item;            // Insert the root
}

void BUHeapify(char **list, int i, int n)
{
    int j = i;                        // Initialize j as the root i
    char *item;                       // Temporary pointer
    char *temp;                       // Temporary pointer

    while (2 * j + 2 <= n - 1) {      // While j has a rchild
        // If lchild > rchild, move to lchild
        if (strcmp(list[2 * j + 1], list[2 * j + 2]) > 0) j = 2 * j + 1;
        else j = 2 * j + 2;           // Else, j to rchild
    }

    if (2 * j + 1 <= n - 1) j = 2 * j + 1; // lchild exists, move to it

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

void BUHeapify1(char **list, int i, int n)
{
    int j = i;                        // Initialize j as the root i
    char *item;                       // Temporary pointer
    char *temp;                       // Temporary pointer

    while (2 * j + 2 <= n - 1) {      // While j has a rchild
        // If lchild > rchild, move to lchild
        if (compare(list[2 * j + 1], list[2 * j + 2]) > 0) j = 2 * j + 1;
        else j = 2 * j + 2;           // Else, j to rchild
    }

    if (2 * j + 1 <= n - 1) j = 2 * j + 1; // lchild exists, move to it

    // Find place for list[i]
    while (compare(list[i], list[j]) > 0) j = (j - 1) / 2;

    item = list[j];                   // Save list[i] to item
    list[j] = list[i];                // Move list[i] to list[j]

    while (j > i) {                   // Move all nodes up along the path
        j = (j - 1) / 2;              // Move to parent
        temp = list[j];               // Swap list[j] and item
        list[j] = item;
        item = temp;
    }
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

void BUHeapSort(char **list, int n)
{
    int i;                         // Loop index
    char *temp;                    // Temporary pointer

    // Initialize the list to be a heap
    for (i = (n - 1) / 2; i > -1; i--) BUHeapify(list, i, n);

    for (i = n - 1; i > 0; i--) {  // Repeat n - 1 times
        temp = list[i];
        list[i] = list[0];         // Move max to the end
        list[0] = temp;
        BUHeapify(list, 0, i);     // Heapify list[0 : i - 1]
    }
}

void HeapSort1(char **list, int n)
{
    int i;                         // Loop index
    char *temp;                    // Temporary pointer

    // Initialize the list to be a heap
    for (i = (n - 1) / 2; i > -1; i--) Heapify1(list, i, n);

    for (i = n - 1; i > 0; i--) { // Repeat n - 1 times
        temp = list[i];
        list[i] = list[0];        // Move max to the end
        list[0] = temp;
        Heapify1(list, 0, i);     // Heapify list[0 : i - 1]
    }
}

void BUHeapSort1(char **list, int n)
{
    int i;                         // Loop index
    char *temp;                    // Temporary pointer

    // Initialize the list to be a heap
    for (i = (n - 1) / 2; i > -1; i--) BUHeapify1(list, i, n);

    for (i = n - 1; i > 0; i--) { // Repeat n - 1 times
        temp = list[i];
        list[i] = list[0];        // Move max to the end
        list[0] = temp;
        BUHeapify1(list, 0, i);   // Heapify list[0 : i - 1]
    }
}
