// EE3410 HW09 Encoding ASCII Texts
// 111061220, 林進成
// 2025/05/08

#include <stdio.h>        // Standard I/O.
#include <stdlib.h>       // Standard library.
#include <string.h>       // String functions.

// Define the node structure for the Huffman tree.
typedef struct node {
    int ch;
    int freq;
    struct node *lchild;
    struct node *rchild;
} node;

// To read the text file.
void ReadText(void);

// Insert a node while maintaining the heap min property.
void HeapInsert(int n, node item);

// To create the Huffman tree.
void Huffman(void);

// Remove the minimum node from the heap.
node HeapRmMin(int n);

// Heapify the heap.
void Heapify(int i, int n);

// Print the ASCII representation of a character.
void Print_ascii_repr(unsigned char ch);

// Print the result.
void PrintResult(void);

// Depth First Search to traverse the Huffman tree.
void DFS(node *n, int num, int h);

// Compute the power of a number.
int Power(int base, int exp);

int *freq;       // Frequency of each character.
int numOfChars;  // Number of characters read.
int bits;        // Number of bits needed for Huffman coding.
int kindOfChars; // Number of different characters.
node *BMT;       // Binary Merge Tree.

int main(void)
{
    ReadText();    // Read the text file.
    Huffman();     // Create the Huffman tree.
    PrintResult(); // Print the result.

    return 0;
}

void ReadText(void)
{
    int i, j;       // Loop index.
    char ch;        // Character read from the file.

    // Initialize variables.
    numOfChars = 0;
    kindOfChars = 0;
    j = 0;

    // Allocate memory for the frequency array.
    freq = (int*)malloc(128 * sizeof(int));

    for (i = 0; i < 128; i++) {
        freq[i] = 0;
    }

    // Read characters from the standard input until EOF.
    while (scanf("%c", &ch) != EOF) {
        // If the character has not been seen, increment the kindOfChars.
        if (freq[(int)ch] == 0) kindOfChars++;
        freq[(int)ch]++; // Increment the frequency of the character.
        numOfChars++;    // Increment the number of characters read.
    }

    // Allocate memory for the Binary Merge Tree.
    BMT = (node*)malloc(kindOfChars * sizeof(node));

    // Allocate memory for the left and right children of each node.
    for (i = 0; i < kindOfChars; i++) {
        BMT[i].lchild = (node*)malloc(sizeof(node));
        BMT[i].rchild = (node*)malloc(sizeof(node));
    }

    // Initialize the Binary Merge Tree to a min heap.
    for (i = 0; i < 128; i++) {
        if (freq[i] != 0) {
            BMT[j].ch = i;
            BMT[j].freq = freq[i];
            HeapInsert(j, BMT[j]);
            j++;
        }
    }
}

void HeapInsert(int n, node item)
{
    int i;          // Loop index.

    i = n;          // Initialize.
    BMT[n] = item;

    // Maintain the heap min property.
    while (i > 0 && BMT[((i + 1) / 2) - 1].freq > item.freq) {
        // Parent should be smaller than child.
        BMT[i] = BMT[((i + 1) / 2) - 1];
        // Move up the tree.
        i = ((i + 1) / 2) - 1;
    }

    BMT[i] = item;  // Insert the item at the correct position.
}

void Huffman(void)
{
    int i;   // Loop index.
    node pt; // Temporary node.

    i = 0; // Initialization.

    // For each character.
    for (i = 0; i < kindOfChars - 1; i++) {
        // Remove the two minimum nodes from the heap.
        pt.lchild = (node*)malloc(sizeof(node));
        *pt.lchild = HeapRmMin(kindOfChars - i - 1);
        pt.rchild = (node*)malloc(sizeof(node));
        *pt.rchild = HeapRmMin(kindOfChars - i - 2);

        // Create a new node with the sum of the frequencies.
        pt.freq = pt.lchild->freq + pt.rchild->freq;
        pt.ch = -1; // -1 indicates that it is an internal node.

        // Insert the new node into the heap.
        HeapInsert(kindOfChars - i - 2, pt);
    }
}

