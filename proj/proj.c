// EE3410 Project 千字文
// 111061220, 林進成
// 2025/05/22

#include <stdio.h>      // Standard I/O.
#include <stdlib.h>     // Standard library.
#include <string.h>     // For string function.
#include <sys/time.h>   // For gettimeofday().

#define R 20000         // Number of repetition.
#define N 1000          // Length of the article 千字文.

double GetTime(void);   // Get the current time in seconds.

void ReadText(void);    // Read the article.
void PrintResult(void); // Print the check result.

// Function used to perform a O(N^2) solution.
void Sol1(void);

// Functions used to perform a O(N log(N)) solution.
void Sol2(void);
void MergeSort(int low, int high);
void InsertionSort(int low, int high);
void Merge(int low, int mid, int high);

// Function used to perform a O(N).
void Sol3(void);

// Variables used in each solution.
char **Article;        // Array storing the article.
char **DuplicateWords; // Array storing the duplicated words.
int Duplicates;        // Number of duplicated words.

// Variables used in Sol1().
int *Record;           // Array recording the number of elements.

// Variables used in Sol2().
char **Sorted1;        // Array be sorted.
char **Temp;           // Temporary array for merge sort.

// Variables used in Sol3().
char **Original;       // Array to be sorted.
char **Sorted2;        // Array be sorted.
int *Count;            // Array recording the number of elements.

double t1, t2, t3;     // Average CPU time in sol1, sol2, sol3.

int main(void)
{
    int i; // Loop index.

    // Memory allocation.
    Article = (char**)malloc(N * sizeof(char*));
    for (i = 0; i < N; i++) {
        // A Chinese character is encoded with 3 bytes + '\0'.
        Article[i] = (char*)malloc(4 * sizeof(char));
    }
    DuplicateWords = (char**)malloc(N * sizeof(char*));
    Record = (int*)malloc(N * sizeof(int));
    Sorted1 = (char**)malloc(N * sizeof(char*));
    Temp = (char **)malloc(N * sizeof(char *));
    Original = (char**)malloc(N * sizeof(char*));
    Sorted2 = (char**)malloc(N * sizeof(char*));
    Count = (int*)malloc(256 * sizeof(int));

    // Read and store the article.
    ReadText();

    // The first approach.
    t1 = GetTime();
    for (i = 0; i < R; i++) {
        Duplicates = 0; // Reset the number of duplicates.
        Sol1();
    }
    t1 = (GetTime() - t1) / R;

    // The second approach.
    t2 = GetTime();
    for (i = 0; i < R; i++) {
        Duplicates = 0; // Reset the number of duplicates.
        Sol2();
    }
    t2 = (GetTime() - t2) / R;

    // The third approach.
    t3 = GetTime();
    for (i = 0; i < R; i++) {
        Duplicates = 0; // Reset the number of duplicates.
        Sol3();
    }
    t3 = (GetTime() - t3) / R;

    // Print the check result.
    PrintResult();

    return 0;
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time.

    gettimeofday(&tv, NULL);              // get current time.
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds.
}

void ReadText(void)
{
    int i;          // Loop index.
    char title[64]; // Buffer used to discard the title line.
    char *temp;     // Pointer to store '，' or '。' in the article.

    // Allocate memory for temp.
    temp = (char*)malloc(4 * sizeof(char));

    // Skip the first line.
    scanf("%63s\n", title);
    
    // Read the article.
    for (i = 0; i < N; i++) {

        // Read the i-th word.
        fgets (Article[i], 4, stdin);

        // Skip the '，' or '。' in the article.
        if ((i + 1) % 4 == 0) fgets (temp, 4, stdin);
        if ((i + 1) % 16 == 0) fgets (temp, 2, stdin);
    }
}

void PrintResult(void)
{
    int i; // Loop index.

    printf("%d duplicates found\n", Duplicates);
    
    // If any duplicates found, print them.
    if (Duplicates != 0) {
        printf("duplicated words: ");
        for (i = 0; i < Duplicates; i++) {
            printf("%s", DuplicateWords[i]);
        }
        printf("\n");
    }

    // Print the CPU time for each algorithm.
    printf("CPU time for O(N^2) algorithm: %g seconds\n", t1);
    printf("CPU time for O(N log(N)) algorithm: %g seconds\n", t2);
    printf("CPU time for O(N) algorithm: %g seconds\n", t3);
}

void Sol1(void) 
{
    int i, j; // Loop index.

    for (i = 0; i < N; i++) Record[i] = 0; // Initialize the record.

    // Compare each word "i" with the rest of the words "j".
    for (i = 0; i < N - 1; i++) {
        for (j = i + 1; j < N; j++) {
            // If two words are the same and not recorded.
            if (!strcmp(Article[i], Article[j])) {
                // For the first duplicate, store it.
                if (!Record[i]) {

                    // Store the first duplicate and mark it.
                    Record[i] = 1;
                    DuplicateWords[Duplicates++] = Article[i];
                }
                // If the word is already recorded, only mark it.
                Record[j] = 1;
            }
        }
    }
}

