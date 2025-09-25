/* 
Author: Kelley Liang
Purpose: To play Minesweeper with the user. Minesweeper is a puzzle game 
         where the objective is to clear a board with hidden “mines” without 
         setting them off. They do this by clues given on the board about the
         number of mines in the spaces around that spot (3 x 3 area). This program
         will simulate a more simple version of the online game with 3 levels, 
         beginner, intermediate and expert.
Status: DONE
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int DEBUG=0;

// these global variables are for the levels of the game that are always constant
const int beginnerLevel=1;
const int intermediateLevel=2;
const int expertLevel=3;
const int quitGame=4;

/*
Purpose: print the rules of the game, this is not printed with the levels of the game as this is only printed once
         note that we could put this directly into the main code portion, this makes my code more readable (i.e. coder's
         style choice)
Paramenters: N/A
Returns: N/A
Side-Effects: N/A
*/
void rules () {
    // Rule credits from: https://www.ducksters.com/games/minesweeper.php#:~:text=The%20numbers%20on%20the%20board,empty%20spaces%20to%20win%20Minesweeper.
    // Rule credits: https://freeminesweeper.org/how-to-play-minesweeper.php
    printf("\nRules:\n");
    printf("------------\n");
    printf("Objective (i.e how to win): Flagging all the squares that you think are mines, and\n"); 
    printf("opening/capturing up all the squares that aren't mines.\n\n");
    printf("In a turn you have the option to either flag ('F') or capture ('C') a square. If you\n");
    printf("capture a square with a bomb, you lose. However, capturing a square without a bomb tells\n");
    printf("the bumber of bombs in the neighbouring area. A square's \"neighbours\" are the squares\n");
    printf("above, below, left, right, and all 4 diagonals. For example, if a square has a \"3\" when\n");
    printf("captured then there are 3 bombs in the neighbouring area of that square.\n");

    printf("\nIf you open a square with no neighboring mines, all its neighbors will automatically open.\n");
    printf("This can cause a large area to open up quickly. Avoid all the bombs and expose all the empty\n");
    printf("spaces to win Minesweeper.\n");

    printf("\nNotes:\n");
    printf("    - You don't have to mark all the mines to win, you just need to open all non-mine squares!\n");
    printf("    - If you accidentally flag a square, you can choose to capture it instead to remove the flag.\n");
    printf("    - If the board is full and you have not opened all the non-mine squares, the game will warn\n");
    printf("      you that you have put down too many flags!\n");

    printf("\nLegend: \n");
    printf("    o 'C' = capture\n");
    printf("    o 'F' = flag\n");   
    printf("    o '*' = bomb\n");     
    printf("\n");
}

/*
Purpose: Print and get the user's level choice that is verified and within the range of 1-4 (inclusive)
         if it is not in range, we prompt the user until their input is within range
Paramenters: N/A
Returns: levelChoice
    - the levelChoice the user has entered that is within the range
Side-Effects: N/A
*/
int getLevelChoice() {
    // print choices
    printf("These are the levels you could play:\n");
    printf("(1) Beginner (5x5 with 6 mines)\n");
    printf("(2) Intermediate (10x10 with 25 mines)\n");
    printf("(3) Expert (16x16 with 40 mines)\n");
    printf("(4) Quit the game.\n");
    printf("\n");

    int levelChoice=0;
    printf("What level would you like to play [1,2,3] or 4 to quit the game: ");
    scanf("%d",&levelChoice);
    fgetc(stdin);

    // levelChoice is less than one or greater than 4, it is out of range and we prompt the user until 
    // they give us a valid input in our defined range
    while ((levelChoice<1) || (levelChoice>4)) {
        printf("Your level choice '%d' is invalid, there are only levels, 1,2,and 3.\n\n",levelChoice);
        printf("What level would you like to play [1,2,3] or 4 to quit the game: ");
        scanf("%d",&levelChoice);
        fgetc(stdin);
        printf("\n");
    }
    printf("\n");
    return levelChoice;
}

/*
Purpose: Set the user board with the starting interface (-), "initalizes masterboard" and randomizes the positions 
         of the bombs on the master board
Paramenters: 
    o numOfBombs, the amount of bombs that need to be randomized as determined by the level the user chose before this function
    o ySize, the size of one of the two dimensions of the 2 dimension array, throughout yhe program it is the size of the y axis of the boards
    o xSize, the size of one of the two dimensions of the 2 dimension array, throughout the program it is the size of the x axis of the boards
    o masterBoard, the masterBoard that stores the information on where the bombs area
    o userBoard, the main user interface, it is the board that the user sees and "edits/changes/plays" with
Returns: N/A
Side-Effects: 
    - edits the entire user and master board 2d array character values to '-' to put the board in the "starting view"
    - edits the character value of the masterBoard 2D array to '*' to signify a bomb
*/

