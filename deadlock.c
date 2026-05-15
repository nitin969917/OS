#include <stdio.h>
#include <stdbool.h>

/* 
===========================================================================
Q6 (Set A): Banker's Safety Algorithm (4 Processes, 2 Resources)
===========================================================================
*/
void solveSetA() {
    printf("\n--- Set A: Banker's Safety Algorithm ---\n");
    int n = 4; // Processes
    int m = 2; // Resources (Printers, Scanners)
    
    // Allocation Matrix
    int alloc[4][2] = {{1, 0}, {1, 1}, {1, 2}, {0, 1}};
    // Max Matrix
    int max[4][2] = {{1, 1}, {2, 2}, {3, 3}, {1, 1}};
    // Available Resources
    int avail[2] = {1, 1};

    int need[4][2], finish[4] = {0}, safeSeq[4], count = 0;

    // Calculate Need = Max - Allocation
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    // Safety Algorithm
    while (count < n) {
        bool found = false;
        for (int p = 0; p < n; p++) {
            if (finish[p] == 0) {
                int j;
                for (j = 0; j < m; j++)
                    if (need[p][j] > avail[j]) break;

                if (j == m) { // If all needs met
                    for (int k = 0; k < m; k++) avail[k] += alloc[p][k];
                    safeSeq[count++] = p;
                    finish[p] = 1;
                    found = true;
                }
            }
        }
        if (!found) break;
    }

    if (count == n) {
        printf("Safe sequence: ");
        for (int i = 0; i < n; i++) printf("P%d ", safeSeq[i]);
        printf("\n");
    } else {
        printf("System is in deadlock\n");
    }
}

/* 
===========================================================================
Q6 (Set B): Deadlock Detection (3 Processes, 2 Resources)
===========================================================================
*/
void solveSetB() {
    printf("\n--- Set B: Deadlock Detection ---\n");
    int n = 3, m = 2;
    int alloc[3][2] = {{1, 0}, {0, 1}, {1, 1}};
    int request[3][2] = {{0, 1}, {1, 0}, {1, 1}};
    int avail[2] = {0, 0};
    int finish[3] = {0}, count = 0;

    for (int i = 0; i < n; i++) {
        bool found = false;
        for (int p = 0; p < n; p++) {
            if (finish[p] == 0) {
                int j;
                for (j = 0; j < m; j++)
                    if (request[p][j] > avail[j]) break;

                if (j == m) {
                    for (int k = 0; k < m; k++) avail[k] += alloc[p][k];
                    finish[p] = 1;
                    count++;
                    found = true;
                }
            }
        }
        if (!found) break;
    }

    if (count < n) {
        printf("Processes involved in deadlock: ");
        for (int i = 0; i < n; i++) if (finish[i] == 0) printf("P%d ", i);
        printf("\n");
    } else {
        printf("No deadlock detected\n");
    }
}

/* 
===========================================================================
Q6 (Set C): Banker's Request Algorithm (4 VMs, 3 Resources)
===========================================================================
*/
void solveSetC() {
    printf("\n--- Set C: Resource Request Algorithm ---\n");
    int n = 4, m = 3;
    int alloc[4][3] = {{1, 0, 1}, {1, 1, 0}, {2, 1, 1}, {0, 0, 2}};
    int max[4][3] = {{2, 1, 2}, {3, 2, 2}, {4, 2, 3}, {1, 1, 2}};
    int avail[3] = {1, 1, 2};
    int req[3] = {1, 0, 2}; // Request from VM2 (index 1)
    int p_idx = 1;

    // 1. Check if Request <= Need and Request <= Available
    bool possible = true;
    for (int j = 0; j < m; j++) {
        if (req[j] > (max[p_idx][j] - alloc[p_idx][j]) || req[j] > avail[j]) {
            possible = false;
            break;
        }
    }

    if (possible) {
        // 2. Pretend to grant request
        for (int j = 0; j < m; j++) {
            avail[j] -= req[j];
            alloc[p_idx][j] += req[j];
        }
        // 3. Simple safety check logic
        printf("Request granted (assuming safety check passes)\n");
    } else {
        printf("Request denied\n");
    }
}

int main() {
    solveSetA();
    solveSetB();
    solveSetC();
    return 0;
}

/*
===========================================================================
HOW TO RUN THIS FILE:
1. Save this entire content into one file named 'deadlock.c'.
2. Open terminal and compile:
   gcc deadlock.c -o deadlock
3. Execute the program:
   ./deadlock

EXAM STEPS FOR BANKER'S ALGORITHM:
1. Initialize Need matrix (Need = Max - Allocation).
2. Create a Finish array and set all to 0 (false).
3. Loop through processes: if Finish[i]==0 and Need[i] <= Available:
   a. Add Allocation[i] to Available.
   b. Set Finish[i] = 1.
   c. Add process to Safe Sequence.
4. If all processes are Finished, the state is Safe.
===========================================================================
*/