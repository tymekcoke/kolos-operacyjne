#include <stdio.h>      // printf, perror
#include <stdlib.h>     // exit, atoi
#include <unistd.h>     // fork, getpid, getppid
#include <sys/wait.h>   // wait, waitpid, WIFEXITED, WEXITSTATUS
#include <pthread.h> // watki

int main(int argc, char *argv[]){
    if (argc < 2) {
        printf("Tworzymy %d", argc);
        return 1;
    }

     int x = atoi(argv[1]);   // zamiana tekstu na int

     printf("x = %d\n", x);

     for (int i = 0; i < x; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            printf("Błąd fork()");
            return 2;
        }

        if (pid == 0) {
            printf("PID dziecka %d | PPID rodzica %d\n", getpid(), getppid());
            exit(i+1);
        }
     }

     for (int i = 0; i < x; i++) {
        int status;
        pid_t pid = wait(&status);

        if (WIFEXITED(status)) { // Najpierw sprawdzamy czy sie udalo
            int exit_code = WEXITSTATUS(status); // Potem exit code
            printf("Proces %d zakonczyl sie z kodem %d\n", pid, exit_code);
        }
     }

     printf("Wszystki procesy zakończone");
     return 0;
}
