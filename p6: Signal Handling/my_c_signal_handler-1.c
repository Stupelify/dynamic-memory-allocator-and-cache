////////////////////////////////////////////////////////////////////////////////
// Main File:        my_c_signal_handler.c
// This File:        my_c_signal_handler.c
// Semester:         CS 354 Lecture 001 Spring 2025
// Grade Group:      gg04
// Instructor:       Mahmood
//
// Author:           Harshit Goyal
// Email:            hgoyal7@wisc.edu
// CS Login:         hgoyal
//
//////////////////// REQUIRED -- OTHER SOURCES OF HELP /////////////////////////
// Persons:          None
//
// Online sources:   None
//
// AI chats:         None
//
///////////////////////////////////////////////////////////////////////////////
// Copyright 2021-25 Deb Deppeler
// Posting or sharing this file is prohibited, including any changes/additions.
// Shared with permission: Hina Mahmood (Spring 2025)
// We have provided comments and structure for this program to help you get
// started. Later programs will not provide the same level of commenting,
// rather you will be expected to add same level of comments to your work.
////////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include <time.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

int counter_sigusr1 = 0;
int sec_count = 3;
// Handles SIGALRM: prints PID and current time, resets alarm
void handler_SIGALRM(){
    pid_t pid = getpid();
    printf("PID: %d ", pid);
    time_t current_time = time(NULL);
    if (current_time == -1) {
        printf("Error in fetching the current time\n");
        exit(1);
    }
    struct tm *local_time = localtime(&current_time);
    if (local_time == NULL) {
        printf("Error converting time to local_time\n");
        exit(1);
    }
    printf("CURRENT TIME: %s", asctime(local_time));
    alarm(sec_count);
}
// Handles SIGUSR1: increments counter
void handler_SIGUSR1(int signum) {
    counter_sigusr1=counter_sigusr1+1;
    printf("Received SIGUSR1 user signal 1 counted.\n");
}
// Handles SIGINT: prints counter and exits
void handler_SIGINT(int signum) {
    printf("\nSIGINT handled.\n");
    printf("SIGUSR1 was handled %i times. Exiting now\n", counter_sigusr1);
    exit(0);
}
int main(){
    alarm(sec_count);
    // SIGALRM setup
    struct sigaction sa;
    memset(&sa,0,sizeof(sa));
    sa.sa_handler = handler_SIGALRM;
    if (sigaction(SIGALRM,&sa,NULL) != 0){
        printf("Error binding SIGALRM handler\n");
        exit(1);
    }
    struct sigaction sa_user1;
    memset(&sa_user1, 0, sizeof(sa_user1));
    sa_user1.sa_handler = handler_SIGUSR1;
    if (sigaction(SIGUSR1, &sa_user1, NULL) != 0) {
        printf("Error building SIGUSR1 handler\n");
        exit(1);
    }

    struct sigaction int_sa;
    memset(&int_sa, 0, sizeof(int_sa));
    int_sa.sa_handler = handler_SIGINT;
    if (sigaction(SIGINT, &int_sa, NULL) != 0) {
        printf("Error building the SIGINT handler\n");
        exit(1);
    }

    printf("PID and current time:prints every 3 seconds.\n");
    printf("Type Ctrl-C to end the program.\n");

    while (1>0){}
}