void setTheBoards (int numOfBombs, int ySize, int xSize, char masterBoard[ySize] [xSize], char userBoard [ySize][xSize]) {
    srand(time(NULL)); // seeds the random number generator
    int yCount=0; 
    int xCount=0;
    int bombLocationY=0; // the y-value for the location of the bomb so we can place the bomb into the 2d array
    int bombLocationX=0; // the x-value location of the bomb
    int numOfBombsPlaced=0;// keep count of the bombs placed

    // iterates through the entire 2D array, (userboard is the same size as the masterboard) 
    // and makes the entire 2d array to be equivalent to '-'
    for (yCount=0; yCount<ySize; yCount++) {
        for(xCount=0;xCount<xSize; xCount++) {
            userBoard[yCount][xCount]='-'; 
            masterBoard[yCount][xCount]='-';
        }
    }

    // here we "place bomb" until we have placed the number of bombs equivalent to the level chosen
    // by the user
    for (numOfBombsPlaced=0;numOfBombsPlaced<numOfBombs;numOfBombsPlaced++) {
        // randomize from 0 to the max value on the y-axis which is the "ySize"
        bombLocationY=(rand() % (ySize+1));
        // randomize from 0 to the max value on the x-axis which is the "xSize"
        bombLocationX=(rand() % (xSize+1));

        // if the randomized location character value is '-' then we have not placed a bomb there yet
        // and we can place a bomb in there
        if (masterBoard[bombLocationY][bombLocationX]=='-') {
            masterBoard[bombLocationY][bombLocationX]='*';
        // there is already a bomb there so we subtract that "turn" and randomize the bomb location again
        // until it is in a spot not taken by another bomb already
        } else {
            numOfBombsPlaced--;
        }
    }
    if (DEBUG) {
        numOfBombsPlaced=0;
        for (yCount=0; yCount<ySize; yCount++) {
            for (xCount=0;xCount<xSize; xCount++) {
                if (masterBoard[yCount][xCount]=='*') {
                    numOfBombsPlaced++;
                }
            }
        }
        printf("# of bombs randomized and placed: %d.\n\n",numOfBombsPlaced);
    }     
}

/*
Purpose: Print the board, i.e. all the values of the 2D array in a specific format.
Paramenters: 
    o ySize, the size of one of the two dimensions of the 2 dimension array, throughout yhe program it is the size of the y axis of the boards
    o xSize, the size of one of the two dimensions of the 2 dimension array, throughout the program it is the size of the x axis of the boards
    o board, this can be the master board or user board, basically this stores the 2d array that is being passed through to be printed
Returns: N/A
Side-Effects: N/A, only prints the boards does not alter it
*/

void printTheBoard (int ySize, int xSize, char board[ySize][xSize]) {
    int yCount=0;
    int xCount=0;
    char coordinate=0; // this helps us print the letter "coordinate" that serves as a visual indication for the user for what 
                       // y and x coordinates to entre when they want to flag or capture a square

    printf("       [x-axis]\n");
    printf("    ");
    // printing out the x axis "scale" but in letter form as when we get to a xSize greater than 9 formatting becomes more difficult
    // thus using letters is more convenient
    for (xCount=0; xCount<xSize; xCount++) {
        // adding 65 to get the coresponding upper case letter ascii value (i.e. 0=A.1=B,etc)
        coordinate=xCount+65;
        printf("%c   ",coordinate);
    } 
    printf("\n");

    // printing out the 2D array now but iterating through each "row" using nested loops
    /* 
    for my code that goes through the entire 2d array, we start at the 0,0 position of the array [do something, in this case
    print the character at that spot[ and  then we add to the x value until it reaches the max, the y stays the same so we
    can go through the entire row. Once the x-value has reached the max x value we add one to the yCoordinate so we are now 
    rat the "next" row and the xCoordinate is reset to 0 and is added to, this loop continues until I am at the end of
    my 2D array
    */
    for (yCount=0; yCount<ySize; yCount++) {
        // printing out he y-axis "scale/coordinate", same as the x-axis coordinates we add 65 to get the corresponding 
        // upper case letter
        coordinate=yCount+65;
        printf("%c",coordinate);
        for(xCount=0; xCount<xSize; xCount++) {
            // printing the value of the 2d array at that specific coordiante
            printf(" | %c",board[yCount][xCount]);
        }
        printf("\n");
    }
}

