#include <stdio.h>
#include <assert.h>

#define PATTERN_SIZE 6 
#define DEBUG 0

/*--- Part Two ---

Unfortunately, you've confirmed the Elves' suspicions: this program simply won't take the robot far enough.

The Elves would just give the robot a longer program, but some of the keys on their keyboard are broken, so they can't type the letters they need. The only thing they can do is rearrange the colors in the existing program.

However, they do know a trick for making the robot travel long distances. Whenever the robot is about to move, it should always get the instruction that would cause it to move the furthest. So, if the robot is at an orange waypoint, it would be best if the robot's next instruction were o (for distance 6); if there aren't any o instructions left, the next-best instruction would be r (for distance 5), and so on.

So, your job is to rearrange the colors in the robot's program so that each color causes the robot to move as far as possible. For example, suppose the robot had an initial program of rybryb:

    The robot starts at a red waypoint.
    The first instruction in the rearranged program could be r (distance 6), y (distance 2), or b (distance 4), so the first instruction should be r.
    The next instruction could again be r (distance 6), y (distance 2), or b (distance 4), so the next instruction should be r.
    Next, there are no more r instructions left to use; the options are y (distance 2) or b (distance 4). So, the next instruction should be b.
    Now, the options are b (distance 6) or y (distance 4), so the next instruction should again be b.
    Finally, the only instructions left are all y, so the last two instructions will both be y (distance 4, then distance 6).

So, the program rybryb could be rearranged into rrbbyy, giving a total distance of 32.

Here are a few more examples:

    The program vrvbvg could be rearranged into rvvvbg, a total distance of 33.
    The program groovyyoyo could be rearranged for a total distance of 55.
    The program roygbvroygbvroygbv could be rearranged for a total distance of 103.

Use the Elves' trick to rearrange the instructions in the program. Starting at a red waypoint, what distance would the rearranged program cause the robot to travel?*/

int main(){

    char pattern[PATTERN_SIZE] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int count_per_char[PATTERN_SIZE] = {0};

    // open the file
    FILE* file_ptr = fopen("input", "r");
    if (file_ptr == NULL) {
        printf("Not able to open the file.\n");
        return 1;
    }

    // load the file by char and process data
    int advance = 0;
    char picked_char;
    int counter = 0;

    while((picked_char = fgetc(file_ptr)) != EOF) {
        if (picked_char == 'r'){
            count_per_char[0]++;
        } else if (picked_char == 'o'){
            count_per_char[1]++;
        } else if (picked_char == 'y'){
            count_per_char[2]++;
        } else if (picked_char == 'g'){
            count_per_char[3]++;
        } else if (picked_char == 'b'){
            count_per_char[4]++;
        } else if (picked_char == 'v'){
            count_per_char[5]++;
        } else {
            return 1;
        }
    }

    // Close the file
    fclose(file_ptr); 

    // Open a file in writing mode
    FILE* file_ptr_2 = fopen("part2.txt", "w");
    if (file_ptr_2 == NULL) {
        printf("Not able to open the file.\n");
        return 1;
    }
    // Write some text to the file
    for (int i = 0 ; i < PATTERN_SIZE ; i++){
        int index = (PATTERN_SIZE - i) % PATTERN_SIZE;
        for (int j = 0 ; j < count_per_char[index] ; j++){
            fprintf(file_ptr_2, "%c", pattern[index]);
        }
    }

    // Close the file
    fclose(file_ptr_2); 
}