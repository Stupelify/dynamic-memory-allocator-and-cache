///////////////////////////////////////////////////////////////////////////////
// Main File:        my_div0_handler.c
// This File:        my_div0_handler.c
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
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>

int Operations = 0; // Counting successful divisions
// Handles divide-by-zero errors (SIGFPE)
void handler_SIGFPE(int signum) {
    printf("Error: a division by 0 operation was attempted.\n");
    printf("Total no. of operations successfully completed: %i\n", Operations);
    printf("The program is going to be terminated.\n");
    exit(0);
}
// Handles Ctrl+C (SIGINT)
void handler_SIGINT(int signum) {
    printf("\nTotal no. of operations successfully completed: %i\n", Operations);
    printf("The program is going to be terminated.\n");
    exit(0);
}

int main() {
    char buffer[100];
    int num2;
    int num1;
    // Register SIGFPE handler
    struct sigaction sa;
    memset(&sa,0,sizeof(sa));
    sa.sa_handler = handler_SIGFPE;
    if (sigaction(SIGFPE,&sa,NULL) != 0){
        printf("Error binding SIGFPE handler\n");
        exit(1);
    }
    struct sigaction int_sa;
    memset(&int_sa, 0, sizeof(int_sa));
    int_sa.sa_handler = handler_SIGINT;
    if (sigaction(SIGINT, &int_sa, NULL) != 0) {
        printf("Error building SIGINT handler\n");
        exit(1);
    }
    while (1) {
        printf("Enter first integer: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input. Exiting...\n");
            break;
        }
        num1 = atoi(buffer);
        printf("Enter second integer: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Error reading input. Exiting...\n");
            break;
        }
        num2 = atoi(buffer);
        int remainder = num1 % num2;
        int qtnt = num1 / num2;
        printf("%d / %d is %d with a remainder of %d\n", num1, num2, qtnt, remainder);
        Operations++;
    }
    printf("Total successful divisions: %d\n", Operations);
    return 0;
}