/*
Purpose: Prints the possible moves for the user, asks the user for what move they would like to do and verify that the
         the user input is within the range of the two chocies
Paramenters: N/A
Returns: userMove
    - the userMove the user has entered which is valid,i.e. either 'F' or 'C'
Side-Effects: N/A
*/
char userMoveOptions() {
    char userMove=0;
    printf("\nDo you want to flag ('F') or capture ('C') a square? ");
    scanf("%c",&userMove);
    fgetc(stdin);

    // user input is not equal to F and not equal to C we prompt the user until we get a valid input that is C or F
    while ((userMove!='F') && (userMove!='C')) {
        printf("Your input '%c' is invalid as you only have the option to flag or capture a square.\n",userMove);
        printf("\nDo you want to flag ('F') or capture ('C') a square? ");
        scanf("%c",&userMove);
        fgetc(stdin);
    }
    return userMove;
}

/*
Purpose: Check the game status to see if the user has lost 'L', won 'W', or if it is still pending 'P'
Paramenters:  
    o ySize, the size of one of the two dimensions of the 2 dimension array, throughout yhe program it is the size of the y axis of the boards
    o xSize, the size of one of the two dimensions of the 2 dimension array, throughout the program it is the size of the x axis of the boards
    o userBoard, the main user interface, it is the board that the user sees and "edits/changes/plays" with
                 this board stores the squares the user has capture and the locations of the flagged squares
    o masterBoard, the masterBoard that stores the information on where the bombs area
    o numOfBombs, the amount of bombs that need to be randomized as determined by the level the user chose before this function
Return: gameStatus
    - the gameStatus in this function case it can only be 'P' pending or 'W', when the game is won we don't have to keep playing
      i.e we can end the game! 
Side-Effects: N/A
*/
char checkGameStatus(int ySize, int xSize, char userBoard[ySize][xSize], char masterBoard[ySize][xSize], int numOfBombs) {
    char gameStatus='P';
    int yCounter=0;
    int xCounter=0;
    int leftToBeReveal=0; // squares left to be revealed by the user
    int numOfFlags=0;
    int placedFlags=0;

    // the amount of the squares that have left to be revealed is equivalent to the total amount of squares subtracted by the number
    // of bombs
    leftToBeReveal=(ySize*xSize)-numOfBombs;
    // we iterate through the entire 2d array to count if the squares without the bombs have been captured, if they have
    // the user has won the game!
    for (yCounter=0;yCounter<ySize;yCounter++) {
        for (xCounter=0;xCounter<xSize;xCounter++) {
            // on the user board if the x/y coordinate stores the character '-' or 'F' 
            if ((userBoard[yCounter][xCounter]=='-') || (userBoard[yCounter][xCounter]=='F')) {
                if (DEBUG) {
                    printf("\nhereeee: %c, yCounter= %d, xCounter= %d\n",userBoard[yCounter][xCounter],yCounter,xCounter);
                }
                // if in this location the value is specifically 'F' we know that the user has deliberately placed a flag here
                // we add one
                if(userBoard[yCounter][xCounter]=='F') {
                    placedFlags++;
                }
            // the character value at this lcaotion of the 2d array is NOT equivalent to '-' AND NOT equivalent to 'F'
            // we know that this square has been revealed/captured by the user already thus we subtract from leftToBeRevealed
            } else if ((userBoard[yCounter][xCounter]!='-') && (userBoard[yCounter][xCounter]!='F')) {
                leftToBeReveal--;
            }
        }
    }
    if (DEBUG) {
        printf("\nfinal reveal num: %d  numOfFlags: %d      numOfBombs: %d\n",leftToBeReveal,numOfFlags,numOfBombs);
    }
    // there are no more squares left to be revealed, thus the user has won as they have cleared/captured all the squares without
    // bombs
    if (leftToBeReveal==0) {
        gameStatus='W';
    // if all the squares are not revealed AND the number of the flags the user has palced is greater than the amount of bombs in
    // the game/level then we tell the user that they have put down too many bombs, we remind them of the amount of bombs there are
    // and the # flags they will have to remove
    } else if (placedFlags>numOfBombs) {
        printf("You have put %d flags when there are only %d bombs. You have to capture/remove %d flag(s).\n\n",placedFlags,numOfBombs,placedFlags-numOfBombs);
    }
    // give back gameStatus, in this case it can only be 'P' pending or 'W' as the user would only lose if they captured
    // a square with a bomb, and we have already taken care of this case in the function updateBoard()
    return gameStatus;
}

