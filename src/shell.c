#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <unistd.h>
#include <limits.h>
#include <parse.h>
#define HOST_NAME_MAX 255

int main(void) {
    char command[1024];
    const char *username;
    char hostname[HOST_NAME_MAX + 1];   // buffer
    char cwd[PATH_MAX];    // buffer

    while(1) {   // infinite loop
        // get username
        username = getenv("USER");
        if (!username) username = "unknown";

        // get hostname
        if (gethostname(hostname, sizeof(hostname)) == -1) {
            perror("gethostname");
            strncpy(hostname, "unknown", sizeof(hostname));
            hostname[sizeof(hostname) - 1] = '\0';
        }

        if (!getcwd(cwd, sizeof(cwd))) {
            perror("getcwd");
            strncpy(cwd, "?", sizeof(cwd));
            cwd[sizeof(cwd) - 1] = '\0';
        }

        printf("%s@%s:%s$ ", username, hostname, cwd);
        fflush(stdout);     // forces buffered output to appear asap

        if (!fgets(command, sizeof(command), stdin)) {
            putchar('\n');
            break;
        }

        // exit the shell if user types "exit"
        command[strcspn(command, "\n")] = '\0';
        if (strcmp(command, "exit") == 0) break;
    }
    return 0;
}