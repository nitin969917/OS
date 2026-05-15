#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

/* 
===========================================================================
Q8 (Set A): Producer-Consumer (Bakery Problem)
===========================================================================
*/
sem_t empty, full;
pthread_mutex_t mutex;
int buffer[5], in = 0, out = 0;

void* producer(void* arg) {
    for(int i = 0; i < 5; i++) {
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);
        buffer[in] = i + 1;
        printf("Baker: Baked item %d at shelf %d\n", buffer[in], in);
        in = (in + 1) % 5;
        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        usleep(100000);
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    for(int i = 0; i < 2; i++) { // Each customer eats 2 items
        sem_wait(&full);
        pthread_mutex_lock(&mutex);
        int item = buffer[out];
        printf("Customer %d: Consumed item %d from shelf %d\n", id, item, out);
        out = (out + 1) % 5;
        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        usleep(200000);
    }
    return NULL;
}

void solveSetA() {
    printf("\n--- Set A: Producer-Consumer (Bakery) ---\n");
    sem_init(&empty, 0, 5);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    
    pthread_t b, c[3];
    int ids[] = {1, 2, 3};
    pthread_create(&b, NULL, producer, NULL);
    for(int i = 0; i < 3; i++) pthread_create(&c[i], NULL, consumer, &ids[i]);
    
    pthread_join(b, NULL);
    for(int i = 0; i < 3; i++) pthread_join(c[i], NULL);
}

/* 
===========================================================================
Q8 (Set B): Dining Philosophers (Safe Resource Acquisition)
===========================================================================
*/
pthread_mutex_t forks[3];

void* philosopher(void* arg) {
    int id = *(int*)arg;
    for(int i = 0; i < 1; i++) {
        printf("Philosopher %d is thinking\n", id);
        
        // Deadlock Prevention: One philosopher picks right fork first
        if(id == 2) {
            pthread_mutex_lock(&forks[(id+1)%3]);
            pthread_mutex_lock(&forks[id]);
        } else {
            pthread_mutex_lock(&forks[id]);
            pthread_mutex_lock(&forks[(id+1)%3]);
        }

        printf("Philosopher %d is eating\n", id);
        sleep(1);

        pthread_mutex_unlock(&forks[id]);
        pthread_mutex_unlock(&forks[(id+1)%3]);
        printf("Philosopher %d finished eating\n", id);
    }
    return NULL;
}

void solveSetB() {
    printf("\n--- Set B: Dining Philosophers ---\n");
    pthread_t ph[3];
    int ids[] = {0, 1, 2};
    for(int i = 0; i < 3; i++) pthread_mutex_init(&forks[i], NULL);
    for(int i = 0; i < 3; i++) pthread_create(&ph[i], NULL, philosopher, &ids[i]);
    for(int i = 0; i < 3; i++) pthread_join(ph[i], NULL);
}

/* 
===========================================================================
Q8 (Set C): Readers-Writers (Journalist & Editors)
===========================================================================
*/
sem_t write_lock, r_mutex;
int reader_count = 0;

void* writer(void* arg) {
    for(int i = 0; i < 2; i++) {
        sem_wait(&write_lock);
        printf("Journalist is writing...\n");
        sleep(1);
        sem_post(&write_lock);
        usleep(500000);
    }
    return NULL;
}

void* reader(void* arg) {
    int id = *(int*)arg;
    for(int i = 0; i < 2; i++) {
        sem_wait(&r_mutex);
        reader_count++;
        if(reader_count == 1) sem_wait(&write_lock); // First reader locks writer
        sem_post(&r_mutex);

        printf("Editor %d is reading (Total: %d)\n", id, reader_count);
        usleep(300000);

        sem_wait(&r_mutex);
        reader_count--;
        if(reader_count == 0) sem_post(&write_lock); // Last reader unlocks writer
        sem_post(&r_mutex);
        usleep(400000);
    }
    return NULL;
}

void solveSetC() {
    printf("\n--- Set C: Readers-Writers ---\n");
    sem_init(&write_lock, 0, 1);
    sem_init(&r_mutex, 0, 1);
    pthread_t w, r[2];
    int ids[] = {1, 2};
    pthread_create(&w, NULL, writer, NULL);
    for(int i = 0; i < 2; i++) pthread_create(&r[i], NULL, reader, &ids[i]);
    
    pthread_join(w, NULL);
    for(int i = 0; i < 2; i++) pthread_join(r[i], NULL);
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
1. Save as 'ipc_problems.c'.
2. Compile:
   gcc ipc_problems.c -o ipc -lpthread
3. Run:
   ./ipc

EXAM LOGIC TO REMEMBER:
- Producer-Consumer: Use 'empty' (start at N) and 'full' (start at 0) semaphores.
- Dining Philosophers: To prevent deadlock, ensure at least one person picks 
  forks in a different order (e.g., right then left).
- Readers-Writers: The FIRST reader locks the writer; the LAST reader unlocks it.
===========================================================================
*/