/*
Purpose: Ask the user for the x/y coordiante in which they would like to do act their previosly selected action on and verify
         that the coordinates that they are chosen are within the 2D array and the boards of their chosen level
Paramenters:  
    o axis, since there are two coordinates we have to get for one square, this function is called twice to input the 
      the y value and the x value, the axis is really for user friendliness and to ensure that the user understands what
      coordiante they are inputting for, the axis is either y or x
    o paramenter, the max value that the 2d array goes to for the specific array, essentially equivalent to the variables
      ySize and xSize. there is no lower bound parameter as we know it is 0 (or A) for both y and x axises
Return:
    - coordinate, the y or x coordinate the user has entered that is valid within the range of A-parameter
Side-Effects: N/A
*/
int getCoordinates(char axis, char parameter) {
    char coordinate=0;
    // we ask user for the y-axis first, so if this is the first one we remind the user of the y and x axis locations
    if (axis=='y') {
        printf("  * y-axis on the left of the grid, x-axis is labelled at the top of the grid *\n\n");
    }
    // we add 64 to the parameter to get the letter value so we can more easily compare the user input which is a 
    // letter character to see if it fits within the valid range
    parameter+=64;
    if (DEBUG) {
        printf("parameter: %c\n",parameter);
    }
    printf("Enter the %c-coordinate of the square: ",axis);
    scanf("%c",&coordinate);
    fgetc(stdin);
    
    // the coordinate the user inputted is less than the value of A and greater than the parameter of the y/x axis
    // so we prompt the user until we get a valid input from A-parameter(ascii character) [inclusive]
    while ((coordinate<'A') || (coordinate>parameter)) {
        printf("Your coordinate input '%c' is invalid as it is not between A-%c.\n\n",coordinate,parameter);
        printf("Enter the %c-coordinate of the square: ",axis);
        scanf("%c",&coordinate);
        fgetc(stdin);
    }
    printf("\n");
    return coordinate;
}

/*
Purpose: Count the amount of bombs in the neighbouring area of the square chosen on the masterBoard (the yCoordinate/xCoordinate passed 
         through the function)
         Note: neighbouring are the squares touching the specified squares
Paramenters:  
    o yCoordinate, the y coordinate of (2d array)/board location we are counting the number of bombs in the area
    o xCoordiante, the x coordinate of (2d array)/board location we are counting the number of bombs in the area
    o ySize, the size of one of the two dimensions of the 2 dimension array, throughout yhe program it is the size of the y axis of the boards
    o xSize, the size of one of the two dimensions of the 2 dimension array, throughout the program it is the size of the x axis of the boards
    o userBoard, the main user interface, it is the board that the user sees and "edits/changes/plays" with
                 this board stores the squares the user has capture and the locations of the flagged squares
    o masterBoard, the masterBoard that stores the information on where the bombs area
Return:
    - bombsInArea, the amount of bombs in the neighbouring area of the location specified by the y and x coordinates of the masterboard
Side-Effects: 
    - at the [yCoordinate][xCoordinate] of the userBoard, the character value is changed the number of bombs in the neighbouring area
*/
int checkBombsInArea (int yCoordinate, int xCoordinate,int ySize, int xSize, char userBoard[ySize][xSize], char masterBoard[ySize][xSize]) {
    int yCoordinateCount=0; 
    int xCoordinateCount=0;
    int yCoordinateArea=0; // the "max" value of the yCoordinate we will iterate to as we are only checking the neighbouring areas
                           // (i.e. squares touching the chosen square)
    int xCoordinateArea=0; // the xCoordinate version of yCoordinateArea
    int bombsInArea=0; // to be our running total of the number of bombs in the area

    yCoordinateCount=yCoordinate;
    xCoordinateCount=xCoordinate;

    // here we want to go up one on the y coordinate to go on the previous row 
    // but for now we do not know if our location is on the top of the 2d array
    // thus if the yCoordinateCount is greater than 0, we know that the location is not the 
    // top of the array. We now know the size we are checking for is, which is the "max yCoordinate" 
    // we will iterate through.yCoordinateArea= yCoordinate+3 so we will check 3 rows for bombs 
    if (yCoordinateCount>0) {
        yCoordinateCount-=1;
        yCoordinateArea=yCoordinateCount+3;
    // If the location is at the top of the array, we can not subtract as our board in this case does not exist
    // in the negative numbers. We also now start at the "second row" to check for bombs so for the yCoordinateArea
    // we only add 2 to go through two rows to check for bombs
    } else {
        yCoordinateArea=yCoordinateCount+2;
    }  
    // same logic applies for the x coordinate, we don't know if the xCoordinate is on the very left of the array
    if (xCoordinateCount>0) {
        xCoordinateCount-=1;
        xCoordinateArea=xCoordinateCount+3;
    } else {
        xCoordinateArea=xCoordinateCount+2;
    }
    if (DEBUG) {
        printf("\n#starting coordinate here y[%d] x[%d]\n",yCoordinateCount,xCoordinateCount);
    }
    // here we iterate through the 3x3 area kind of like our own little mini 2d array to check on the masterboard
    // how many bombs '*' are in the area
    while (yCoordinateCount<yCoordinateArea) {
        // yCoordinateCount is greater or equal to the ySize (which is the max for the board) we break the loop
        // as we DO NOT COUNT for bombs outside our defined 2d array
        if (yCoordinateCount>=ySize) {
            break;
        }
        while (xCoordinateCount<xCoordinateArea) {
            // same logic goes for xCoordinateCount if it is greater or equal to the xSize, we do not look for bombs
            // beyond our defined array size
            if (xCoordinateCount>=xSize) {
                break;
            }
            if (DEBUG) {
                printf("\nCHECKING here y[%d] x[%d]\n",yCoordinateCount,xCoordinateCount);
            }
            // if in the location on the masterBoard there is a bomb (i.e. the character '*') than we add one
            // to the running total of bombsInArea
            if (masterBoard[yCoordinateCount][xCoordinateCount]=='*') {
                bombsInArea++;
                if (DEBUG) {
                    printf("\nbomb here y[%d] x[%d]\n",yCoordinateCount,xCoordinateCount);
                }
            }
            xCoordinateCount++;
        }
        // here we have "reset" the xCoordinateCount to what it was originally so we can go through the next row 
        if (xCoordinate>0) {
            xCoordinateCount=xCoordinate-1;
        } else {
            xCoordinateCount=xCoordinate;
        }
        yCoordinateCount++;
    }
    if (DEBUG) {
        printf("\nBombs in area: %d\n",bombsInArea);
    }
    // after we know the amount of bombs in the area we input this information into the userBoard at the yCoordinate, xCoordinate
    // location we checked the neighbouring areas for. Becuase bombsInArea is an integer we add 48 to it so we can get an ascii value
    // value of the character number equivalent (our userBoard is for characters)
    userBoard[yCoordinate][xCoordinate]=(bombsInArea+48);
    return bombsInArea;
}

