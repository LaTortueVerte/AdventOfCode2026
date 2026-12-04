#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

/*--- Day 3: Foggy Forest ---

The train comes to a stop in a large, misty forest. The Elves are here for petrichor, and they need the highest quality petrichor possible. The best petrichor comes from natural forests, but the Elves are having trouble remembering whether this part of the forest is natural or artificial.

The local afforestation protocols call for trees in artificial forests to be somewhat evenly spaced, causing them to sometimes appear in predictable arrangements. Even if the forest has been left unattended for a while, these predictable arrangements can sometimes still be detected.

That's where you come in. The Elves hand you a map of all of the trees in the area (your puzzle input).

The map is a grid where each position either contains a tree (#) or just ground (.). Your job is to count the number of times that four trees occur exactly at the four corners of a grid-aligned square.

For example, each of these small maps contains one square:

#...#
.....
.....
.....
#...#

.#..#
.....
.....
.#..#
.....

.....
.....
.##..
.##..
.....

#.###
.##.#
##.##
.#.#.
.##.#

These maps each contain two squares:

#..#
.##.
.##.
#..#

#...#
.....
..#.#
.....
#.#.#

#...#..
.......
..#...#
.......
#...#..
.......
..#...#

.##..
.##.#
.....
#.##.
..##.

This map contains 5 squares (four small and one large):

#.#.#
.....
#.#.#
.....
#.#.#

This map contains 30 squares:

#####
#####
#####
#####
#####

Analyze your map of all the trees in the area. How many squares does the map contain?*/

#define LINE_BUFFER_SIZE 200

int min(int a, int b){
    return a > b ? b : a;
}

int main(int argc, char ** argv){
    if(argc != 2){
        printf("argument : <input_file>"); 
        return 1;
    }

    /* ----------------------------------------------------------------------------------------------------------------------
    LOAD DATA 
    -----------------------------------------------------------------------------------------------------------------------*/


    // open the file
    FILE* file_ptr = fopen(argv[1], "r");
    if (file_ptr == NULL) {
        printf("Not able to open the file.\n");
        return 1;
    }

    char **forest = NULL;
    int forest_height = 0;
    int forest_width = 0;

    // load the file by lines and compute number of occurences at the same time
    char line[LINE_BUFFER_SIZE];
    while(fgets(line, LINE_BUFFER_SIZE, file_ptr)) {

        // create new line
        if (forest == NULL){
            forest = (char**)malloc(sizeof(char*));
        } else {
            forest = (char**)realloc(forest, sizeof(char*) * (forest_height + 1));
        }
        assert(forest != NULL);
        forest_height++;

        // allocate line
        if ((forest_width == 0) && (strlen(line) != 0)){
            forest_width = strlen(line) - 1;
        } else {
            assert(forest_width == (strlen(line) - 1));
        }
        forest[forest_height - 1] = (char*)malloc(sizeof(char) * forest_width);
        assert(forest[forest_height - 1] != NULL);

        // copy content
        strncpy(forest[forest_height - 1], line, forest_width);
    }

    // print forest
    printf("\nforest : (%d;%d) :",forest_height, forest_width);
    for (int line = 0 ; line < forest_height ; line++){
        printf("\n");
        for (int column = 0 ; column < forest_width ; column++){
            printf("%c", forest[line][column]);
        }
    }

    /* ----------------------------------------------------------------------------------------------------------------------
    PROCESS DATA 
    -----------------------------------------------------------------------------------------------------------------------*/

    int number_of_square = 0;

    // browse a point into the forest (left-up corner of the square)
    for (int line_index = 0 ; line_index < forest_height ; line_index++){
        for (int column_index = 0 ; column_index < forest_width ; column_index++){

            // browse a square length
            int maximum_square_length = min((forest_width - line_index - 1), (forest_width - column_index - 1));
            for (int square_length = 1 ; square_length <= maximum_square_length ; square_length++){
                
                // detect square
                if ((forest[line_index][column_index] == '#') &&
                    (forest[line_index + square_length][column_index] == '#') &&
                    (forest[line_index][column_index + square_length] == '#') &&
                    (forest[line_index + square_length][column_index + square_length] == '#')){

                    number_of_square++;
                }
            }
        }
    }

    /* ----------------------------------------------------------------------------------------------------------------------
    RESULTS 
    -----------------------------------------------------------------------------------------------------------------------*/

    // free data ??

    printf("\nNumber of squares : %d", number_of_square);

    fclose(file_ptr);
    
    return 0;
}