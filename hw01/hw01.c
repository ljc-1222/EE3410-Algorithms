// EE3410 HW01 Basic Sorts
// 111061220, 林進成
// 2025/02/28

#include <stdio.h>                      // standard I/O
#include <stdlib.h>                     // standard library
#include <string.h>                     // string functions
#include <sys/time.h>                   // for gettimeofday()

int N;                                  // input size
char **data;                            // input data
char **A;                               // array to be sorted
int R = 500;                            // number of repetitions

void readInput(void);                   // read all inputs
void printArray(char **A);              // print the content of array A
void copyArray(char **data, char **A);  // copy data to array A
double GetTime(void);                   // get local time in seconds
void SelectionSort(char **list, int n); // in-place selection sort
void InsertionSort(char **list, int n); // in-place insertion sort
void BubbleSort(char **list, int n);    // in-place bubble sort
void minMaxSort(char **list, int n);    // in-place min-max sort

int main(void)
{
    int i;                                       // loop index
    double t;                                    // for CPU time tracking

    readInput();                                 // read input to data array
    
    printf("N = %d\n", N);                       // print input size

    t = GetTime();                               // initialize time counter

    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);                      
        SelectionSort(A, N);                     // execute selection sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;                     

    printf("Selection sort: %g seconds\n", t);   // print out CPU time

    t = GetTime();                               // initialize time counter

    for (i = 0; i < R; i++) {

        // initialize array for sorting
        copyArray(data, A);                 
        InsertionSort(A, N);                     // execute insertion sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;                     

    printf("Insertion sort: %g seconds\n", t);   // print out CPU time

    t = GetTime();                               // initialize time counter
    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);                   
        BubbleSort(A, N);                        // execute bubble sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R; 

    printf("Bubble sort: %g seconds\n", t);      // print out CPU time

    t = GetTime();                               // initialize time counter

    for (i = 0; i < R; i++) {
        // initialize array for sorting
        copyArray(data, A);                      
        minMaxSort(A, N);                        // execute min-max sort
    }

    // calculate CPU time per iteration
    t = (GetTime() - t) / R;                     

    printf("Min-max sort: %g seconds\n", t);     // print out CPU time

    printArray(A);                               // print sorted result

    return 0;
}

void readInput(void)
{
    char word_buffer[100];                      // temporary word buffer
    int i;                                      // loop index
    
    scanf("%d", &N);                            // read input size
    
    data = (char **)malloc(N * sizeof(char *)); // allocate memory for data
    A = (char **)malloc(N * sizeof(char *));    // allocate memory for A

    for (i = 0; i < N; i++) {
        scanf("%99s", word_buffer);             // read a word into word_buffer
        int len = strlen(word_buffer);          // get the length of the current word

        // allocate memory for current word
        data[i] = (char *)malloc((len + 1) * sizeof(char)); 

        strcpy(data[i], word_buffer);           // copy the word from buffer to data[i]
    } 
}     

void printArray(char **A)
{
    int i; // loop index

    // print each word in array A
    for (i = 0; i < N; i++) printf("%d %s\n", i + 1, A[i]); 
}

void copyArray(char **data, char **A)
{
    int i;                                  // loop index
    
    for (i = 0; i < N; i++) A[i] = data[i]; // copy string pointers to A
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time

    gettimeofday(&tv, NULL);              // get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds
}

void SelectionSort(char **list, int n)
{
    int i, j, k;                      // loop indices
    char *temp;                       // temporary variable

    for (i = 0; i < n; i++) {         // for every list[i]
        // use j to store the index of the minimum
        j = i;                                       

        for (k = i + 1; k < n; k++) { // then for every list[k] where k > i 
            // if list[k] < list[j], update j
            if (strcmp(list[k], list[j]) < 0) j = k; 
        }

        if (j != i) {                 // if j is not i
            temp = list[i];           // swap list[i] and list[j]
            list[i] = list[j];
            list[j] = temp;
        }
    }
}

void InsertionSort(char **list, int n)
{
    int i, j;
    char *temp;

    for (j = 1; j < n; j++) {      // for every list[j] where j > 0
        temp = list[j];            // store list[j] in temp
        i = j - 1;                 // initialize i to j - 1

        // find i where list[i] <= list[j]
        while (i >= 0 && strcmp(temp, list[i]) < 0) { 
            list[i + 1] = list[i]; // move list[i] by one position to the right
            i--;                                      
        }

        list[i + 1] = temp;        // insert temp after the last smaller item
    }
}

void BubbleSort(char **list, int n)
{
    int i, j;                         // loop indices
    char *temp;                       // temporary variable

    // find the smallest item for list[i], 0 <= i < n - 1
    for (i = 0; i < n - 1; i++) {                   
        for (j = n - 1; j > i; j--) { // for every list[j] where j > i
            // if list[j] < list[j - 1]
            if (strcmp(list[j], list[j - 1]) < 0) { 
                temp = list[j];       // swap list[j] and list[j - 1]
                list[j] = list[j - 1];
                list[j - 1] = temp;
            }
        }
    }
}

void minMaxSort(char **list, int n)
{
    int i;                              // loop index
    int l = 0, h = n - 1;               // initialize l and h
    int imin, imax;                     // indices of the minimum and maximum
    char *temp;                         // temporary variable

    while (l < h) {                     // sort list[l:h]  
        imin = l;                       // initialize imin to l
        imax = h;                       // initialize imax to h

        // ensure list[h] >= list[l]
        if (strcmp(list[h], list[l]) < 0) { 
            temp = list[h];                      
            list[h] = list[l];
            list[l] = temp;
        }

        for (i = l; i <= h; i++) {      // for every list[i] in list[l:h]
            // find the index of the minimum
            if (strcmp(list[i], list[imin]) < 0) imin = i;      
            // find the index of the maximum
            else if (strcmp(list[i], list[imax]) > 0) imax = i; 
        } 

        if (imin > l) {                 // swap list[l] and list[imin]
            temp = list[l];
            list[l] = list[imin];
            list[imin] = temp;
        }

        if (imax < h) {                 // swap list[h] and list[imax]
            temp = list[h];
            list[h] = list[imax];
            list[imax] = temp;
        }

        l++;                            // increment l
        h--;                            // decrement h
    }
}
