#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/wait.h>

/* 
===========================================================================
Q7 (Set A): System V Shared Memory (Weather Sensor)
===========================================================================
*/
void solveSetA() {
    printf("\n--- Set A: System V Shared Memory (Weather) ---\n");
    int shmid = shmget(IPC_PRIVATE, 5 * sizeof(int), 0666 | IPC_CREAT);
    
    if (fork() == 0) { // Writer Process
        int *temp = (int*)shmat(shmid, NULL, 0);
        int values[] = {25, 28, 30, 32, 27};
        for(int i = 0; i < 5; i++) {
            temp[i] = values[i];
            printf("Sensor: Writing Temp %d\n", temp[i]);
        }
        shmdt(temp);
        exit(0);
    } else { // Reader Process
        wait(NULL); // Wait for writer
        int *temp = (int*)shmat(shmid, NULL, 0);
        printf("Display: Readings received: ");
        for(int i = 0; i < 5; i++) printf("%d ", temp[i]);
        printf("\n");
        shmdt(temp);
        shmctl(shmid, IPC_RMID, NULL); // Destroy memory
    }
}

/* 
===========================================================================
Q7 (Set B): System V Shared Memory (Stock Counter)
===========================================================================
*/
void solveSetB() {
    printf("\n--- Set B: System V Shared Memory (Stock) ---\n");
    int shmid = shmget(IPC_PRIVATE, sizeof(int), 0666 | IPC_CREAT);
    
    if (fork() == 0) { // Writer
        int *price = (int*)shmat(shmid, NULL, 0);
        *price = 100;
        for(int i = 0; i < 5; i++) {
            (*price)++;
            printf("Price-Update: New Price %d\n", *price);
            usleep(100000); 
        }
        shmdt(price);
        exit(0);
    } else { // Reader
        int *price = (int*)shmat(shmid, NULL, 0);
        for(int i = 0; i < 5; i++) {
            printf("Monitoring: Current Price %d\n", *price);
            usleep(100000);
        }
        wait(NULL);
        shmdt(price);
        shmctl(shmid, IPC_RMID, NULL);
    }
}

/* 
===========================================================================
Q7 (Set C): POSIX Shared Memory (Game Score)
===========================================================================
*/
void solveSetC() {
    printf("\n--- Set C: POSIX Shared Memory (Game) ---\n");
    const char* name = "/game_score";
    int shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(int));

    if (fork() == 0) { // Writer
        int *score = mmap(0, sizeof(int), PROT_WRITE, MAP_SHARED, shm_fd, 0);
        int updates[] = {100, 200, 300};
        for(int i = 0; i < 3; i++) {
            *score = updates[i];
            printf("Game Engine: Score updated to %d\n", *score);
            sleep(1);
        }
        munmap(score, sizeof(int));
        exit(0);
    } else { // Reader
        int *score = mmap(0, sizeof(int), PROT_READ, MAP_SHARED, shm_fd, 0);
        for(int i = 0; i < 3; i++) {
            sleep(1);
            printf("Leaderboard UI: Current Score is %d\n", *score);
        }
        wait(NULL);
        munmap(score, sizeof(int));
        shm_unlink(name); // Remove segment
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
1. Save as 'shared_memory.c'.
2. Compile:
   gcc shared_memory.c -o shm -lrt
   (Note: -lrt is required for POSIX shm_open in Set C)
3. Run:
   ./shm

EXAM KEYWORDS:
- System V: shmget (Create), shmat (Attach), shmdt (Detach), shmctl (Destroy).
- POSIX: shm_open (Open), ftruncate (Set Size), mmap (Map to memory).
===========================================================================
*/