void Sol2(void)
{
    int i; // Loop index.

    // Copy the article to Original.
    for (i = 0; i < N; i++) Sorted1[i] = Article[i];

    MergeSort(0, N - 1); // Sort the array.

    // Check for duplicates.
    for (i = 0; i < N - 1; i++) {
        // If a duplicate is found, store it.
        if (!strcmp(Sorted1[i + 1], Sorted1[i])) {
            DuplicateWords[Duplicates++] = Sorted1[i];
            while (i + 1 < N && !strcmp(Sorted1[i + 1], Sorted1[i])) i++;
        }
    }
}

void MergeSort(int low, int high)
{
    int mid; // Midpoint of the Sorted1.

    // When Sorted1 is small, perform insertion sort.
    if (high - low < 15) {              
        InsertionSort(low, high); 
    }
    // For large Sorted1, divide and conquer merge sort.
    else {
        mid = (low + high) / 2;      
        MergeSort(low, mid);   
        MergeSort(mid + 1, high); 
        Merge(low, mid, high);  
    }
}

void Merge(int low, int mid, int high)
{
    int i, j, k, h;                         // Loop indices.

    // Initialize looping indices.
    h = low;                             
    i = low;                                
    j = mid + 1;                          

     // Stores smaller one to Temp[i].
    while ((h <= mid) && (j <= high)) {   

        // Sorted1[h] is smaller.            
        if (strcmp(Sorted1[h], Sorted1[j]) <= 0) {  
            Temp[i] = Sorted1[h];              
            h = h + 1;                    
        }

        // Sorted1[j] is smaller. 
        else {                                     
            Temp[i] = Sorted1[j];            
            j = j + 1;                     
        }
        i = i + 1;                          
    }

    // Sorted1[j : high] remaining.
    if (h > mid) {                                
        for (k = j; k <= high; k++) {         
            Temp[i] = Sorted1[k];              
            i = i + 1;                      
        }
    }
    else {
        for (k = h; k <= mid; k++) {        
            Temp[i] = Sorted1[k];              
            i = i + 1;                      
        }
    }

    // Copy temp array back to Sorted1.
    for (k = low; k <= high; k++) {          
        Sorted1[k] = Temp[k];         
    }
}

void InsertionSort(int low, int high)
{
    int i, j;                           // Loop index.
    char *item;                         // Temporary pointer.

    for (j = low + 1; j <= high; j++) { // Check for every low <= j <= high.

        // Compare Sorted1[i] and Sorted1[j], i < j.
        item = Sorted1[j];               
        i = j - 1;                     

        // Make room for item = Sorted1[j]
        while (i >= low && strcmp(item, Sorted1[i]) < 0) { 
            Sorted1[i + 1] = Sorted1[i];    
            i = i - 1;                        
        }
        Sorted1[i + 1] = item;          // Store item.
    }
}

void Sol3(void)
{
    int i, j; // Loop index.
    int d, k; // Number of digits and the range of number.

    d = 3;    // 3 bytes for a Chinese character.
    k = 256;  // 256 possible values for each byte.

    ///////////////////////////////////////////////////////////
    // Note that the "char", or Article[][], is signed in C, //
    // so the range is -128 ~ 127 (-1 * 2^7 ~ 2^7 - 1).      //
    // Hence we shift the range to 0 ~ 255 by adding 128.    //
    ///////////////////////////////////////////////////////////

    // Copy the article to Original.
    for (i = 0; i < N; i++) Original[i] = Article[i];
    
    // For each byte of the character, counting sort the array.
    for (i = d - 1; i >= 0; i--) {

        // Initialize Count to all zero.
        for (j = 0; j < k; j++) Count[j] = 0;

        // Count the number of elements in Count[Article[j][i]].
        for (j = 0; j < N; j++) Count[(int)Original[j][i] + 128]++;

        // Count[j] is the accumulated number of elements.
        for (j = 1; j < k; j++) Count[j] += Count[j - 1];
        
        // Store sorted order in array Sorted.
        for (j = N - 1; j >= 0; j--) {
            Sorted2[--Count[(int)Original[j][i] + 128]] = Original[j];
        }

        // Copy the sorted array to Original for the next byte.
        for (j = 0; j < N; j++) Original[j] = Sorted2[j];  
    }

    // Check for duplicates.
    for (i = 0; i < N - 1; i++) {
        // If a duplicate is found, store it.
        if (!strcmp(Sorted2[i + 1], Sorted2[i])) {
            DuplicateWords[Duplicates++] = Sorted2[i];
            while (i + 1 < N && !strcmp(Sorted2[i + 1], Sorted2[i])) i++;
        }
    }
}
