#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

/* Advent of code 2026 : Day 5 part2 : Arthur Soulet-Winock*/

//#define DEBUG 1
#define LINE_BUFFER_SIZE 200
#define MAX_NB_OF_INSTRUCTIONS 10
#define MAX_INSTRUCTION_CHAR_SIZE 20
#define MAX_CHAR_INSTRUCTION_NAME 50
#define MAX_TIMER_FANCY_MICROWAVE 10000
#define MAX_DEPTH_REC 10000

int power(int a, int b){
    int c = 1;
    for (int i = 0 ; i < b ; i++){
        c *= a;
    }
    return c; 
}

typedef struct Instruction{
    char* name;
    void (*Op_func)(int* , int*);
    int* arg_list;
} Instruction;

Instruction* create_Instruction(void* func, int argc, int* args, char* op_name){

    // create instruction 
    Instruction* new_instr = (Instruction*)malloc(sizeof(Instruction));

    // copy arguments 
    new_instr->arg_list = (int*)malloc(sizeof(int) * argc);
    for (int i = 0 ; i < argc ; i++){
        new_instr->arg_list[i] = args[i];
    }

    // copy name 
    new_instr->name = (char*)malloc(sizeof(char) * MAX_CHAR_INSTRUCTION_NAME);
    strncpy(new_instr->name, op_name, strlen(op_name));
    new_instr->name[strlen(op_name)] = '\0';
    
    // copy function
    new_instr->Op_func = func;
    return new_instr;
}

// Button operations

void Op_Append(int* pt_output, int* numbers){
    *pt_output = *pt_output * 10 + numbers[0];

}

void Op_mutl(int* pt_output, int* numbers){
    *pt_output *= numbers[0];
}

void Op_div(int* pt_output, int* numbers){
    *pt_output /= numbers[0];
}

void Op_replace(int* pt_output, int* numbers){
    char instruction_char[MAX_INSTRUCTION_CHAR_SIZE];
    snprintf(instruction_char, sizeof(instruction_char), "%d", *pt_output);
    char to_detect_char = (char)(numbers[0] + '0');
    char replaced_char = (char)(numbers[1] + '0');
    for (int i = 0 ; i < strlen(instruction_char) ; i++){
        if (instruction_char[i] == to_detect_char){
            instruction_char[i] = replaced_char;
        }
    }
    *pt_output = (int)strtol(instruction_char, NULL, 10);
}

void Op_octal(int* pt_output, int* numbers){

    // Handle the special case of 0
    if (*pt_output == 0){
        *pt_output = 0;
        return;
    }

    // get input 
    int input = *pt_output;
    *pt_output = 0;

    int power_10 = 0;
    // Store octal digits as remainders
    while (input > 0){
        *pt_output += (input % 8) * power(10, power_10);
        input /= 8;
        power_10++;
    }
}

void Op_bksp(int* pt_output, int* numbers){
    *pt_output /= 10;
}

// recurrence function

void explore_fancy_microwave_rec(   int curr_timer, 
                                    bool** pt_list_of_reached_nb, 
                                    int list_of_reached_nb_size,
                                    Instruction** instruction_list,
                                    int instruction_list_size,
                                    int depth_limit){

    assert(depth_limit > 0);

    // check if timer is out of bond
    if (curr_timer >= list_of_reached_nb_size){
        return;
    }

    // check if timer was not already reached :
    if ((*pt_list_of_reached_nb)[curr_timer]){
        return;
    } else {
        (*pt_list_of_reached_nb)[curr_timer] = true;
    }

    // compute all other
    for (int instruction_i = 0 ; instruction_i < instruction_list_size ; instruction_i++){

        int temp_timer = curr_timer;

        #ifdef DEBUG
            printf("\nCurrent timer : %d : Apply %s", temp_timer, instruction_list[instruction_i]->name);
            getchar();
        #endif

        // press button : transform instruction
        instruction_list[instruction_i]->Op_func(&temp_timer, instruction_list[instruction_i]->arg_list);

        // explore next button
        explore_fancy_microwave_rec(temp_timer, 
                                    pt_list_of_reached_nb, 
                                    list_of_reached_nb_size,
                                    instruction_list,
                                    instruction_list_size,
                                    (depth_limit - 1));
    }
}