/*
Purpose: 
    When user opens a square with no neighboring mines, we reveal all its neighbors value (i.e. num of bombs in area. 
    If the bombs in the area is equivalent to 0 we have to also reveal the neighbours of this spot, this goes on if the
    neighbours also have 0 bombs in the area.

Paramenters:  
    o yCoordinate, the y coordinate of (2d array)/board location we are counting the number of bombs in the area
    o xCoordiante, the x coordinate of (2d array)/board location we are counting the number of bombs in the area
    o ySize, the size of one of the two dimensions of the 2 dimension array, throughout yhe program it is the size of the y axis of the boards
    o xSize, the size of one of the two dimensions of the 2 dimension array, throughout the program it is the size of the x axis of the boards
    o userBoard, the main user interface, it is the board that the user sees and "edits/changes/plays" with
                 this board stores the squares the user has capture and the locations of the flagged squares
    o masterBoard, the masterBoard that stores the information on where the bombs area
Return: N/A
Side-Effects: 
    - changes character values (i.e reveals number of bombs in the area in the userBoard if the yCoordinate/xCoordinate 
      location has 0 bombs in the area and it's neighbouring squares, this is recursive if the neighbouring squares also
      have 0 bombs in the area
*/
void bombZeroArea (int yCoordinate, int xCoordinate, int ySize, int xSize, char userBoard[ySize][xSize],char masterBoard[ySize][xSize]) {
    int yCoordinateArea=0;
    int xCoordinateArea=0;

    int yCoordinateCount=0;
    int xCoordinateCount=0;

    int bombsInArea=0;

    // here we want to go up one on the y coordinate to go on the previous row 
    // but for now we do not know if our location is on the top of the 2d array
    // thus if the yCoordinateCount is greater than 0, we know that the location is not the 
    // top of the array. We now know the size we are checking for is, which is the "max yCoordinate" 
    // we will iterate through.yCoordinateArea= yCoordinate+3 so we will reveal 3 rows for num of bombs 
    if (yCoordinate>0) {
        yCoordinate-=1;
        yCoordinateArea=yCoordinate+3;
    // If the location is at the top of the array, we can not subtract as our board in this case does not exist
    // in the negative numbers. We also now start at the "second row" to start revealing so for the yCoordinateArea
    // we only add 2 to go through two rows to reveal
    } else {
        yCoordinateArea=yCoordinate+2;
    }  
    // same logic as yCoordinate.
    if (xCoordinate>0) {
        xCoordinate-=1;
        xCoordinateArea=xCoordinate+3;
    } else {
        xCoordinateArea=xCoordinate+2;
    }
    yCoordinateCount=yCoordinate;
    xCoordinateCount=xCoordinate;
    if (DEBUG) {
        printf("\nybomb zero function within:  CoordinateArea: %d     xCoordinateArea: %d.\n\n",yCoordinateArea,xCoordinateArea);
    } 
    // here unlike counting the number of bombs in the area we are iterating though a 3x3 area to reveal the number of bombs
    // in that area for every neighbouring sqaure
    while (yCoordinateCount<yCoordinateArea) {
        if (yCoordinateCount>=ySize) {
            break;
        }
        while (xCoordinateCount<xCoordinateArea) {
            if (xCoordinateCount>=xSize) {
                break;
            }
            // if the location we are iterating through has not been revealed (i.e. has'-' as a placeholder) we find the
            // number of bombs in the area
            if (userBoard[yCoordinateCount][xCoordinateCount]=='-') {
                bombsInArea=checkBombsInArea(yCoordinateCount,xCoordinateCount,ySize,xSize,userBoard,masterBoard);
                // printf("\ngoing to reveal this y[%d] x[%d]\n",yCoordinateCount,xCoordinateCount);
                // if the bombs in the area are 0 we call this function within itself to reveal all the neighbour values
                // this is recursive and the gist of it is to capture all the squares with 0 bombs nearby and the neighbouring
                // values
                if (bombsInArea==0) {
                    bombZeroArea (yCoordinateCount,xCoordinateCount,ySize,xSize,userBoard,masterBoard);
                }
            }
            xCoordinateCount++;
        }
        // resetting the xCoordianteCount to what it was before
        xCoordinateCount=xCoordinate;
        yCoordinateCount++;
    }
}

