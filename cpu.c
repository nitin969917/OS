//fcfs
#include <stdio.h>

int main() {
    int n = 5;
    int pid[] = {1, 2, 3, 4, 5};
    int at[] = {0, 1, 2, 3, 4}; // Arrival Times
    int bt[] = {6, 4, 2, 3, 1}; // Burst Times
    int wt[5], tat[5], ct[5];
    float total_wt = 0;

    // 1. Calculate Completion Time (CT)
    ct[0] = at[0] + bt[0];
    for(int i = 1; i < n; i++) {
        // If CPU is idle, wait until process arrives
        if (at[i] > ct[i-1]) ct[i] = at[i] + bt[i];
        else ct[i] = ct[i-1] + bt[i];
    }

    // 2. Calculate TAT and WT
    for(int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i]; // Turnaround = Completion - Arrival
        wt[i] = tat[i] - bt[i];  // Waiting = Turnaround - Burst
        total_wt += wt[i];
    }

    // 3. Print Results
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage Waiting Time: %.2f\n", total_wt / n);

    // 4. Gantt Chart
    printf("\nGantt Chart:\n");
    for(int i = 0; i < n; i++) printf("-------");
    printf("\n|");
    for(int i = 0; i < n; i++) printf("  P%d  |", pid[i]);
    printf("\n");
    for(int i = 0; i < n; i++) printf("-------");
    printf("\n");

    return 0;
}

// Save as fcfs.c.
// Compile: gcc fcfs.c -o fcfs
// Run: ./fcfs

//Priority Scheduling (Non-Preemptive)
#include <stdio.h>

int main() {
    int n = 5;
    int pid[] = {1, 2, 3, 4, 5};
    int bt[] = {4, 3, 5, 1, 2}; // Burst Times
    int pr[] = {2, 1, 3, 1, 4}; // Priorities
    int wt[5], tat[5], ct[5];
    float t_wt = 0, t_tat = 0;

    // 1. Sort by Priority (Bubble Sort)
    // If priorities are equal, FCFS is used (order remains same)
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(pr[j] > pr[j+1]) {
                // Swap Priority
                int temp = pr[j]; pr[j] = pr[j+1]; pr[j+1] = temp;
                // Swap Burst Time
                temp = bt[j]; bt[j] = bt[j+1]; bt[j+1] = temp;
                // Swap PID
                temp = pid[j]; pid[j] = pid[j+1]; pid[j+1] = temp;
            }
        }
    }

    // 2. Calculate Times (all arrive at t=0)
    int current_time = 0;
    for(int i = 0; i < n; i++) {
        wt[i] = current_time;
        ct[i] = current_time + bt[i];
        tat[i] = ct[i]; // Since AT=0, TAT = CT
        current_time = ct[i];
        
        t_wt += wt[i];
        t_tat += tat[i];
    }

    printf("PID\tPR\tBT\tWT\tTAT\n");
    for(int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\n", pid[i], pr[i], bt[i], wt[i], tat[i]);

    printf("\nAverage WT: %.2f", t_wt / n);
    printf("\nAverage TAT: %.2f\n", t_tat / n);

    return 0;
}
// Save as priority.c.
// Compile: gcc priority.c -o priority
// Run: ./priority

//Round Robin (Quantum = 3ms)
#include <stdio.h>

int main() {
    int n = 4, tq = 3;
    int pid[] = {1, 2, 3, 4};
    int bt[] = {10, 4, 6, 3};
    int rem_bt[4], ct[4], tat[4];
    int time = 0, completed = 0;

    for(int i = 0; i < n; i++) rem_bt[i] = bt[i];

    // 1. Simulation Loop
    while(completed < n) {
        for(int i = 0; i < n; i++) {
            if(rem_bt[i] > 0) {
                if(rem_bt[i] > tq) {
                    time += tq;
                    rem_bt[i] -= tq;
                } else {
                    time += rem_bt[i];
                    rem_bt[i] = 0;
                    ct[i] = time;
                    completed++;
                    printf("Job J%d finished at %d ms\n", pid[i], ct[i]);
                }
            }
        }
    }

    // 2. Average Turnaround Time
    float total_tat = 0;
    for(int i = 0; i < n; i++) {
        tat[i] = ct[i]; // AT=0
        total_tat += tat[i];
    }

    printf("\nAverage Turnaround Time: %.2f ms\n", total_tat / n);

    return 0;
}

// Save as round_robin.c.
// Compile: gcc round_robin.c -o rr
// Run: ./rr