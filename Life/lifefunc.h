#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define SIZE 40

void initBoard(char [][SIZE]);
void printBoard(char [][SIZE]);
int inBounds(int, int);
void addCell(char [][SIZE], int, int);
void removeCell(char [][SIZE], int, int);
void interactiveMode(char [][SIZE]);
void batchMode(char [][SIZE], char []);

// new function for the new command n
void moveToNextIteration(char [][SIZE]);

// new function for the new command p 
void playgame(char [][SIZE]);

// new function to count neighbours
int countn(char [][SIZE], int, int);

#endif
