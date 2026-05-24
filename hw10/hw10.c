// EE3410 HW10 Coin Set Design
// 111061220, 林進成
// 2025/05/15

#include <stdio.h>    // Standard I/O.
#include <stdlib.h>   // Standard library.
#include <sys/time.h> // For gettimeofday().

#define R 100         // Number of repetitions.

double GetTime(void); // Get the current time in seconds.

int MCoinGreedy(int D, int Ncoin); // Greedy method.
int NCoinDP_R(int D, int Ncoin);   // DP recursive approach.
int NCoinDP_TD(int D, int Ncoin);  // DP top-down approach.
void NCoinDP_BU(int D, int Ncoin); // DP bottom-up approach.

void originalSet(void);  // For coin set {1, 5, 10, 50}.
void replacing50(void);  // For coin set {1, 5, 10, C4}.
void replacing10(void);  // For coin set {1, 5, C3, 50}.
void replacing10and50(void); // For coin set {1, 5, C3, C4}.

void Initialize(void);   // Initialize g_TD.

int **g_TD, **g_BU;      // Table for DP top-down and bottom-up.
int *Coins;              // Coin set.

int main(void)
{
    int i; // Loop index.

    // Memory allocation and initialization.
    Coins = (int*)malloc(4 * sizeof(int));
    g_TD = (int**)malloc(4 * sizeof(int*));
    g_BU = (int**)malloc(4 * sizeof(int*));

    for (i = 0; i < 4; i++) {
        g_TD[i] = (int*)malloc(99 * sizeof(int));
        g_BU[i] = (int*)malloc(99 * sizeof(int));
    }

    originalSet();
    replacing50();
    replacing10();
    replacing10and50();

    for (i = 0; i < 4; i++) {
        free(g_TD[i]);
        free(g_BU[i]);
    }
    free(g_TD);
    free(g_BU);
    free(Coins);

    return 0;
}

double GetTime(void)
{
    struct timeval tv;                    // structure to store time

    gettimeofday(&tv, NULL);              // get current time
    return tv.tv_sec + 1e-6 * tv.tv_usec; // return time in seconds
}

int MCoinGreedy(int D, int Ncoin)
{
    int num; // Number of coins used.

    num = 0; // Initialization.

    // Greedy method.
    while (D != 0) {

        // Use the largest coin to cover the remaining amount.
        num = num + D / Coins[Ncoin - 1];

        // Update the remaining amount
        D = D - (D / Coins[Ncoin - 1]) * Coins[Ncoin - 1];

        // Select the next smaller coin.
        Ncoin = Ncoin - 1;
    }
    return num;
}

int NCoinDP_R(int D, int Ncoin)
{
    int i;         // Loop index.
    int num, temp; // Number of coins used.

    if (Ncoin == 1) return D; // Terminate condition.
    // Note that Ncoin = 1 means only 1 dollar is available,
    // so the number of coins used is equal to the amount D.

    num = D; // Initialization to the maximum amount.

    // Loop through all possible combinations of coins.
    for (i = 0; i * Coins[Ncoin - 1] <= D; i++) {

        // If the current amount is divisible by the coin value,
        // the number of coins used is equal to the current amount.
        if (i * Coins[Ncoin - 1] == D) temp = i;

        // Otherwise, calculate the number of coins used recursively.
        else temp = i + NCoinDP_R(D - i * Coins[Ncoin - 1], Ncoin - 1);

        // Update the minimum number of coins used if needed.
        if (temp < num) num = temp;
    }
    return num;
}

int NCoinDP_TD(int D, int Ncoin)
{
    int i;         // Loop index.
    int num, temp; // Number of coins used.

    // Check if the result is already calculated.
    if (g_TD[Ncoin - 1][D - 1] > 0) return g_TD[Ncoin - 1][D - 1];

    num = D; // Initialization to the maximum amount.

    // Loop through all possible combinations of coins.
    for (i = 0; i * Coins[Ncoin - 1] <= D; i++) {

        // If the current amount is divisible by the coin value,
        // the number of coins used is equal to the current amount.
        if (i * Coins[Ncoin - 1] == D) temp = i;

        // Otherwise, calculate the number of coins used recursively.
        else temp = i + NCoinDP_TD(D - i * Coins[Ncoin - 1], Ncoin - 1);

        // Update the minimum number of coins used if needed.
        if (num > temp) num = temp;
    }

    // Store the result in the table.
    g_TD[Ncoin - 1][D - 1] = num;

    return num;
}

