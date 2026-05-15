#include <stdio.h>
#include <stdlib.h>

/* 
===========================================================================
Q9 (Set A): SSTF (Shortest Seek Time First)
===========================================================================
*/
void solveSetA() {
    printf("\n--- Set A: SSTF Disk Scheduling ---\n");
    int req[] = {98, 183, 37, 122, 14, 124, 65, 67};
    int n = 8, head = 53, total_move = 0;
    int visited[8] = {0};

    printf("Service Order: %d", head);
    for(int i = 0; i < n; i++) {
        int min_dist = 10000, index = -1;
        for(int j = 0; j < n; j++) {
            if(!visited[j]) {
                int dist = abs(req[j] - head);
                if(dist < min_dist) {
                    min_dist = dist;
                    index = j;
                }
            }
        }
        visited[index] = 1;
        total_move += min_dist;
        head = req[index];
        printf(" -> %d", head);
    }
    printf("\nTotal Head Movement: %d\n", total_move);
}

/* 
===========================================================================
Q9 (Set B): SCAN (Elevator) Algorithm
===========================================================================
*/
void solveSetB() {
    printf("\n--- Set B: SCAN (Elevator) Scheduling ---\n");
    int req[] = {176, 79, 34, 60, 92, 11, 41, 114};
    int n = 8, head = 50, total_move = 0, max_track = 199;

    // Sort requests
    for(int i=0; i<n; i++) {
        for(int j=i+1; j<n; j++) {
            if(req[i] > req[j]) {
                int temp = req[i]; req[i] = req[j]; req[j] = temp;
            }
        }
    }

    printf("Service Order: %d", head);
    // Move towards higher tracks
    for(int i=0; i<n; i++) {
        if(req[i] >= head) {
            total_move += abs(req[i] - head);
            head = req[i];
            printf(" -> %d", head);
        }
    }
    // Reach the end of disk
    total_move += abs(max_track - head);
    head = max_track;
    printf(" -> %d", head);

    // Reverse direction
    for(int i=n-1; i>=0; i--) {
        if(req[i] < 50) { // Logic based on initial head 50
            total_move += abs(req[i] - head);
            head = req[i];
            printf(" -> %d", head);
        }
    }
    printf("\nTotal Head Movement: %d\n", total_move);
}

/* 
===========================================================================
Q9 (Set C): C-SCAN (Circular SCAN) Algorithm
===========================================================================
*/
void solveSetC() {
    printf("\n--- Set C: C-SCAN Scheduling ---\n");
    int req[] = {55, 58, 39, 18, 90, 160, 150, 38, 184};
    int n = 9, head = 100, total_move = 0, max_track = 199;

    // Sort
    for(int i=0; i<n; i++) {
        for(int j=i+1; j<n; j++) {
            if(req[i] > req[j]) {
                int temp = req[i]; req[i] = req[j]; req[j] = temp;
            }
        }
    }

    printf("Service Order: %d", head);
    // Move towards lower tracks (per question prompt)
    for(int i=n-1; i>=0; i--) {
        if(req[i] < head) {
            total_move += abs(req[i] - head);
            head = req[i];
            printf(" -> %d", head);
        }
    }
    // Jump to the other end
    total_move += abs(head - 0); // To start
    total_move += max_track;     // Jump to 199
    printf(" -> 0 (JUMP) -> 199");
    head = max_track;

    for(int i=n-1; i>=0; i--) {
        if(req[i] > 100) {
            total_move += abs(req[i] - head);
            head = req[i];
            printf(" -> %d", head);
        }
    }
    printf("\nTotal Head Movement (including jump): %d\n", total_move);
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
1. Save as 'disk_scheduling.c'.
2. Compile:
   gcc disk_scheduling.c -o disk
3. Run:
   ./disk

EXAM LOGIC TIPS:
- SSTF: Always pick the track with the smallest |Current - Next| value.
- SCAN: Go all the way to the disk boundary (0 or 199) before reversing.
- C-SCAN: Go to the boundary, jump immediately to the opposite boundary 
  (count the jump distance!), and continue in the same direction.
===========================================================================
*/