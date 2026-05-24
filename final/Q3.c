// Q3 EE3410 Algorithms final exam
// u111061220, 林進成
// 2025/06/02

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct item {
    int w; // weight
    int p; // profit
} item;

void ReadInput();

void MergeSort(int low, int high);
void Merge(int low, int mid, int high);

void BKnap(int k, int cp, int cw);
double Bound(int k, int cp, int cw, int max);

void BKnap_2(int k, int cp, int cw1, int cw2);

int n, m;      // number of item, maximum capacity
int fp, fw;    // final profit, final weight
double lb, ub; // rpofit using greedy
item *List;    // list of items
item *Temp;    // temp array for merge sort

int main(void) {

    ReadInput();
    MergeSort(0, n - 1);

    fp = 0;
    fw = 0;
    BKnap(0, 0, 0);
    printf("One truck: fp = %d, fw = %d\n", fp, fw);

    fp = 0;
    fw = 0;
    BKnap_2(0, 0, 0, 0);
    printf("Two truck: fp = %d, fw = %d\n", fp, fw);

    return 0;
}

void ReadInput(void)
{
    int i;

    scanf("%d", &n);

    m = 1000;

    printf("n = %d, m = %d\n", n, m);

    List = (item*)malloc(n * sizeof(item));
    Temp = (item*)malloc(n * sizeof(item));

    for (i = 0; i < n; i++) {
        scanf("%d %d", &List[i].p, &List[i].w);
    }

}

void MergeSort(int low, int high)
{
    int mid; // Midpoint of the Sorted1.

    if (high > low) {
        mid = (low + high) / 2;      
        MergeSort(low, mid);   
        MergeSort(mid + 1, high); 
        Merge(low, mid, high);  
    }
}

void Merge(int low, int mid, int high)
{
    int i, j, k, h; // Loop indices.

    // Initialize looping indices.
    h = low;                             
    i = low;                                
    j = mid + 1;                          

    while ((h <= mid) && (j <= high)) {   
          
        if (((float)List[h].p / List[h].w) >= ((float)List[j].p / List[j].w)) {  
            Temp[i] = List[h];              
            h = h + 1;                    
        }

        else {                                     
            Temp[i] = List[j];            
            j = j + 1;                     
        }
        i = i + 1;                          
    }

    if (h > mid) {                                
        for (k = j; k <= high; k++) {         
            Temp[i] = List[k];              
            i = i + 1;                      
        }
    }
    else {
        for (k = h; k <= mid; k++) {        
            Temp[i] = List[k];              
            i = i + 1;                      
        }
    }

    // Copy temp array back to Sorted1.
    for (k = low; k <= high; k++) {          
        List[k] = Temp[k];         
    }
}

void BKnap(int k, int cp, int cw)
{   
    if (cw + List[k].w <= m) {
        if (k < n - 1) BKnap(k + 1, cp + List[k].p, cw + List[k].w);
        else if ((cp + List[k].p > fp) && (k == n - 1)) {
            fp = cp + List[k].p;
            fw = cw + List[k].w;
        }
    }

    if (Bound(k, cp, cw, m) >= fp) {
        if (k < n - 1) BKnap(k + 1, cp, cw);
        else if ((cp > fp) && (k == n - 1)) {
            fp = cp;
            fw = cw;
        }
    }
}

double Bound(int k, int cp, int cw, int max) 
{
    int mp, mw;
    int i;

    mp = cp;
    mw = cw;

    for (i = k + 1; i < n; i++) {
        mw += List[i].w;
        if (mw < max) mp += List[i].p;
        else return mp + (1 - ((double)(mw - max) / List[i].w)) * List[i].p;
    }

    return mp;
}

void BKnap_2(int k, int cp, int cw1, int cw2)
{
    if (k == n - 1) {
        if (((cw1 + List[k].w <= m) || (cw2 + List[k].w <= m)) && fp < cp + List[k].p) {
            fp = cp + List[k].p;
            fw = cw1 + cw2 + List[k].w;
        }
    }
    else {
        if (cw1 < cw2 && cw1 + List[k].w <= m) BKnap_2(k + 1, cp + List[k].p, cw1 + List[k].w, cw2);
        if (Bound(k, cp, cw1 + cw2, 2 * m) > fp) BKnap_2(k + 1, cp, cw1, cw2);
        if (cw2 + List[k].w <= m) BKnap_2(k + 1, cp + List[k].p, cw1, cw2 + List[k].w);
    }

}