/*
Purpose: To update the user board according to what move the user has chosen to complete and the coordinates the user chose
         This function also considers special cases and may reject a move depending if their coordinates have been revealed
         already.
Paramenters:  
    o userMove, the move the user has chosen to complete on a square, which is to flag 'F' it or capture 'C' it
    o ySize, the size of one of the two dimensions of the 2 dimension array, throughout yhe program it is the size of the y axis of the boards
    o xSize, the size of one of the two dimensions of the 2 dimension array, throughout the program it is the size of the x axis of the boards
    o userBoard, the main user interface, it is the board that the user sees and "edits/changes/plays" with
                 this board stores the squares the user has capture and the locations of the flagged squares
    o masterBoard, the masterBoard that stores the information on where the bombs area
    o numOfBombs, the amount of bombs that need to be randomized as determined by the level the user chose before this function
Return: gameStatus
    - gameStatus, the status of the game in this function is either 'L' lost if the user captures a square with a bomb or 'P'
      pending. If the game is lost, the game immediately ends.
Side-Effects: 
    - changes character values (i.e reveals number of bombs in the area in the userBoarda according to the chosen yCoordinate/xCoordinate)
      if the user chose to flag a square, the character value of a location will change to 'F' to signify it being flagged
*/
char updateBoard(char userMove, int ySize, int xSize, char userBoard[ySize][xSize], char masterBoard[ySize][xSize], int numOfBombs) {
    int xCoordinate=0;
    int yCoordinate=0;
    char axis=0;
    int reveal=0;
    char userResponse=0;

    int yCoordinateArea=0;
    int xCoordinateArea=0;

    int yCoordinateCount=0;
    int xCoordinateCount=0;

    char captureType=0;

    int xCheck=0;
    int yCheck=0;

    int bombsInArea=0;
    char gameStatus='P';

    // call the getCoordiante function to first get the y-coordinates than the x coordiantes
    axis='y';
    yCoordinate=getCoordinates(axis,ySize);
    axis='x';
    xCoordinate=getCoordinates(axis,xSize);
    if (DEBUG) {
        printf("y-coordinate: %c        x-coordinate: %c\n",yCoordinate,xCoordinate);
    }

    // here we temporarily change the yCoordinate and xCoordinate to the corresponding integer value equivalent to the
    // location of the printed version of the 2d array. We do this by subtracting by 65 so the ascii value is equal to
    // the integer value.

    // Here we check if at the yCoordinate/xCoordinate chosen by the user if it is not equal to '-' and NOT EQUAL to
    // 'F', we tell the user it has already been revealed as the character there must be a number
    if ((userBoard[yCoordinate-65][xCoordinate-65] != '-') && (userBoard[yCoordinate-65][xCoordinate-65] != 'F')) {
        printf("This square at y[%c] x[%c] has already been revealed.",yCoordinate,xCoordinate);
    // at the yCoordinate/xCoordinate, it has not been revealed (i.e. num of bombs in the area) instead it has been 
    // flagged
    } else if (userBoard[yCoordinate-65][xCoordinate-65] == 'F') {
        // if the user had wanted to flag this spot AGAIN we tell them they cannot do that
        if (userMove=='F') {
            printf("You already have a flag here (@ y[%c] x[%c]!\n",yCoordinate,xCoordinate);
        // userMove has to be capture
        // if their move is not flag, it must be capture and we ask the user if they would like to remove the flag there
        // and instead capture it
        } else {
            printf("Would you like to remove the flag at y[%c] x[%c] and capture it instead? [Y/N] ",yCoordinate,xCoordinate);
            scanf("%c",&userResponse);
            fgetc(stdin);

            // validate that the user responwse is only 'Y' yes or 'N' no
            while ((userResponse!='Y') && (userResponse!='N')) {
                printf("Your input '%c' is invalid, it is only yes [Y] or no [N]. ",userResponse);
                printf("Would you like to remove the flag at y[%c] x[%c] and capture it instead? [Y/N]? ",yCoordinate,xCoordinate);
                scanf("%c",&userResponse);
                fgetc(stdin);
            }
            // user response is yes than we reveal, set reveal=1;
            if (userResponse=='Y') {
                reveal=1;
            }
        } 
    // we know that the square is "blank" (i.e not revealed and non flagged) and the user wants to flag it
    } else if (userMove=='F') {
    // again here we temporarily change the yCoordinate and xCoordinate to the corresponding integer value equivalent to the
    // location of the printed version of the 2d array. We do this by subtracting by 65 so the ascii value is equal to
    // the integer value. We set the location on the 2D array to 'F' to signify that it has been flagged

        userBoard[yCoordinate-65][xCoordinate-65]='F';
        if (DEBUG) {
            printf("\n\n%c\n\n",userBoard[yCoordinate][xCoordinate]);
            printTheBoard(ySize,xSize,userBoard);
            printf("\n\n%c\n\n",userBoard[yCoordinate][xCoordinate]);
        }
    // otherwise, the yCooridinate/xCoordinate square has not been captured or flagged and the 
    // user has chosen to 'C' capture it before, thus we reveal it!
    } else {
        reveal=1;
    }

    // we are revealing the bomb or number of bombs at that location
    if (reveal==1) {
        //count num of bombs in surrounding area and print it on the userBoard
        // turn coordinates to the corresponding coordinate integer number to update the actual 2d array
        // we do this by initially subtracting 65 from the ascii value of the chrater to get the number character
        yCoordinate-=65;
        xCoordinate-=65;
        if (DEBUG) {
            printf("picker here y[%d] x[%d]\n",yCoordinate,xCoordinate);
        }

        yCoordinateCount=yCoordinate;
        xCoordinateCount=xCoordinate;

        // at the yCoordinate/xCoordinate location on the masterBoard there is a bomb (i.e. '*') then the user has
        // lost as they have captured a bomb!
        if (masterBoard[yCoordinate][xCoordinate]=='*') {
            // tell user where they set off the bomb
            printf("\nSorry, you lost as you detonated a bomb at y[%c] x[%c]!!\n\n",yCoordinate+65,xCoordinate+65);
            gameStatus='L'; // change their gameStatus to lost to end the game

            // here we copy where the user has not flagged the bombs to be from the masterBoard to the userBoard to be 
            // printed in the main function
            for (yCoordinateCount=0;yCoordinateCount<ySize;yCoordinateCount++) {
                for (xCoordinateCount=0;xCoordinateCount<xSize;xCoordinateCount++) {
                    if (masterBoard[yCoordinateCount][xCoordinateCount]=='*') {
                        if (userBoard[yCoordinateCount][xCoordinateCount]!='F') {
                            userBoard[yCoordinateCount][xCoordinateCount]='*';
                        }
                    }
                }
            }
        // at the yCoordinate/xCoordiante location there is not a bomb on the masterBoard therefore it is safe!
        // becuase of this the game is still pending and we find the number of bombs in that area to put in the 
        // 2d array/board at that lcoation
        } else {
            // call function to count the bombs in area
            bombsInArea=checkBombsInArea(yCoordinate,xCoordinate,ySize,xSize,userBoard,masterBoard);
            // if the are no bombs in the area call bombZeroArea as we now have to reveal the amount of bombs in each
            // neighbouring square to the yCoordinate/xCoordinate locationed square
            if (bombsInArea==0) {
                bombZeroArea (yCoordinateCount,xCoordinateCount,ySize,xSize,userBoard,masterBoard);
                // code reference #1 on google doc
            }
        }
    }
    // if we have not lost the game, call checkGameStatus function to see if the user has won the game
    if (gameStatus=='P') {
        gameStatus=checkGameStatus(ySize,xSize,userBoard,masterBoard,numOfBombs);
    }
    return gameStatus;
}