int main(int argc, char** argv){

    // verify arguments
    if (argc != 2){
        printf("argument : input_file required");
    }

    // open input file
    FILE* file_ptr = fopen(argv[1], "r");
    assert(file_ptr != NULL);

    // get all data from input file 
    char line[LINE_BUFFER_SIZE];
    assert(fgets(line, LINE_BUFFER_SIZE, file_ptr));

    // init instructions list
    Instruction *instruction_list[MAX_NB_OF_INSTRUCTIONS];
    int instruction_list_size = 0;

    // get all instruction : convert file to instruction list
    char *line_ptr = line; 
    int number_1, number_2;
    while ((line_ptr = strpbrk(line_ptr, "[")) != NULL) {
        char *start = line_ptr;
        char *end = strchr(start, ']');

        if (end == NULL)
            break;

        // get next instrction in file 
        size_t len = (size_t)(end - start + 1);
        char token[len + 1];
        memcpy(token, start, len);
        token[len] = '\0';

        // switch case between all instruction types 

        if (sscanf(token, "[*%d]", &number_1) == 1) 
        {
            // Multiplier
            #ifdef DEBUG
                printf("\nMult detected : %d", number_1);
            #endif
            instruction_list[instruction_list_size++] = create_Instruction(Op_mutl, 1, &number_1, "Mutiplier");
        }
        else if (sscanf(token, "[/%d]", &number_1) == 1) 
        {
            // Divider
            #ifdef DEBUG
                printf("\nDiv detected : %d", number_1);
            #endif
            instruction_list[instruction_list_size++] = create_Instruction(Op_div, 1, &number_1, "Divider");
        } 
        else if (sscanf(token, "[%d->%d]", &number_1, &number_2) == 2) 
        {
            // Replace 
            #ifdef DEBUG
                printf("\nReplace detected : %d and %d", number_1, number_2);
            #endif
            int temp[2] = {number_1, number_2};
            instruction_list[instruction_list_size++] = create_Instruction(Op_replace, 2, temp, "Replacer");
        } 
        else if (strcmp(token, "[oct]") == 0) 
        {
            // Octal 
            #ifdef DEBUG
                printf("\n[oct] detected");
            #endif
            instruction_list[instruction_list_size++] = create_Instruction(Op_octal, 0, NULL, "Octal");
        } 
        else if (strcmp(token, "[bksp]") == 0) 
        {
            // Backspace
            #ifdef DEBUG
                printf("\n[bksp] detected");
            #endif
            instruction_list[instruction_list_size++] = create_Instruction(Op_bksp, 0, NULL, "Backspace");
        } 
        else if (sscanf(token, "[%d]", &number_1) == 1) 
        {
            // Append
            #ifdef DEBUG
                printf("\nAppend detected : %d", number_1);
            #endif
            instruction_list[instruction_list_size++] = create_Instruction(Op_Append, 1, &number_1, "Append");
        } 
        else 
        {
            // Error handler
            printf("\nError: %s", token);
            exit(0);
        }

        line_ptr = end + 1;
    }

    // print all instructions
    printf("\nInstruction list :");
    for (int instruction_id = 0 ; instruction_id < instruction_list_size ; instruction_id++){
        printf("\n\t- Instruction n°%d : %s(%d, %d)",   instruction_id, 
                                                        instruction_list[instruction_id]->name, 
                                                        instruction_list[instruction_id]->arg_list[0],
                                                        instruction_list[instruction_id]->arg_list[1]);
    }

    // main loop

    // result list :
    int list_of_reached_timer_size = MAX_TIMER_FANCY_MICROWAVE;
    bool *list_of_reached_timer = (bool*)malloc(sizeof(bool) *  list_of_reached_timer_size);
    assert(list_of_reached_timer != NULL);

    // init list_of_reached_timer
    for (int timer_i = 0 ; timer_i < list_of_reached_timer_size ; timer_i++){
        list_of_reached_timer[timer_i] = false;
    }

    // reccurence : compute  


    explore_fancy_microwave_rec(0, 
                                &list_of_reached_timer, 
                                list_of_reached_timer_size,
                                instruction_list,
                                instruction_list_size,
                                MAX_DEPTH_REC);



    // print result
    long long int result_int = 0;
    int nb = 0;
    printf("\nList of computed numbers");
    for (int i = 0 ; i < list_of_reached_timer_size ; i++){
        if (list_of_reached_timer[i]){
            printf("\n\t- %d", i);
            result_int += i;
            nb++;
        }
    }
    printf("\nSum(%d) : %lld", nb, result_int);

    // free
    for (int i = 0 ; i < instruction_list_size ; i++){
        free(instruction_list[i]->arg_list);
        free(instruction_list[i]->name);
    }
    free(list_of_reached_timer);

    fclose(file_ptr);
 
    return 0;
}