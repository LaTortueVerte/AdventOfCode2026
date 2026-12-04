#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define LINE_BUFFER_SIZE 50
#define NB_OF_COLORS 6

/* Advent of code 2026 : day 4 */

void update_is_color_in_barcode(char color, char* color_dict, int (*pt_is_color_in_barcode)[NB_OF_COLORS]){
    for (int i = 0 ; i < NB_OF_COLORS ; i++){
        (*pt_is_color_in_barcode)[i] |= (color == color_dict[i]);
    }
}

void int2char(int value_int, char (*value_char)[LINE_BUFFER_SIZE], char* used_color_dict, int nb_of_used_colors){

    int index = 0;
    while(value_int){
        (*value_char)[index] = used_color_dict[value_int % nb_of_used_colors];
        value_int /= nb_of_used_colors;
    }
}

int is_instruction_correct(char* instruction, char* original_barcode){

    int index = 0;
    while ( (index < strlen(original_barcode)) && 
            (instruction[index % strlen(instruction)] == original_barcode[index])){
        index++;
    }
    if (index < strlen(original_barcode)){
        // error
        return 1;
    }
    // success
    return 0;
}

int main(int argc, char** argv){
    if (argc != 2){
        printf("argument : input filename");
    }

    FILE* file_ptr = fopen(argv[1],"r");
    assert(file_ptr != NULL);

    char color_dict[NB_OF_COLORS] = "roygbv";

    char line[LINE_BUFFER_SIZE];
    char barcode[LINE_BUFFER_SIZE];
    while(fgets(line, LINE_BUFFER_SIZE, file_ptr)) {

        // get barcode
        strncpy(barcode, line, strlen(line) - 1);
        
        // get list of used colors 
        int is_color_in_barcode[NB_OF_COLORS] = {0};
        printf("\n barcode : ");
        for (int i = 0 ; i < strlen(barcode); i++){
            printf("%c", barcode[i]);
            update_is_color_in_barcode(barcode[i], color_dict, &is_color_in_barcode);
        }

        // compute the number of used colors in barcode
        int nb_of_used_colors = 0;
        for (int i = 0 ; i < NB_OF_COLORS ; i++){
            nb_of_used_colors += is_color_in_barcode[i];
        }
        
        // create list of used colors in barcode and print
        char* used_color_dict = (char*)malloc(sizeof(char) * nb_of_used_colors);
        assert(used_color_dict != NULL);
        int size_of_used_color_dict = 0;
        printf("\n\tis_color_in_barcode = ");
        for (int j = 0 ; j < NB_OF_COLORS ; j++){
            printf("%c : %d, ",color_dict[j], is_color_in_barcode[j]);
            if (is_color_in_barcode[j]){
                used_color_dict[size_of_used_color_dict++] = color_dict[j];
            }
        }

        // compute by brut force minimal sized instruction
        int nb_of_char = nb_of_used_colors;

        char instruction_char[LINE_BUFFER_SIZE];
        int instruction_int = 0;
        assert(instruction_int != NULL);
        for(int i = 0 ; i < nb_of_char ; i++){
            instruction_int[i] = 0;
        }

        do{
            //convert instruction int to char
            instruction_char = 


            // increment for next instruction
            instruction_int++;
        }
        while (!is_instruction_correct(instruction_char, barcode)); // assume that at least one code works 

        free(used_color_dict);
    }

    fclose(file_ptr);

    return 0;
}