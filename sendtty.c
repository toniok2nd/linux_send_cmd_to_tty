// gcc -Wall -Wextra -o sendtty sendtty.c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s /dev/pts/N \"command\\n\"\n", argv[0]);
        return 1;
    }
    const char *tty = argv[1];
    const char *cmd = argv[2];
    
    printf("Target TTY: %s\n", tty);
    printf("Command: '%s' (length: %zu)\n", cmd, strlen(cmd));
    
    int fd = open(tty, O_RDWR);
    if (fd < 0) { 
        perror("open"); 
        return 1; 
    }

    printf("Injecting characters:\n");
    for (size_t i = 0; i < strlen(cmd); i++) {
        printf("  [%zu] '%c' (0x%02x)\n", i, cmd[i], (unsigned char)cmd[i]);
        if (ioctl(fd, TIOCSTI, &cmd[i]) < 0) {
            perror("TIOCSTI");
            close(fd);
            return 1;
        }
    }
    close(fd);
    return 0;
}

// to execute
// sudo ./sendtty /proc/26862/fd/0 "$(printf 'ls\n\r')"