/*
Purpose: Count the amount of flags left for the user to use according to the number of bombs in the level
         Note: they should end the game with 0 flags remaining
Paramenters:  
    o numOfBombs, the amount of bombs that need to be randomized as determined by the level the user chose
    o ySize, the size of one of the two dimensions of the 2 dimension array, throughout yhe program it is the size of the y axis of the boards
    o xSize, the size of one of the two dimensions of the 2 dimension array, throughout the program it is the size of the x axis of the boards
    o userBoard, the main user interface, it is the board that the user sees and "edits/changes/plays" with
                 this board stores the squares the user has capture and the locations of the flagged squares
Return: N/A
Side-Effects: N/A
*/
void flagsCounter (int numOfBombs,int ySize, int xSize, char userBoard[ySize][xSize]) {
    int yCoordinateCount=0;
    int xCoordinateCount=0;

    int numOfFlags=0;
    int flagsLeft=0;
    // we iterate through the entire user board and everytime a location has the character value of 'F' 
    // we add one the the running total of number of flags
    for (yCoordinateCount=0;yCoordinateCount<ySize;yCoordinateCount++) {
        for (xCoordinateCount=0;xCoordinateCount<xSize;xCoordinateCount++) {
            if (userBoard[yCoordinateCount][xCoordinateCount]=='F') {
                numOfFlags++;
            }
        }
    }
    // The amount of flags left for the user is equivalent to the amount of bombs on the level and the number of flags
    // that they have placed
    flagsLeft=numOfBombs-numOfFlags;
    printf("\nFlags remaining: %d\n\n",flagsLeft);
}