void NCoinDP_BU(int D, int Ncoin)
{
    int i, j, k;   // Loop index.
    int num, temp; // Number of coins used.

    // Initialize the first row of the table.
    for (i = 0; i < D; i++) {
        g_BU[0][i] = i + 1;
    }

    // i is the index of the coin set.
    // j is the amount of money.
    // k is number of coins used for the current coin.

    // For each coin in the set.
    for (i = 1; i < Ncoin; i++) {

        // For each amount of money from 1 to D.
        for (j = 1; j <= D; j++) {

            // Initialize the number of coins used to the maximum amount.
            num = j;

            // Loop through all possible combinations of coins.
            for (k = 0; k * Coins[i] <= j; k++) {

                // If the current amount is divisible by the coin value,
                // the number of coins used is equal to the current amount.
                if (k * Coins[i] == j) temp = k;

                // Otherwise, calculate the number of coins used recursively.
                else temp = k + g_BU[i - 1][j - 1 - k * Coins[i]];

                // Update the minimum number of coins used if needed.
                if (num > temp) num = temp;
            }

            // Store the result in the table.
            g_BU[i][j - 1] = num;
        }
    }
}

void originalSet(void)
{
    int i, j;   // Loop index.
    double num; // Number of coins used.
    double t;   // Time taken.

    // The first case: Original coin set.
    printf("Original coin set:\n");

    // Initialize coin set.
    Coins[0] = 1;
    Coins[1] = 5;
    Coins[2] = 10;
    Coins[3] = 50;

    // Greedy method.
    t = GetTime();
    for (i = 0; i < R; i++) {
        num = 0; // Initialization.

        // Loop through all amounts from 1 to 99.
        for (j = 1; j < 100; j++) {

            // Sum up the number of coins used for each amount.
            num = num + MCoinGreedy(j, 4);
        }
    }
    t = (GetTime() - t) / (R * 99);

    printf("  Greedy method: ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], Coins[3]);
    printf("average is %.5lf, ", num / 99);
    printf("CPU time: %11g sec\n", t);

    // DP recursive.
    t = GetTime();
    for (i = 0; i < R; i++) {
        num = 0; // Initialization.

        // Loop through all amounts from 1 to 99.
        for (j = 1; j < 100; j++) {

            // Sum up the number of coins used for each amount.
            num = num + NCoinDP_R(j, 4);
        }
    }
    t = (GetTime() - t) / (R * 99);

    printf("  DP recursive:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], Coins[3]);
    printf("average is %.5lf, ", num / 99);
    printf("CPU time: %11g sec\n", t);

    // DP top-down.
    t = GetTime();
    for (i = 0; i < R; i++) {
        num = 0;      // Initialization.
        Initialize(); // Initialize the table for DP top-down.

        // Loop through all amounts from 1 to 99.
        for (j = 1; j < 100; j++) {

            // Sum up the number of coins used for each amount.
            num = num + NCoinDP_TD(j, 4);
        }
    }
    t = (GetTime() - t) / (R * 99);

    printf("  DP top-down:   ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], Coins[3]);
    printf("average is %.5lf, ", num / 99);
    printf("CPU time: %11g sec\n", t);

    // DP bottom-up.
    t = GetTime();

    // Fill the table by calling NCoinDP_BU.
    for (i = 0; i < R; i++) {
        num = 0; // Initialization.
        NCoinDP_BU(99, 4);
        // Loop through all amounts from 1 to 99.
        for (j = 0; j < 99; j++) {

            // Sum up the number of coins used for each amount.
            num = num + g_BU[3][j];
        }
    }
    t = (GetTime() - t) / (R * 99);

    printf("  DP bottom-up:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], Coins[3]);
    printf("average is %.5lf, ", num / 99);
    printf("CPU time: %11g sec\n", t);
}

void replacing50(void)
{
    int i, j, k;     // Loop index.
    int C4;          // Coin value for replacing $50.
    double min, num; // Minimum number of coins used.
    double t;        // Time taken.

    // The second case: Replacing $50.
    printf("Replacing $50:\n");

    // Initialize coin set.
    Coins[0] = 1;
    Coins[1] = 5;
    Coins[2] = 10;

    // Greedy method.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 100; j++) {
            // Initialization.
            num = 0;
            Coins[3] = j;

            // Loop through all amounts from 1 to 99.
            for (k = 1; k < 100; k++) {

                // Sum up the number of coins used for each amount.
                num = num + MCoinGreedy(k, 4);
            }

            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C4 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 89);

    printf("  Greedy method: ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP recursive.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 100; j++) {
            // Initialization.
            num = 0;
            Coins[3] = j;

            // Loop through all amounts from 1 to 99.
            for (k = 1; k < 100; k++) {

                // Sum up the number of coins used for each amount.
                num = num + NCoinDP_R(k, 4);
            }
            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C4 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 89);

    printf("  DP recursive:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP top-down.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 100; j++) {

            // Initialization.
            num = 0;
            Coins[3] = j;
            Initialize();

            // Loop through all amounts from 1 to 99.
            for (k = 1; k < 100; k++) {

                // Sum up the number of coins used for each amount.
                num = num + NCoinDP_TD(k, 4);
            }

            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C4 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 89);

    printf("  DP top-down:   ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP bottom-up.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 100; j++) {

            // Initialization.
            num = 0;
            Coins[3] = j;

            // Fill the table by calling NCoinDP_BU.
            NCoinDP_BU(99, 4);

            // Loop through all amounts from 1 to 99.
            for (k = 0; k < 99; k++) {

                // Sum up the number of coins used for each amount.
                num = num + g_BU[3][k];
            }

            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C4 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 89);

    printf("  DP bottom-up:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], Coins[2], C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);
}

void replacing10(void)
{
    int i, j, k;     // Loop index.
    int C3;          // Coin value for replacing $10.
    double min, num; // Minimum number of coins used.
    double t;        // Time taken.

    // The third case: Replacing $10.
    printf("Replacing $10:\n");

    // Initialize coin set.
    Coins[0] = 1;
    Coins[1] = 5;
    Coins[3] = 50;

    // Greedy method.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 50; j++) {

            // Initialization.
            num = 0;
            Coins[2] = j;

            // Loop through all amounts from 1 to 99.
            for (k = 1; k < 100; k++) {

                // Sum up the number of coins used for each amount.
                num = num + MCoinGreedy(k, 4);
            }

            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C3 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 39);

    printf("  Greedy method: ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, Coins[3]);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP recursive.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 50; j++) {

            // Initialization.
            num = 0;
            Coins[2] = j;

            // Loop through all amounts from 1 to 99.
            for (k = 1; k < 100; k++) {

                // Sum up the number of coins used for each amount.
                num = num + NCoinDP_R(k, 4);
            }

            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C3 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 39);

    printf("  DP recursive:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, Coins[3]);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP top-down.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 50; j++) {

            // Initialization.
            num = 0;
            Coins[2] = j;
            Initialize();

            // Loop through all amounts from 1 to 99.
            for (k = 1; k < 100; k++) {

                // Sum up the number of coins used for each amount.
                num = num + NCoinDP_TD(k, 4);
            }

            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C3 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 39);

    printf("  DP top-down:   ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, Coins[3]);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP bottom-up.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the new coin.
        for (j = 11; j < 50; j++) {

            // Initialization.
            num = 0;
            Coins[2] = j;

            // Fill the table by calling NCoinDP_BU.
            NCoinDP_BU(99, 4);

            // Loop through all amounts from 1 to 99.
            for (k = 0; k < 99; k++) {

                // Sum up the number of coins used for each amount.
                num = num + g_BU[3][k];
            }

            // Update the minimum number and the coin value if needed.
            if (num < min) {
                min = num;
                C3 = j;
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 39);

    printf("  DP bottom-up:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, Coins[3]);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);
}

void replacing10and50(void)
{
    int i, j, k, l;  // Loop index.
    int C3, C4;      // Coin values for replacing $10 and $50.
    double min, num; // Minimum number of coins used.
    double t;        // Time taken.

    // The third case: Replacing $10.
    printf("Replacing $10 and $50:\n");

    // Initialize coin set.
    Coins[0] = 1;
    Coins[1] = 5;

    // Greedy method.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the first new coins.
        for (j = 11; j < 99; j++) {

            // Initialization.
            Coins[2] = j;

            // Loop through all possible values for the second new coins.
            for (k = j + 1; k < 100; k++) {

                // Initialization.
                num = 0;
                Coins[3] = k;

                // Loop through all amounts from 1 to 99.
                for (l = 1; l < 100; l++) {

                    // Sum up the number of coins used for each amount.
                    num = num + MCoinGreedy(l, 4);
                }

                // Update the minimum number and the coin values if needed.
                if (num < min) {
                    min = num;
                    C3 = j;
                    C4 = k;
                }
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 3916);

    printf("  Greedy method: ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP recursive.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the first new coins.
        for (j = 11; j < 99; j++) {

            // Initialization.
            Coins[2] = j;

            // Loop through all possible values for the second new coins.
            for (k = j + 1; k < 100; k++) {

                // Initialization.
                num = 0;
                Coins[3] = k;

                // Loop through all amounts from 1 to 99.
                for (l = 1; l < 100; l++) {

                    // Sum up the number of coins used for each amount.
                    num = num + NCoinDP_R(l, 4);
                }

                // Update the minimum number and the coin values if needed.
                if (num < min) {
                    min = num;
                    C3 = j;
                    C4 = k;
                }
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 3916);

    printf("  DP recursive:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP top-down.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the first new coins.
        for (j = 11; j < 99; j++) {

            // Initialization.
            Coins[2] = j;

            // Initialize the table for DP top-down.
            for (k = j + 1; k < 100; k++) {

                // Initialization.
                num = 0;
                Coins[3] = k;
                Initialize();

                // Loop through all amounts from 1 to 99.
                for (l = 1; l < 100; l++) {

                    // Sum up the number of coins used for each amount.
                    num = num + NCoinDP_TD(l, 4);
                }

                // Update the minimum number and the coin values if needed.
                if (num < min) {
                    min = num;
                    C3 = j;
                    C4 = k;
                }
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 3916);

    printf("  DP top-down:   ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);

    // DP bottom-up.
    t = GetTime();
    for (i = 0; i < R; i++) {
        min = 4950; // Initialization to the maximum amount.

        // Loop through all possible values for the first new coins.
        for (j = 11; j < 99; j++) {

            // Initialization.
            Coins[2] = j;

            // Loop through all possible values for the second new coins.
            for (k = j + 1; k < 100; k++) {

                // Initialization.
                num = 0;
                Coins[3] = k;

                // Fill the table by calling NCoinDP_BU.
                NCoinDP_BU(99, 4);

                // Loop through all amounts from 1 to 99.
                for (l = 0; l < 99; l++) {

                    // Sum up the number of coins used for each amount.
                    num = num + g_BU[3][l];
                }

                // Update the minimum number and the coin values if needed.
                if (num < min) {
                    min = num;
                    C3 = j;
                    C4 = k;
                }
            }
        }
    }
    t = (GetTime() - t) / (R * 99 * 3916);

    printf("  DP bottom-up:  ");
    printf("{%d, %d, %d, %d} ", Coins[0], Coins[1], C3, C4);
    printf("average is %.5lf, ", min / 99);
    printf("CPU time: %11g sec\n", t);
}

void Initialize(void)
{
    int i; // Loop index.

    // Initialize the table for DP top-down.
    for (i = 0; i < 99; i++) {
        g_TD[0][i] = i + 1;
        g_TD[1][i] = 0;
        g_TD[2][i] = 0;
        g_TD[3][i] = 0;
    }
}
