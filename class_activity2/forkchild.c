#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();  // create child process

    if (pid < 0) {
        // fork failed
        perror("fork failed");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("This is the child process. Running ls...\n");

        // Run `ls` using exec
        execlp("ls", "ls", "-l", NULL);

        // If exec fails
        perror("exec failed");
        return 1;
    }
    else {
        // Parent process
        printf("This is the parent process. Waiting for child...\n");
        wait(NULL);
        printf("Child process finished!\n");
    }

    return 0;
}

