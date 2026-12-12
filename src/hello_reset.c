/* hello_reset: a C client for /dev/hello. Asks it to restore the default message with devctl(),
 * first from a read-only open (must be refused), then from a read-write open, and prints the result. */
#include "hello_devctl.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    int fd = open("/dev/hello", O_RDONLY);
    if (fd == -1) { perror("open /dev/hello"); return EXIT_FAILURE; }
    int err = devctl(fd, DCMD_HELLO_RESET, NULL, 0, NULL); /* returns an errno value, not -1 */
    close(fd);
    if (err == EOK) { printf("codelab: reset accepted on a read-only open\n"); return EXIT_FAILURE; }
    printf("codelab: reset refused on a read-only open: %s\n", strerror(err));

    fd = open("/dev/hello", O_RDWR);
    if (fd == -1) { perror("open /dev/hello"); return EXIT_FAILURE; }
    err = devctl(fd, DCMD_HELLO_RESET, NULL, 0, NULL);
    if (err != EOK) { fprintf(stderr, "devctl: %s\n", strerror(err)); close(fd); return EXIT_FAILURE; }

    char buf[64];
    ssize_t n = read(fd, buf, sizeof buf - 1); /* read() goes to the same server as devctl() */
    close(fd);
    if (n < 0) { perror("read /dev/hello"); return EXIT_FAILURE; }
    buf[n] = '\0';
    buf[strcspn(buf, "\n")] = '\0';
    printf("codelab: reset: %s\n", buf);
    return EXIT_SUCCESS;
}
