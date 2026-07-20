#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define NUM_CHILDREN 3
#define TIMEOUT 5

int main() {
    pid_t children[NUM_CHILDREN];

    for (int i = 0; i < NUM_CHILDREN; i++) {
        children[i] = fork();

        if (children[i] < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (children[i] == 0) {
            printf("Child %d (PID: %d) started\n", i + 1, getpid());

            if (i == 1) {
                // Simulate an unresponsive child
                while (1)
                    sleep(1);
            } else {
                sleep(2);
                printf("Child %d completed\n", i + 1);
                exit(0);
            }
        }
    }

    // Parent monitors children
    for (int i = 0; i < NUM_CHILDREN; i++) {
        sleep(TIMEOUT);

        int status;
        pid_t result = waitpid(children[i], &status, WNOHANG);

        if (result == 0) {
            printf("Child %d (PID %d) is unresponsive. Terminating...\n",
                   i + 1, children[i]);

            kill(children[i], SIGKILL);

            // Reap the terminated child
            waitpid(children[i], &status, 0);
        }
        else if (result == children[i]) {
            printf("Child %d exited normally.\n", i + 1);
        }
    }

    printf("All child processes handled.\n");
    return 0;
}
