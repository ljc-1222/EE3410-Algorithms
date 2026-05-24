// EE3410 HW02 Random Data Searches
// 111061220, 林進成
// 2025/03/09

#include <stdio.h>                            // standard I/O
#include <stdlib.h>                           // standard library
#include <string.h>                           // string functions
#include <sys/time.h>                         // for gettimeofday()

int n;                                        // input size
char **data;                                  // input data
int R = 500;                                  // number of repetitions

void readInput(void);                         // read all inputs
void printArray(char **A);                    // print the content of array A
double GetTime(void);                         // get local time in seconds
int Search(char *word, char **list, int n);   // Linear Search
int BDSearch(char *word, char **list, int n); // Bidirection Search
int RDSearch(char *word, char **list, int n); // Random-direction Search

int main(void)
{
    int i, j;                                    // loop index
    double t;                                    // for CPU time tracking

    readInput();                                 // read input to data array
    
    printf("n: %d\n", n);                        // print input size
    
    t = GetTime();                               // initialize time counter

    for (i = 0; i < R; i++) {
        for (j = 0; j < n; j++) {                // for every word in data
            Search(data[j], data, n);            // do linear search
        }
    }

    // calculate average CPU time of linear search
    t = (GetTime() - t) / (n * R);    

    printf("Linear search average CPU time: %.5g\n", t);

    t = GetTime();                               // initialize time counter

    for (i = 0; i < R; i++) {	
        for (j = 0; j < n; j++) {                // for every word in data
            BDSearch(data[j], data, n);          // do bidirection search
        }
    }

    // calculate average CPU time of bidirection search
    t = (GetTime() - t) / (n * R);  

    printf("Bidirection search average CPU time: %.5g\n", t);

    t = GetTime();                               // initialize time counter

    for (i = 0; i < R; i++) {
        for (j = 0; j < n; j++) {                // for every word in data
            RDSearch(data[j], data, n);          // do random-direction search
        }
    }

    // calculate average CPU time of random-direction search
    t = (GetTime() - t) / (n * R);     

    printf("Random-direction search average CPU time: %.5g\n", t);

    t = GetTime();                               // initialize time counter

    for (i = 0; i < 10 * R; i++) {
        Search(data[n - 1], data, n);            // do linear search
    }

    // calculate worst-case CPU time of linear search
    t = (GetTime() - t) / (10 * R);    

    printf("Linear search worst-case CPU time: %.5g\n", t);

    t = GetTime();                               // initialize time counter

    for (i = 0; i < 10 * R; i++) {
        BDSearch(data[n / 2], data, n);          // do bidirection search
    }

    // calculate worst-case CPU time of bidirection search
    t = (GetTime() - t) / (10 * R);  

    printf("Bidirection search worst-case CPU time: %.5g\n", t);

    t = GetTime();                               // initialize time counter

    for (i = 0; i < 10 * R; i++) {
        RDSearch(data[n / 2], data, n);          // do random-direction search
    }

    // calculate worst-case CPU time of random-direction search
    t = (GetTime() - t) / (10 * R);

    printf("Random-direction search worst-case CPU time: %.5g\n", t);
    
    // Free allocated memory:
    for (i = 0; i < n; i++) {
        free(data[i]);                           // free each element in data
    }

    free(data);                                  // free data

    return 0;
}

void readInput(void)
{
    char word_buffer[100];                      // temporary word buffer
    int i;                                      // loop index
    int len;                                    // length of current word
    
    scanf("%d", &n);                            // read input size
    
    data = (char **)malloc(n * sizeof(char *)); // allocate memory for data

    for (i = 0; i < n; i++) {
        scanf("%99s", word_buffer);             // read a word into word_buffer
        len = strlen(word_buffer);              // get current word length

        // allocate memory for current word
        data[i] = (char *)malloc((len + 1) * sizeof(char)); 

        strcpy(data[i], word_buffer);           // copy word into data[i]
    } 
}    

void printArray(char **A)
{
    int i; // loop index

    // print each word in array A
    for (i = 0; i < n; i++) printf("%d %s\n", i + 1, A[i]); 
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time

    gettimeofday(&tv, NULL);              // get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds 
}

int Search(char *word, char **list, int n) 
{
    int i;                                            // loop index
    
    for (i = 0; i < n; i++) {                         // for every word in list
        if (strcmp(list[i], word) == 0) return i;     // if found, return index
    }

    return -1;                                        // if not found, return -1
}

int BDSearch(char *word, char **list, int n)
{
    int i;                        // loop index
 
    for (i = 0; i < n / 2; i++) { // for every word in list
        // if found, return index
        if (strcmp(list[i], word) == 0) return i;   
        // if found, return index
        if (strcmp(list[n - i - 1], word) == 0) return (n - i - 1);
    }

    if (n % 2 != 0 && strcmp(list[n / 2], word) == 0) return n / 2;

    return -1;                    // if not found, return -1
}

int RDSearch(char *word, char **list, int n)
{
    int i;                                            // loop index
    int j = rand() % 2;                               // random direction

    if (j == 1) {                                     // search in order
        for (i = 0; i < n; i++) {                     // for every word in list
            if (strcmp(list[i], word) == 0) return i; // if found, return index
        }
    }
    else {                                            // search in reverse order
        for (i = n - 1; i > -1; i--) {                // for every word in list
            if (strcmp(list[i], word) == 0) return i; // if found, return index
        }
    }

    return -1;                                        // if not found, return -1
}
