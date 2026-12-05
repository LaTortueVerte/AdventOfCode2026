#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define LINE_BUFFER_SIZE 50
#define NB_OF_COLORS 6

#define DEBUG
#define DEBUG_PAUSE
#define DEBUG_LOOP

/* Advent of code 2026 : day 4 */

void update_is_color_in_barcode(char color, char* color_dict, int (*pt_is_color_in_barcode)[NB_OF_COLORS]){
    for (int i = 0 ; i < NB_OF_COLORS ; i++){
        (*pt_is_color_in_barcode)[i] |= (color == color_dict[i]);
    }
}

void int2char(int value_int, char (*value_char)[LINE_BUFFER_SIZE], char* used_color_dict, int nb_of_used_colors){

    char value_char_reversed[LINE_BUFFER_SIZE];
    value_int++;

    int index = 0;
    do{
        value_int--;
        value_char_reversed[index] = used_color_dict[value_int % nb_of_used_colors];
        value_int /= nb_of_used_colors;
        index++;
    } while(value_int > 0 && index < LINE_BUFFER_SIZE - 1);

    //printf("\n\tvalue : %s (%d)", value_char_reversed, strlen(value_char_reversed));

    // reverse char
    for (int i = 0 ; i < index ; i++){
        (*value_char)[i] = value_char_reversed[index - i - 1];
    }
    (*value_char)[index] = '\0';

    //printf("\n\tvalue : %s (%d)", (*value_char), strlen((*value_char)));
}

int is_instruction_correct(char* instruction, char* original_barcode, int* pt_add_nb_of_instructions){

    //printf("\n\ttest >%s< with >%s<", instruction, original_barcode);

    int index = 0;
    while ( (index < strlen(original_barcode)) && 
            ((instruction[index % strlen(instruction)] == original_barcode[index]) || (original_barcode[index] == '?'))){
        index++;
    }
    if (index < strlen(original_barcode)){
        // error
        return 0;
    }
    // success
    (*pt_add_nb_of_instructions) += strlen(instruction);
    return 1;
}

int main(int argc, char** argv){
    if (argc != 2){
        printf("argument : input filename");
    }

    FILE* file_ptr = fopen(argv[1],"r");
    assert(file_ptr != NULL);

    char color_dict[NB_OF_COLORS] = "roygbv";

    int number_of_instructions = 0;

    char line[LINE_BUFFER_SIZE];
    while(fgets(line, LINE_BUFFER_SIZE, file_ptr)) {

        // get barcode
        line[strlen(line) - 1] = '\0';
        
        // get list of used colors 
        int is_color_in_barcode[NB_OF_COLORS] = {0};
        #ifdef DEBUG
            printf("\n barcode : >");
        #endif
        for (int i = 0 ; i < strlen(line); i++){
            #ifdef DEBUG
                printf("%c", line[i]);
            #endif
            update_is_color_in_barcode(line[i], color_dict, &is_color_in_barcode);
        }
        #ifdef DEBUG
            printf("<");
        #endif

        // compute the number of used colors in barcode
        int nb_of_used_colors = 0;
        for (int i = 0 ; i < NB_OF_COLORS ; i++){
            nb_of_used_colors += is_color_in_barcode[i];
        }
        #ifdef DEBUG
            printf("\n\tnumber of colors = %d", nb_of_used_colors);
        #endif

        if (nb_of_used_colors > 0){
            
            // create list of used colors in barcode and print
            char* used_color_dict = (char*)malloc(sizeof(char) * nb_of_used_colors);
            assert(used_color_dict != NULL);
            int size_of_used_color_dict = 0;
            for (int j = 0 ; j < NB_OF_COLORS ; j++){
                if (is_color_in_barcode[j]){
                    used_color_dict[size_of_used_color_dict++] = color_dict[j];
                }
            }
            #ifdef DEBUG
                printf("\n\tused colors = ");
                for (int i = 0 ; i < size_of_used_color_dict ; i++){
                    printf("%c, ", used_color_dict[i]);
                }
            #endif

            // compute by brut force minimal sized instruction
            char instruction_char[LINE_BUFFER_SIZE];
            int instruction_int = 0;


            do{
                #ifdef DEBUG_PAUSE
                    getchar();
                #endif
                #ifdef DEBUG_LOOP
                    printf("\n\tloop n %d :", instruction_int);
                #endif

                // convert instruction int to char
                int2char(instruction_int, &instruction_char, used_color_dict, nb_of_used_colors);

                #ifdef DEBUG
                    printf("\n\tcomputed color : >%s<", instruction_char);
                #endif

                // increment for next instruction
                instruction_int++;
            }
            while (!is_instruction_correct(instruction_char, line, &number_of_instructions)); // assume that at least one code works 

            free(used_color_dict);

        } else {
            // only one instruction required
            number_of_instructions++;
        }
    }

    printf("number of instructions : %d", number_of_instructions);

    fclose(file_ptr);

    return 0;
}