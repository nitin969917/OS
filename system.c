// copy.c
#include <stdio.h>
#include <fcntl.h>    // For open() and O_RDONLY, O_WRONLY
#include <unistd.h>   // For read(), write(), close()
#include <sys/stat.h> // For stat()

int main() {
    int src, dest;
    char buffer[1024];
    int bytesRead;
    struct stat s1, s2;

    // 1. Open source file
    src = open("source.txt", O_RDONLY);
    if (src == -1) {
        perror("Error opening source file");
        return 1;
    }

    // 2. Open/Create destination file
    // O_CREAT: create if missing, O_TRUNC: clear if exists, 0644: permissions
    dest = open("backup.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest == -1) {
        perror("Error creating backup file");
        close(src);
        return 1;
    }

    // 3. Copy content using a buffer
    while ((bytesRead = read(src, buffer, 1024)) > 0) {
        if (write(dest, buffer, bytesRead) == -1) {
            perror("Error writing to file");
            break;
        }
    }

    // 4. Close files
    close(src);
    close(dest);

    // 5. Verify using stat()
    stat("source.txt", &s1);
    stat("backup.txt", &s2);

    if (s1.st_size == s2.st_size) {
        printf("Backup successful! File sizes match (%ld bytes).\n", s1.st_size);
    } else {
        printf("Backup failed! Sizes do not match.\n");
    }

    return 0;
}
// Create source file
// Manual step
// Create a file named source.txt and type some text inside it.
// 2
// Compile
// Terminal command
// gcc copy.c -o copy
// 3
// Run
// Terminal command
// ./copy

// attendance.c
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    pid_t pid;
    int fd;

    // Create a new process
    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    if (pid == 0) {
        // --- CHILD PROCESS ---
        printf("Child PID: %d, Parent PID: %d\n", getpid(), getppid());
        
        // Open file: Write Only, Create if missing, Append if exists
        fd = open("attendance.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
        char *msg = "Child attended\n";
        write(fd, msg, strlen(msg));
        close(fd);
    } 
    else {
        // --- PARENT PROCESS ---
        // Wait for the child to finish first
        wait(NULL);
        
        printf("Parent PID: %d, Child PID was: %d\n", getpid(), pid);
        
        fd = open("attendance.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
        char *msg = "Parent attended\n";
        write(fd, msg, strlen(msg));
        close(fd);
    }

    return 0;
}
// Compile
// Step 1
// gcc attendance.c -o attendance
// 2
// Run
// Step 2
// ./attendance
// 3
// Check Output File
// Step 3
// cat attendance.log


//pipe_chat.c
#include <stdio.h>
#include <unistd.h>   // For pipe(), fork(), read(), write()
#include <ctype.h>    // For toupper()
#include <string.h>   // For strlen()

int main() {
    int fd[2];        // fd[0] is read-end, fd[1] is write-end
    pid_t pid;
    char buffer[100];

    // 1. Create the pipe before forking
    if (pipe(fd) == -1) {
        perror("Pipe failed");
        return 1;
    }

    // 2. Fork the process
    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    if (pid > 0) {
        // --- PARENT PROCESS (Sender) ---
        close(fd[0]); // Close unused read-end

        char *msg = "Hello from parent";
        printf("Parent sending: %s\n", msg);
        
        write(fd[1], msg, strlen(msg) + 1); // Write to pipe
        close(fd[1]); // Finished writing
    } 
    else {
        // --- CHILD PROCESS (Receiver) ---
        close(fd[1]); // Close unused write-end

        read(fd[0], buffer, sizeof(buffer)); // Read from pipe
        
        printf("Child received (converted): ");
        for (int i = 0; buffer[i] != '\0'; i++) {
            // Convert character by character manually
            putchar(toupper(buffer[i]));
        }
        printf("\n");

        close(fd[0]); // Finished reading
    }

    return 0;
}
// Compile
// Step 1
// gcc pipe_chat.c -o pipe_chat
// 2
// Run
// Step 2
// ./pipe_chat