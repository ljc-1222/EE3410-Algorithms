// Q3 EE3410 Algorithms midterm exam 1
// u111061220, 林進成
// 2025/04/07

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int N;                                  // input size
int K;
char **A;                               // array to be sorted
char* K_word;

// find wk and wk-1 of array A
void findk2(char **A, int N, int k);
void readInput(void);                   // read all inputs
void Select(char **A, int n, int k);   // select the kth word from array A
int Partition(char **A, int low, int high); 
void Swap(char **list, int i, int j);

int main(void)
{
    K = 2000;
    readInput();
    if (K > N) {
        printf("K = %d is out of range for N = %d\n", K, N);
        return 0;
    }

    findk2(A, N, K);

    return 0;
}

// find wk and wk-1 of array A
void findk2(char **A, int N, int k)
{
    Select(A, N, k - 2);
    printf ("w_%d = %s\n", K - 1, K_word);

    Select(A, N, k - 1);
    printf ("w_%d = %s\n", K, K_word);
}

void readInput(void)
{
    // allocate memory for word buffer
    char word_buffer[100];
    int i;                                      // loop index
    int len;                                    // current word length
    
    scanf("%d", &N);                            // read input size
    printf("N = %d\n", N);
    
    A = (char **)malloc((N + 1) * sizeof(char *));    // allocate memory for A

    for (i = 0; i < N; i++) {
        scanf("%99s", word_buffer);             // read a word into word_buffer
        len = strlen(word_buffer);              // get the length of the current word

        // allocate memory for current word
        A[i] = (char *)malloc((len + 1) * sizeof(char)); 

        strcpy(A[i], word_buffer);           // copy the word from buffer to data[i]
    } 

    A[N] = (char *)malloc(100 * sizeof(char));
    for (i = 0; i < 99; i++) {
        // fill with 'z' to make it the largest element
        A[N][i] = 'z';                  
    }
    A[N][99] = '\0';
}    

void Select(char **A, int n, int k)
{
    int j;
    int low, high;

    low = 1;
    high = n + 1;
    
    do {
        j = Partition(A, low, high);         
        if (j > k) high = j;
        else if (j < k) low = j + 1;                     
    } while (j != k);    

    K_word = A[k];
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
