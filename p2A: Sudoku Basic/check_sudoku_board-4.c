////////////////////////////////////////////////////////////////////////////////
// Main File:        check_sudoku_board.c
// This File:        check_sudoku_board.c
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
// Fix compiler error
// Implement remaining functionality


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
#include <string.h>

char *DELIM = ",";  // commas ',' are a common delimiter character for data strings

/*
 * Returns 1 if and only if the 2D array of ints in board 
 * is in a valid Sudoku board state. Otherwise returns 0.
 *
 * DOES NOT PRODUCES ANY PRINTED OUTPUT
 * 
 * A valid row or column contains only blanks or the digits 1-size, 
 * with no duplicate digits, where size is the value 1 to 9.
 * 
 * Note: This function requires only that each row and each column are valid.
 * 
 * board: heap allocated 2D array of integers 
 *  size: number of rows and columns in the board
 */
int valid_sudoku_board(int **board, int size) {

	for (int i = 1; i <= size; i++) {//Using a loop to iterate through each possible number
		int counterForRow=0;//Counter for row of how many times a number appears in a row
		int counterForColumn=0;//Counter for column of how many times a number appears in a column
        for(int columnCheck=0;columnCheck<size;columnCheck++){//Loop to iterate through each column
          for(int row = 0; row < size; row++) {//Loop to iterate through each row
            if(*(*(board+row)+columnCheck) == i) {
              counterForRow++;
            }
          }
        	if(counterForRow>1){
				return 0;}//If the number appears more than once in a row, return 0
        	counterForRow=0;
        }
		for(int rowCheck=0;rowCheck<size;rowCheck++){//Loop to iterate through each row
          for(int column = 0; column < size; column++) {//Loop to iterate through each column
          	if(*(*(board+rowCheck)+column) == i) {
          			counterForColumn++;
          		}
          }
			if(counterForColumn>1){//If the number appears more than once in a column, return 0
				return 0;}
			counterForColumn=0;
          }

          }
        return 1;//If the board is valid, return 1
	}



/* COMPLETED (DO NOT EDIT)       
 * Read the first line of file to get the size of the board.
 * 
 * PRE-CONDITION #1: file exists
 * PRE-CONDITION #2: first line of file contains valid non-zero integer value
 *
 * fptr: file pointer for the board's input file
 * size: a pointer to an int to store the size
 *
 * POST-CONDITION: the integer whose address is passed in as size (int *) 
 * will now have the size (number of rows and cols) of the board being checked.
 */
void get_board_size(FILE *fptr, int *size) {      
	char *line = NULL;
	size_t len = 0;

	// 'man getline' to learn about <stdio.h> getline
	if ( getline(&line, &len, fptr) == -1 ) {
		printf("Error reading the input file.\n");
		free(line);
		exit(1);
	}

	char *size_chars = NULL;
	size_chars = strtok(line, DELIM); // 'man strtok' string tokenizer
	*size = atoi(size_chars);         // 'man atoi' alpha to integer
	free(line);                       // free memory allocated for line 
}


/*
 * This program prints "valid" (without quotes) if the input file contains
 * a valid state of a Sudoku puzzle board wrt to rows and columns only.
 * It prints "invalid" (without quotes) if the input file is not valid.
 *
 * Usage: A single CLA that is the name of a file that contains data.
 *
 * argc: the number of command line args (CLAs)
 * argv: the CLA strings, includes the program name
 *
 * Returns 0 if file exists and is readable.
 * Exit with any non-zero result if unable to open and read a given file.
 */
int main( int argc, char **argv ) {              

	if(argc!=2){
          printf("Usage: ./check_sudoku_board <input_filename>\n");
			exit(1);
	}// Checking if number of command-line arguments is correct.

	// Open the file 
	FILE *fp = fopen(*(argv + 1), "r");
	if (fp == NULL) {
		printf("Can't open file for reading.\n");
		exit(1);
	}

	// will store the board's size, number of rows and columns
	int size;
	int *size_pointer=&size;// Storing the size in a pointer to an int to store the size of the board being checked.
	get_board_size(fp,size_pointer);
	if (size < 1 || size > 9) {
		printf("invalid\n");
		if (fclose(fp) != 0) {
			printf("Error while closing the file.\n");
			exit(1);
		}
		return 0;
	}// Calling get_board_size to read first line of file as the board size.
	int **board;
    board = malloc(size*sizeof(int*));
	if (board == NULL){
		printf("Not enough memory\n");
		exit(1);
	}
	for (int i=0;i<size;i++){
          *(board+i)=malloc(size*sizeof(int));
	}
    // Dynamically allocating a 2D array for given board size.
	// You must dyamically create an array of pointers to other arrays of ints
	for (int i=0; i<size; i++){
		if ( *(board+i) == NULL){
			printf("Not enought memory\n");
			exit(1);
		}
	}
	// Read the remaining lines of the board data file.
	// Tokenize each line and store the values in your 2D array.
	char *line = NULL;
	size_t len = 0;
	char *token = NULL;
	for (int i = 0; i < size; i++) {

		// read the line
		if (getline(&line, &len, fp) == -1) {
			printf("Error while reading line %i of the file.\n", i+2);
			exit(1);
		}

		token = strtok(line, DELIM);
		for (int j = 0; j < size; j++) {
			// initializing elements of the 2D array.
			*(*(board+i)+j) = atoi(token);
			token = strtok(NULL, DELIM);
		}
	}

	int check=valid_sudoku_board(board,size);// Calling valid_sudoku_board and print the appropriate
	//       output depending on the function's return value.
if(check==1){
  printf("valid\n");
}
else{
  printf("invalid\n");
}
	free(line);
    free(token);
	for (int i=0;i<size;i++){
		free(*(board+i));
	}
        free(board);// Freeing dynamically allocated memory.

	//Close the file.
	if (fclose(fp) != 0) {
		printf("Error while closing the file.\n");
		exit(1);
	}
	return 0;       
}
