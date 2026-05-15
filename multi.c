// thread_sum.c
#include <stdio.h>
#include <pthread.h>

int arr[100];
int partial_sums[4] = {0};

// Function executed by each thread
void* sum_array(void* arg) {
    int thread_id = *(int*)arg;
    int start = thread_id * 25;
    int end = start + 25;

    for (int i = start; i < end; i++) {
        partial_sums[thread_id] += arr[i];
    }
    return NULL;
}

int main() {
    pthread_t threads[4];
    int thread_ids[4];

    // 1. Initialize array with values 1 to 100
    for (int i = 0; i < 100; i++) {
        arr[i] = i + 1;
    }

    // 2. Create 4 threads
    for (int i = 0; i < 4; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, sum_array, &thread_ids[i]);
    }

    // 3. Wait for all threads to finish (Join)
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // 4. Combine results
    int total_sum = 0;
    for (int i = 0; i < 4; i++) {
        total_sum += partial_sums[i];
    }

    printf("Total Sum of 1 to 100 is: %d\n", total_sum);
    return 0;
}
// Compile
// Link pthread library
// gcc thread_sum.c -o thread_sum -lpthread
// 2
// Run
// Execute program
// ./thread_sum


// mutex_test.c
#include <stdio.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t lock;

// Function to increment counter
void* increment(void* arg) {
    for (int i = 0; i < 5000; i++) {
        // --- CRITICAL SECTION START ---
        // To demonstrate race condition, comment out the lock/unlock lines
        pthread_mutex_lock(&lock); 
        
        counter++;
        
        pthread_mutex_unlock(&lock);
        // --- CRITICAL SECTION END ---
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create 2 threads
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, increment, NULL);

    // Wait for threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final Counter Value: %d\n", counter);

    // Clean up
    pthread_mutex_destroy(&lock);

    return 0;
}
// gcc mutex_test.c -o mutex_test -lpthread
// ./mutex_test

//news.c
#include <stdio.h>
#include <pthread.h>
#include <unistd.h> // For usleep

pthread_mutex_t lock;
int use_mutex = 0; // Set to 1 to see serialized output

void* fetch_news(void* arg) {
    char* name = (char*)arg;

    if (use_mutex) pthread_mutex_lock(&lock);

    for (int i = 1; i <= 5; i++) {
        printf("%s: Headline #%d\n", name, i);
        usleep(100000); // Small delay (100ms)
    }

    if (use_mutex) pthread_mutex_unlock(&lock);
    
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;
    pthread_mutex_init(&lock, NULL);

    printf("--- Starting News Fetch ---\n");

    // Create 3 threads with different source names
    pthread_create(&t1, NULL, fetch_news, "BBC");
    pthread_create(&t2, NULL, fetch_news, "CNN");
    pthread_create(&t3, NULL, fetch_news, "Reuters");

    // Wait for all to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}

// Save File
// Step 1
// Save the code as news.c.
// 2
// Compile
// Step 2
// gcc news.c -o news -lpthread
// 3
// Run
// Step 3
// ./news