#include <stdio.h>
#include <assert.h>

#define PATTERN_SIZE 6 
#define DEBUG 0

/*--- Day 2: Fulminating Farmland ---

You ride the train to its first stop: a large farm surrounded by fields. The Elves explain that you're not actually here for anything the farm grows; apparently, this farm also collects thunder from passing storms. This explains the surprisingly rumbly crates being loaded onto the train.

In an attempt to distance yourself from the noise, you take a walk and explore some of the farm. After a few minutes, you come across some Elves tinkering with an interesting-looking robot.

From a brief conversation, you learn that the robot's job is to follow a long series of colorful waypoints, automatically watering, fertilizing, and weeding as it travels. The Elves are trying to figure out how far the robot's current program will take it.

The waypoints appear in a repeating pattern of six colors: red (r), orange (o), yellow (y), green (g), blue (b), and violet (v). The robot starts at a red waypoint. So, the first few waypoints look like this:

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv...

The robot has a program (your puzzle input) which tells it which color of waypoint to go to next. The robot always goes to the very next waypoint of the indicated color. So, if the robot were at a red waypoint, an instruction of o would cause it to travel a distance of 1 (to the waypoint directly in front of it), while an instruction of r would cause it to travel a distance of 6 before it found the next red waypoint.

For example, using ^ to mark the robot's current position, suppose the robot had a program of obbvb:

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
^ initial robot position

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
 ^ robot travels distance 1 to next orange waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
    ^ robot travels distance 3 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
          ^ robot travels distance 6 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
           ^ robot travels distance 1 to next violet waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
                ^ robot travels distance 5 to next blue waypoint

After these instructions, the robot has traveled a total distance of 16.

Here are a few more examples:

    A robot with program roygbv would travel a total distance of 11.
    A robot with program vbgyor would travel a total distance of 30.
    A robot with program vvvvvv would travel a total distance of 35.

However, the robot's actual program is much longer. Starting at a red waypoint, what distance would the program cause the robot to travel?
*/

int main(){

    char pattern[PATTERN_SIZE] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int travelled_distance = 0;
    int pattern_index = 0;

    // open the file
    FILE* file_ptr = fopen("part2.txt", "r");
    if (file_ptr == NULL) {
        printf("Not able to open the file.\n");
        return 1;
    }

    // load the file by char and process data
    int advance = 0;
    char picked_char;
    int counter = 0;

    while((picked_char = fgetc(file_ptr)) != EOF) {
        counter++;
        
        while((pattern[pattern_index] != picked_char) && (advance <= PATTERN_SIZE)){

            #ifdef DEBUG
                printf("\n-%d- robot is at %c, looking for %c, travelled distance = %d", counter, pattern[pattern_index], picked_char, (travelled_distance + advance));
            #endif

            pattern_index = (pattern_index + 1) % PATTERN_SIZE;
            advance++;
        }
        assert(advance <= PATTERN_SIZE);

        travelled_distance += advance;

        #ifdef DEBUG
            printf("\n-%d- robot stop at %c, travelled distance = %d", counter, pattern[pattern_index], travelled_distance);
            //getchar();
        #endif

        pattern_index = (pattern_index + 1) % PATTERN_SIZE;
        advance = 1;
    }
    
    // print result
    printf("\n final distance : %d",travelled_distance);

    // close file
    fclose(file_ptr);
}