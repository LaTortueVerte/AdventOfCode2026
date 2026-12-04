#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

//#define DEBUG 1 


/*--- Part Two ---

As you're finishing your analysis, one of the Elves points out that the local afforestation protocols don't actually require that the trees be planted in a grid-aligned way. The resulting squares might be rotated!

Your job is once again to count squares, but now, you'll need to include squares at any rotation. For example, these maps each contain one square:

#...#
.....
.....
.....
#...#

.#...
....#
.....
#....
...#.

..#..
.....
#...#
.....
..#..

....#..
.......
#......
.......
......#
.......
..#....

These maps each contain 6 squares (four small squares, a medium square, and a large square):

#..#..#
.......
.......
#..#..#
.......
.......
#..#..#

..#....
....#..
.#....#
...#...
#....#.
..#....
....#..

This map contains 5 squares:

#.###
.##.#
##.##
.#.#.
.##.#

This map contains 196 squares:

#######
#######
#######
#######
#######
#######
#######

Analyze your map again. Allowing for rotated squares, how many squares does the map contain?*/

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

    printf("\n");

    // browse a point into the forest (left-up corner of the square)
    for (int line_index = 0 ; line_index < forest_height ; line_index++){
        for (int column_index = 0 ; column_index < forest_width ; column_index++){

            #ifdef DEBUG
                printf("\nPoint A(%d, %d)", line_index, column_index);
            #endif

            // browse a square length
            int maximum_square_length = min((forest_width - line_index - 1), (forest_width - column_index - 1));
            for (int square_length = 1 ; square_length <= maximum_square_length ; square_length++){

                #ifdef DEBUG
                    printf("\n\tSquare length : %d/%d ", square_length, maximum_square_length);
                #endif

                // browse rotation 
                int maximum_rotation_shift =  min((line_index), (forest_width - column_index - square_length));

                for (int rotation_shift = 0 ; rotation_shift <= maximum_rotation_shift ; rotation_shift++){

                    #ifdef DEBUG
                        printf("\n\t\tRotation shift : %d/%d ", rotation_shift, maximum_rotation_shift);

                        printf("\n\t\t\tPoint B(%d, %d)", line_index - rotation_shift, column_index + square_length);
                        printf("\n\t\t\tPoint C(%d, %d)", line_index + square_length - rotation_shift, column_index + square_length + rotation_shift);
                        printf("\n\t\t\tPoint D(%d, %d)", line_index + square_length, column_index + rotation_shift);
                    #endif

                    // detect square
                    if ((forest[line_index][column_index] == '#') &&                                                                    // left-up corner : A
                        (forest[line_index + square_length][column_index + rotation_shift] == '#') &&                                   // left-down corner : D 
                        (forest[line_index - rotation_shift][column_index + square_length] == '#') &&                                   // right-up corner : B
                        (forest[line_index + square_length - rotation_shift][column_index + square_length + rotation_shift] == '#')){   // right-down corner : C

                        number_of_square++;
                    }
                    
                    #ifdef DEBUG
                        getchar();
                    #endif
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