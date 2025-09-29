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
    
    while(1) {
        alarm(5);
        while(!signal_received) {
            // Busy wait for signal
        };
        printf("Turing was right!\n");
        signal_received = 0;
    };
    
    return 0;
}