int main() {
    int levelChoice=0; // the level the user choice
    int numOfBombs=0;
    int ySize=0;
    int xSize=0;
    char userMove=0;
    char gameStatus='P';
    char* level="BOGUS";

    printf("\nWelcome to Cross the Land Mine! Or better known as Minesweeper!\n\n");
    rules(); // prints the rules of the games

    // while user has not picked choice 4 which is to quit the game
    // although the user has not picked a game chocie at this point we make the condition of the loop like this 
    // to force the loop to run
    while (levelChoice!=4) {
        levelChoice=0;
        numOfBombs=0;
        ySize=0;
        xSize=0;
        userMove=0;
        gameStatus='P';

        // print and get a valid level choice inputted by the user
        levelChoice=getLevelChoice();

        // user chose option 4, to quit the game
        if (levelChoice==quitGame) {
            printf("You have chosen to quit the game.\n");

        // user chose option 1,2, or 3
        // and we initialize the quantities (i.e size of board, bombs) of the game accordingly to the level the user chose
        } else {
            if (levelChoice==beginnerLevel) {
                numOfBombs=6;
                ySize=5;
                xSize=5;
                level="Beginner Level";
            } else if (levelChoice==intermediateLevel) {
                numOfBombs=25;
                ySize=10;
                xSize=10;
                level="Intermediate Level";
            } else if (levelChoice==expertLevel) {
                numOfBombs=40;
                ySize=16;
                xSize=16;
                level="Expert Level";
            }
            // confirm what user has chosen
            printf("\nYou have chosen the %s! This level has %d bombs on a %dx%d grid.\n",level,numOfBombs,ySize,xSize);
            char masterBoard [ySize] [xSize];
            char userBoard [ySize][xSize];
            // set both the master and user board, for the user board to the starting "view" and for the masterBoard,
            // randomizing the locations of the bombs
            setTheBoards(numOfBombs,ySize,xSize, masterBoard,userBoard);
            if (DEBUG) {
                printf("Level choice: %d, numOfBombs %d, width %d, length %d.\n",levelChoice,numOfBombs,ySize,xSize);
            }
            // as the game is still going i.e. pending 'P', meaning the game has neither been won or lost
            while (gameStatus=='P') {
                if (DEBUG) {
                    printf("Masterboard: \n");
                    printTheBoard(ySize,xSize,masterBoard); 
                    printf("\nUserBoard: \n");
                }
                // we count and print the flags left
                flagsCounter(numOfBombs,ySize,xSize,userBoard);
                // print the updated user board for the user to reference when playing
                printTheBoard(ySize,xSize,userBoard);
                // print the move options for the user and get a valid user move
                userMove=userMoveOptions();
                // update the board according to the move that the user has chosen and other prompts in the function
                gameStatus=updateBoard(userMove,ySize,xSize,userBoard,masterBoard,numOfBombs);
            }
            // gameStatus is 'W' meaning won, we congratualate the user and print their winning board
            if (gameStatus=='W') {
                printf("\nCongratualations you have sucessfully avoided all the bombs and cleared the board on\n");
                printf("%s!\n\n",level);

                printf("Your winning board: \n\n");
                printTheBoard(ySize,xSize,userBoard);
            // gameStatus is 'L' meaning lost, we tell the user they have lost and reveal to them where the bombs were.
            // In the function updateBoard when we set the gameStatus='L' we also already copied the location of the bombs
            // on the masterBoard onto the userBoard to be revealed that were not flagged by the user(i.e. printed) to the user.
            } else {
                printf("You have lost the game in %s! Here were where the bombs were:\n",level);
                printTheBoard(ySize,xSize,userBoard);
            }
        }
        printf("\n\n-----------------------------------------------------------\n");
    }
    // thank the user for playing our game we worked hard on!
    printf("\n\nThank you so much for playing our Minesweeper game! We hope you enjoyed it!\n\n");

    return 0;
}
