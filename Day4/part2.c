#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define NB_OF_COLORS 6
#define LINE_BUFFER_SIZE 200
//#define DEBUG

void print_data(char* pt_barcode, int size){
    printf("\ndata : >");
    for(int index = 0 ; index < size ; index++){
        printf("%c", pt_barcode[index]);
    }
    printf("<");
}

void add_color_to_barcode(char** pt_barcode, int *size, char* new_line){
    int line_size = (strlen(new_line) - 1);
    //allocate data
    if ((*size) == 0){
        (*pt_barcode) = (char*)malloc(sizeof(char) * line_size);
    } else {
        (*pt_barcode) = (char*)realloc((*pt_barcode), sizeof(char) * (line_size + (*size)));
    }
    assert((*pt_barcode) != NULL);

    //copy data
    strncpy(&(*pt_barcode)[*size], new_line, (line_size * sizeof(char)));
    (*size) += line_size;
}

int is_instruction_correct(int instruction_size, char* barcode, int barcode_size){

    // create instruction 
    char* instruction = (char*)malloc(sizeof(char) * instruction_size);
    assert(instruction != NULL);  
    for (int i = 0 ; i < instruction_size ; i++){
        instruction[i] = '?';
    }
    
    // test instruction
    int color_index = 0;

    while ( (color_index < barcode_size) && 
            ((barcode[color_index] == '?') || (barcode[color_index] == instruction[color_index % instruction_size]) || (instruction[color_index % instruction_size] == '?'))){
                #ifdef DEBUG
                    printf("\n\t tested %c with %c", barcode[color_index], instruction[color_index % instruction_size]);
                #endif

        if (instruction[color_index % instruction_size] == '?'){
            instruction[color_index % instruction_size] = barcode[color_index];
        }
        color_index++;
    }

    free(instruction);

    if (color_index >= barcode_size){
        return 1;
    }
    #ifdef DEBUG
        printf("\n\t error %c != %c", barcode[color_index], instruction[color_index % instruction_size]);
    #endif
    return 0;
}

int main(int argc, char** argv){
    if (argc != 2){
        printf("argument : input filename");
    }

    // open file
    FILE* file_ptr = fopen(argv[1],"r");
    assert(file_ptr != NULL);

    // define some vars
    char line[LINE_BUFFER_SIZE];
    char *biggo_barcode = NULL; 
    int bc_size = 0;

    // get data
    while(fgets(line, LINE_BUFFER_SIZE, file_ptr)) {
        add_color_to_barcode(&biggo_barcode, &bc_size, line);
    }

    // print 
    print_data(biggo_barcode, bc_size);

    int instruction_size = 1;
    // main loop
    #ifdef DEBUG
        printf("test for instruction_size = %d", instruction_size);
    #endif
    while (!is_instruction_correct(instruction_size, biggo_barcode, bc_size)){
        instruction_size++;
        #ifdef DEBUG
            printf("\ntest for instruction_size = %d", instruction_size);
        #endif
    }

    printf("\ninstruction_size = %d", instruction_size);

    // end
    free(biggo_barcode);
    fclose(file_ptr);
}