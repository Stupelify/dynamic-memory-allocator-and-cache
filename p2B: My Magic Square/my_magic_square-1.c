////////////////////////////////////////////////////////////////////////////////
// Main File:        my_magic_square.c
// This File:        my_magic_square.c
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
//////////////////////////// 80 columns wide /////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Copyright 2020 Jim Skrentny
// Posting or sharing this file is prohibited, including any changes/additions.
// Used by permission, CS 354 Spring 2025, Hina Mahmood
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure that represents a magic square
typedef struct {
	int size;           // dimension of the square
	int **magic_square; // ptr to 2D heap array that stores magic square values
} MagicSquare;

/* TODO:
 * Prompts the user for magic square's size, read size, and
 * check if it is an odd number >= 3
 * If not valid size, display the required error message and exit
 *
 * return the valid number
 */
int getSize() {
  	int k;//Declaring a variable k of type int
	printf("Enter magic square's size (odd integer >=3)\n");
	scanf("%d", &k);
	if (k <3){
		printf("Magic square size must be >= 3.\n");//Checking if the size is greater than 3
		return 0;
	}
	if (k%2==0){
		printf("Magic square size must be odd.\n");//Checking if the size is odd
		return 0;
	}
     return k;//Returning the valid size
}

/* TODO:
 * Creates a magic square of size n on the heap
 *
 * May use the Siamese magic square algorithm or alternative
 * algorithm that produces a valid magic square
 *
 * n - the number of rows and columns
 *
 * returns a pointer to the completed MagicSquare struct
 */
MagicSquare *generateMagicSquare(int n) {
	MagicSquare *magSqr = malloc(sizeof(MagicSquare));//Creating a MagicSquare struct
	if (magSqr == NULL) {//Checking if the struct is created
		printf("Memory Allocation failed\n");
		exit(1);
	}
	magSqr->size = n;//Assigning the size of the magic square to the struct
	magSqr->magic_square = malloc(n * sizeof(int *));
	if (magSqr->magic_square == NULL) {
		printf("Memory Allocation failed\n");
		free(magSqr);
		exit(1);
	}
	for (int i = 0; i < n; i++) {		//Creating a 2D array of size n*n
		*(magSqr->magic_square+i) = malloc(n * sizeof(int));
		if (*(magSqr->magic_square+i)  == NULL) {
			printf("Memory Allocation failed\n");
			for (int j = 0; j < i; j++) {//Freeing the memory allocated for the 2D array
				free(*(magSqr->magic_square+j) );
			}
			free(magSqr->magic_square);
			free(magSqr);//Freeing the memory allocated for the MagicSquare struct
			exit(1);
		}
	}
	for (int i = 0; i < n; i++)// Initializing all elements to 0
		for (int j = 0; j < n; j++)
			*(*(magSqr->magic_square+i) +j) = 0;
	int row = 0, col = n / 2;
	for (int num = 1; num <= n * n; num++) {//Filling the magic square
		*(*(magSqr->magic_square+row) +col) = num;

		int newRow = (row - 1 + n) % n;//Calculating the new row and column
		int newCol = (col + 1) % n;
		if (*(*(magSqr->magic_square+newRow) +newCol) != 0) {
			row = (row + 1) % n;  // Moving down if upper right is filled
		} else {
			row = newRow;
			col = newCol;
		}
	}
	return magSqr;//Returning the magic square struct
}
/* TODO:
 * Open a new file (or overwrite the existing file)
 * and write magic square values to the file
 * in a format specified in the assignment.
 *
 * See assignment for required file format.
 *
 * magic_square - the magic square to write to a file
 * filename - the name of the output file
 */
void fileOutputMagicSquare(MagicSquare *magic_square, char *filename) {
	FILE *toWrite = fopen(filename, "w");//Opening the file
	if (toWrite == NULL) {
		printf("Error in opening the file\n");
		exit(1);//Exiting if the file cannot be opened
	}

	fprintf(toWrite, "%d\n", magic_square->size);//Writing the size of the magic square
	for (int i = 0; i < magic_square->size; i++) {
		for (int j = 0; j < magic_square->size; j++) {
			fprintf(toWrite, "%d", *(*(magic_square->magic_square+i)+j));
			if (j != magic_square->size - 1) {
				fprintf(toWrite, ",");//Adding a comma after each element except the last one
			}
		}
		fprintf(toWrite, "\n");//Adding a new line after each row
	}

	if (fclose(toWrite) == EOF) {
		fprintf(stderr, "Error closing the file\n");
		exit(1);//Exiting if the file cannot be closed
	}
}


/* TODO:
 * Calls other functions to generate a magic square
 * of the user-specified size and outputs the
 * created square to the output filename.
 *
 * Add description of required CLAs here
 */
int main(int argc, char **argv) {
	if(argc!=2){
		printf("Usage: ./my_magic_square <output_filename>\n");
		exit(1);
	}// Checking input arguments to get output filename
	char *outputFile=*(argv+1);
	int size=getSize();
	// Getting magic square's size from user

	MagicSquare *finalGenerated=generateMagicSquare(size);// Generating a magic square by correctly interpreting
	//       the algorithm(s) in the write-up or by writing on your own.
	//       You must confirm that your program produces a
	//       valid Magic Square. See the provided Wikipedia page link for
    //       description.

	fileOutputMagicSquare(finalGenerated,outputFile);
	for (int i=0; i<finalGenerated->size; i++){
		free(*(finalGenerated->magic_square+i));
	}
	free(finalGenerated->magic_square);
	free(finalGenerated);
	// Outputing the magic square
	return 0;
}

// 202501