node HeapRmMin(int n)
{
    node min;            // Minimum node in the heap.

    min = BMT[0];        // Save the minimum node.
    BMT[0] = BMT[n];     // Move the last node to the root.
    Heapify(0, n - 1);   // Heapify the root.

    return min;
}

void Heapify(int i, int n)
{
    int j;                       // Loop index.
    node item, temp;             // Temporary pointer.

    j = i;                       // Initialize j to i;

    while (2 * j + 2 <= n) {     // While j has a rchild.

        // If lchild < rchild, move to lchild.
        if (BMT[2 * j + 1].freq < BMT[2 * j + 2].freq) j = 2 * j + 1;
        // Else, j to rchild.
        else j = 2 * j + 2;
    }

    // lchild exists, move to it.
    if (2 * j + 1 <= n) j = 2 * j + 1;

    // Find place for BMT[i].
    while (BMT[i].freq < BMT[j].freq) j = (j - 1) / 2;

    item = BMT[j];               // Save BMT[i] to item.
    BMT[j] = BMT[i];             // Move BMT[i] to BMT[j].

    while (j > i) {              // Move all nodes up along the BMT path.
        j = (j - 1) / 2;         // Move to parent.
        temp = BMT[j];           // Swap BMT[j] and item.
        BMT[j] = item;
        item = temp;
    }
}

void Print_ascii_repr(unsigned char ch)
{
    switch (ch) {
        case '\a': printf("\\a");  break;  // Bell (alert)
        case '\b': printf("\\b");  break;  // Backspace
        case '\f': printf("\\f");  break;  // Form feed
        case '\n': printf("\\n");  break;  // New line
        case '\r': printf("\\r");  break;  // Carriage return
        case '\t': printf("\\t");  break;  // Horizontal tab
        case '\v': printf("\\v");  break;  // Vertical tab
        case '\\': printf("\\\\"); break;  // Backslash
        case '\0': printf("\\0");  break;  // Null char
        case ' ':  printf("' '");  break;  // Space

        default:
            if (ch >= 32 && ch <= 126)
                printf("%c", ch);               // Printable ASCII
            else
                printf("\\x%02X", (unsigned)ch); // Hex escape
    }
}


void PrintResult(void)
{
    printf("Huffman coding:\n");

    // Initialize bits to 0.
    bits = 0;

    // Traverse the Huffman tree and print the codes.
    DFS(&BMT[0], 0, 0);

    printf("Number of Chars read: %d\n", numOfChars);
    printf("  Huffman Coding needs %d bits, ", bits);
    printf("%d bytes\n",  bits % 8 ? bits / 8 + 1 : bits / 8);
    printf("  Ratio = %f%%\n", ((float)100 * bits / (8 * numOfChars)));
}

void DFS(node *n, int num, int h)
{
    // n   : The current node.
    // num : The value of its Huffman code.
    // h   : The height of the node in the Huffman tree.

    int i; // Loop index.

    // If the node is not a leaf, traverse the left and right children.
    if (n->ch == -1) {
        DFS(n->lchild, 2 * num, h + 1);
        DFS(n->rchild, 2 * num + 1, h + 1);
    }
    else {
        // Update the number of bits needed for Huffman coding.
        bits += h * freq[n->ch];
        printf("  ");
        // Print the character.
        Print_ascii_repr((unsigned char)n->ch);
        printf(":");
        // Print its Huffman code.
        for (i = Power(2, h - 1); i; i >>= 1) printf(i & num ? "1" : "0");
        printf("\n");
    }
}

int Power(int base, int exp)
{
    int i;         // Loop index.
    int result;    // Result of the power calculation.

    result = 1;    // Initialize result to 1.

    // Times base for exp times.
    for (i = 0; i < exp; i++) {
        result *= base;
    }

    return result; // Return the result.
}
