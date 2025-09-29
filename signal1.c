#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile int signal_received = 0;

void handler(int signum) {
    (void)signum;  // Silence unused parameter warning
    printf("Hello World!\n");
    signal_received = 1;
}

int main(int argc, char * argv[]) {
    (void)argc;    // Silence unused parameter warning
    (void)argv;    // Silence unused parameter warning
    
    signal(SIGALRM, handler);
    alarm(5);
    
    while(1) {
        if (signal_received) {
            printf("Turing was right!\n");
            exit(0);
        }
    };
}