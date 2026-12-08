#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void childTask(int i) {
    char name[100];

    printf("Child %d - Enter your name: ", i);
    scanf("%99s", name);

    printf("Child %d - Your name is %s\n", i, name);
}

int main() {
    for(int i = 1; i <= 4; i++) {
        pid_t pid = fork();

        if(pid == 0) {
            childTask(i);
            exit(0);
        }
        else if(pid > 0) {
            wait(NULL);
        }
        else {
            perror("fork");
            exit(1);
        }
    }

    printf("Job is done\n");

    return 0;
}
