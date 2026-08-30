///////////////////////////////////////////////////////////////////////////////
// Main File:        send_signal.c
// This File:        send_signal.c
// Semester:         CS 354 Lecture 001 Spring 2025
// Grade Group:      gg04
// Instructor:       Mahmood
//
// Author:           Harshit Goyal
// Email:            hgoyal7@wisc.edu
// CS Login:         hgoyal
//
//////////////////// REQUIRED -- OTHER SOURCES OF HELP /////////////////////////
// Persons:         None
//
// Online Sources:  None
//
// AI chats:        None
//
///////////////////////////////////////////////////////////////////////////////
// Copyright 2021-25 Deb Deppeler
// Posting or sharing this file is prohibited, including any changes/additions.
// Shared with permission: Hina Mahmood (Spring 2025)
// We have provided comments and structure for this program to help you get
// started. Later programs will not provide the same level of commenting,
// rather you will be expected to add same level of comments to your work.
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Checking for correct number of arguments
    if (argc != 3) {
        printf("Usage: send_signal -u <pid> to send SIGUSR1\n");
        printf("       send_signal -i <pid> to send SIGINT\n");
        exit(1);
    }
    char *option = argv[1];
    pid_t pid = atoi(argv[2]);
    // Send SIGUSR1
    if (strcmp(option, "-u") == 0) {
        if (kill(pid, SIGUSR1) == -1) {
            perror("Error in sending SIGUSR1");
            return 1;
        }
    }
    // Send SIGINT
    else if (strcmp(option, "-i") == 0) {
        if (kill(pid, SIGINT) == -1) {
            perror("Error in sending SIGINT");
            return 1;
        }
    }
    // Invalid option
    else {
        printf("Usage: send_signal -u <pid> to send SIGUSR1\n");
        printf("       send_signal -i <pid> to send SIGINT\n");
        exit(1);
    }
    return 0;
}