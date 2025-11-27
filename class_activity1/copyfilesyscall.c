#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

int main() {
    int src, dest;
    ssize_t bytesRead;
    char buffer[BUFFER_SIZE];

    // Open source file
    src = open("result.txt", O_RDONLY);
    if (src < 0) {
        perror("Error opening result.txt");
        exit(1);
    }

    // Open/create destination file
    dest = open("copyresult.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest < 0) {
        perror("Error opening copyresult.txt");
        close(src);
        exit(1);
    }

    // Copy loop
    while ((bytesRead = read(src, buffer, BUFFER_SIZE)) > 0) {
        if (write(dest, buffer, bytesRead) != bytesRead) {
            perror("Write error");
            close(src);
            close(dest);
            exit(1);
        }
    }

    if (bytesRead < 0) {
        perror("Read error");
    }

    // Close files
    close(src);
    close(dest);

    return 0;
}
