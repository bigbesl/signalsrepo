#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

volatile int signal_received = 0;
volatile int alarm_count = 0;
time_t start_time;

void alarm_handler(int signum) {
    (void)signum;  // Silence unused parameter warning
    printf("Hello World!\n");
    signal_received = 1;
    alarm_count++;
}

void sigint_handler(int signum) {
    (void)signum;  // Silence unused parameter warning
    
    time_t end_time = time(NULL);
    double total_time = difftime(end_time, start_time);
    
    printf("\nProgram execution time: %.2f seconds\n", total_time);
    printf("Total alarms delivered: %d\n", alarm_count);
    exit(0);
}

int main(int argc, char * argv[]) {
    (void)argc;    // Silence unused parameter warning
    (void)argv;    // Silence unused parameter warning
    
    start_time = time(NULL);
    
    // Register signal handlers
    signal(SIGALRM, alarm_handler);
    signal(SIGINT, sigint_handler);
    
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