#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define SIZE 15
#define IND 4
#define PRIMARY_PROCESSING 0
#define REPETITION_OF_WORDS 1
#define WORD_TURN 2
#define SENTENCES_WITHOUT_COMMAS 3
#define SORT_SENTENCES 4
#define FUNCTION_INFO 5
#define CAT 9


void information_about_the_course_work(){
    printf("Course work for option 4.6, created by Aleksei Banin.\n");
}

void clearing_allocated_memory(char ***array_of_text, unsigned *sentence_count){
    for(unsigned index_sentence = 0; index_sentence < *sentence_count; index_sentence++){
        free((*array_of_text)[index_sentence]);
        (*array_of_text)[index_sentence] = NULL;
    }

    free(*array_of_text);
    *array_of_text = NULL;
    *sentence_count = 0;
    printf("Error: Not enough memory\n");
}

int primary_text_processing(char **array_of_text, char *sentence, unsigned sentence_count){   
    int flag_found;

    for(unsigned index_sentence = 0; index_sentence < sentence_count; index_sentence++){  
        flag_found = 1;

        if(strlen(array_of_text[index_sentence]) != strlen(sentence)){
            flag_found = 0;
            continue;
        }

        for(unsigned index_char = 0; index_char < strlen(array_of_text[index_sentence]); index_char++){
            if(tolower(sentence[index_char]) != tolower(array_of_text[index_sentence][index_char])){
                flag_found = 0;
                break;
            }
        }

        if(flag_found){
            break;
        }
    }

    return flag_found;
}

void text_input(char*** array_of_text, unsigned *sentence_count){
    unsigned array_size = SIZE, buffer_size = SIZE, index_char = 0;
    char *buffer = malloc(buffer_size * sizeof(char)), letter, previous_letter;

    if(!buffer){
        printf("Error: Not enough memory\n");
        return;
    }

    *array_of_text = malloc(array_size * sizeof(char*));

    if(!(*array_of_text)){
        free(buffer);
        printf("Error: Not enough memory\n");
        return;
    }

    while(1){
        if(index_char == buffer_size - 1){  
            buffer_size += SIZE;
            char *new_buffer = realloc(buffer, buffer_size * sizeof(char)); 

            if(!new_buffer){
                printf("Error: Not enough memory\n");
                free(buffer);
                free(*array_of_text);
                *array_of_text = NULL;
                return;
            }

            buffer = new_buffer;
        }

        letter = getchar();
        unsigned char latine_check = (unsigned char) letter;

        if(latine_check >= 128){
            printf("Error: A string containing non-Latin characters was sent. Please use the English keyboard layout when entering\n");  
            free(buffer);
            free(*array_of_text);
            *array_of_text = NULL;
            return;
        }

        if((previous_letter == '.') && (letter == ' ' || letter == '\t')) continue;   

        if((previous_letter == '\n') && (letter == '\n')){
            buffer[index_char] = '\0';
            break;
        }

        buffer[index_char++] = letter;
        previous_letter = letter;
    }

    buffer[index_char] = '\0';
    char *sentence = strtok(buffer, ".\n");

    while(sentence != NULL){
        if(*sentence_count == array_size){  
            array_size += SIZE;
            char **new_array = realloc(*array_of_text, array_size * sizeof(char*));  

            if(!new_array){
                clearing_allocated_memory(array_of_text, sentence_count);
                return;
            }

            *array_of_text = new_array;
        }

        while(*sentence == ' ') sentence++;

        if(strlen(sentence) == 0){
            sentence = strtok(NULL, ".\n");
            continue;
        }

        if((*sentence_count == 0) || (!primary_text_processing(*array_of_text, sentence, *sentence_count))){
            (*array_of_text)[*sentence_count] = malloc((strlen(sentence) + 2) * sizeof(char));

            if(!((*array_of_text)[*sentence_count])){  
                clearing_allocated_memory(array_of_text, sentence_count);
                return;
            }

            strcpy((*array_of_text)[*sentence_count], sentence);
            (*sentence_count)++;
        }

        sentence = strtok(NULL, ".\n");
    }
    
    for(unsigned index_sentence = 0; index_sentence < *sentence_count; index_sentence++){
        for(index_char = 0; (*array_of_text)[index_sentence][index_char] != '\0'; index_char++);
        (*array_of_text)[index_sentence][index_char] = '.';
        (*array_of_text)[index_sentence][++index_char] = '\0';
    }

    free(buffer);
}

typedef struct repeat_words{
    char* word;
    unsigned count;
} repeatw_t;

void clearing_allocated_memory_repeatw(repeatw_t **array_of_repeatw, unsigned *repeat_words_count){
    for(unsigned index_repeat_word = 0; index_repeat_word < *repeat_words_count; index_repeat_word++){
        free((*array_of_repeatw)[index_repeat_word].word);
        (*array_of_repeatw)[index_repeat_word].word = NULL;
    }

    free(*array_of_repeatw);
    *array_of_repeatw = NULL;   
    *repeat_words_count = 0;
}

void function_1(char ***array_of_text, unsigned *sentence_count, repeatw_t **array_of_repeatw, unsigned *repeat_words_count){
    unsigned array_size = SIZE;  
    *array_of_repeatw = malloc(sizeof(repeatw_t) * array_size);  

    if(!(*array_of_repeatw)){
        clearing_allocated_memory(array_of_text, sentence_count);
        return;
    }

    for(unsigned index_sentence = 0; index_sentence < *sentence_count; index_sentence++){
        char *sentence = (*array_of_text)[index_sentence];
        char *separators = " .,:;'/|\"^%#@()[]{}";
        char *word = strtok(sentence, separators);
        
        while(word != NULL){
            unsigned flag_found = 0;
 
            if(strlen(word) == 0){
                word = strtok(NULL, separators);
                continue;
            }
            
            for(unsigned index_char = 0; index_char < strlen(word); index_char++) word[index_char] = tolower(word[index_char]);
            
            for(unsigned index_repeat_word = 0; index_repeat_word < *repeat_words_count; index_repeat_word++){
                if(strcmp((*array_of_repeatw)[index_repeat_word].word, word) == 0){
                    flag_found = 1;
                    (*array_of_repeatw)[index_repeat_word].count++;
                    break;
                }
            }

            if(!flag_found){
                if(*repeat_words_count == array_size){   
                    array_size += SIZE;
                    repeatw_t* new_array = realloc(*array_of_repeatw, sizeof(repeatw_t) * array_size);

                    if(!new_array){
                        clearing_allocated_memory_repeatw(array_of_repeatw, repeat_words_count);
                        clearing_allocated_memory(array_of_text, sentence_count);
                        return;
                    }

                    *array_of_repeatw = new_array;
                }
                
                (*array_of_repeatw)[*repeat_words_count].count = 1;
                (*array_of_repeatw)[(*repeat_words_count)].word = malloc((strlen(word) + 1) * sizeof(char)); 

                if(!(*array_of_repeatw)[*repeat_words_count].word){
                    clearing_allocated_memory_repeatw(array_of_repeatw, repeat_words_count);
                    clearing_allocated_memory(array_of_text, sentence_count);
                    return;
                }

                strcpy((*array_of_repeatw)[(*repeat_words_count)++].word, word);
            }

            word = strtok(NULL, separators);
        }
    }
}

void function_2(char ***array_of_text, unsigned sentence_count){
    char buffer, *separators = " .,:;'/|\"^%#@()[]{}"; 

    for(unsigned index_sentence = 0; index_sentence < sentence_count; index_sentence++){
        char *sentence = (*array_of_text)[index_sentence], *start_of_word = sentence, *end_of_word = sentence;

        while(*end_of_word){
            while(*start_of_word && strchr(separators, *start_of_word)){
                start_of_word++;
            }

            if(!*start_of_word){
                break;
            }

            end_of_word = start_of_word;
            while(*end_of_word && !strchr(separators, *end_of_word)){
                end_of_word++;
            }

            char *left_border = start_of_word, *right_border = end_of_word - 1;

            while(left_border < right_border){
                buffer = *left_border;
                *left_border = *right_border;
                *right_border = buffer;
                left_border++;
                right_border--;
            }

            start_of_word = end_of_word;
        }
    }
}

void clearing_allocated_memory_edited(char ***array_of_edited_text, unsigned *edited_sentence_count){
    for(unsigned index_edited_sentence = 0; index_edited_sentence < *edited_sentence_count; index_edited_sentence++){
        free((*array_of_edited_text)[index_edited_sentence]);
        (*array_of_edited_text)[index_edited_sentence] = NULL;
    }

    free(*array_of_edited_text);
    *array_of_edited_text = NULL;
    *edited_sentence_count = 0;
}

void function_3(char ***array_of_text, unsigned *sentence_count, char ***array_of_edited_text, unsigned *edited_sentence_count){
    unsigned array_edited_size = SIZE;
    *array_of_edited_text = malloc(sizeof(char*) * array_edited_size);

    if(!(*array_of_edited_text)){
        clearing_allocated_memory(array_of_text, sentence_count);
        return; 
    }

    for(unsigned index_sentence = 0; index_sentence < *sentence_count; index_sentence++){
        char *sentence = (*array_of_text)[index_sentence];   
        unsigned flag_found = 0;

        for(unsigned index_char = 0; index_char < strlen(sentence); index_char++){
            if(sentence[index_char] == ','){
                flag_found = 1;
                break;
            }
        }

        if(!flag_found){
            if(*edited_sentence_count == array_edited_size){   
                array_edited_size += SIZE;
                char **new_array = realloc(*array_of_edited_text, sizeof(char*) * array_edited_size);
                
                if(!new_array){
                    clearing_allocated_memory(array_of_text, sentence_count);
                    clearing_allocated_memory_edited(array_of_edited_text, edited_sentence_count);
                    return;
                }

                *array_of_edited_text = new_array;
            }

            (*array_of_edited_text)[(*edited_sentence_count)] = malloc((strlen(sentence) + 1) * sizeof(char));

            if(!(*array_of_edited_text)[(*edited_sentence_count)]){
                clearing_allocated_memory(array_of_text, sentence_count);
                clearing_allocated_memory_edited(array_of_edited_text, edited_sentence_count);
                return;
            }

            strcpy((*array_of_edited_text)[(*edited_sentence_count)++], sentence);  
        }
        
        free((*array_of_text)[index_sentence]);
        (*array_of_text)[index_sentence] = NULL;
    }
    
    free(*array_of_text);
    *array_of_text = NULL;
}

typedef struct sentence_symbol_code{
    char *sentence;
    int code_s;
} sentencesc_t;

int comparator(const void *sent1, const void *sent2){
    const sentencesc_t *sent1_value = (const sentencesc_t*)sent1;
    const sentencesc_t *sent2_value = (const sentencesc_t*)sent2;
    return (sent2_value->code_s > sent1_value->code_s) - (sent2_value->code_s < sent1_value->code_s);   //поменял порядок 1 и 2 при сравнивании
}

void function_4(char ***array_of_text, unsigned *sentence_count){
    sentencesc_t *array_of_sentencesc = malloc(sizeof(sentencesc_t) * (*sentence_count)); 
    char *separators = " .,:;'/|\"^%#@()[]{}";

    if(!array_of_sentencesc){
        clearing_allocated_memory(array_of_text, sentence_count);
        return;
    }

    for(unsigned index_sentence = 0; index_sentence < *sentence_count; index_sentence++){
        char *sentence = (*array_of_text)[index_sentence];
        array_of_sentencesc[index_sentence].code_s = -1;
        array_of_sentencesc[index_sentence].sentence = sentence;

        if(strlen(sentence) <= IND) continue;

        for(unsigned index_char = IND; index_char < strlen(sentence); index_char++){
            if(!strchr(separators, sentence[index_char])){
                array_of_sentencesc[index_sentence].code_s = (int)sentence[index_char];
                break;
            }
        }
    }

    qsort(array_of_sentencesc, *sentence_count, sizeof(sentencesc_t), comparator);

    for(unsigned index_sentence = 0; index_sentence < *sentence_count; index_sentence++){
        (*array_of_text)[index_sentence] = array_of_sentencesc[index_sentence].sentence;  
        array_of_sentencesc[index_sentence].sentence = NULL;
    }

    free(array_of_sentencesc);   
}

void function_9(char ***array_of_text, unsigned sentence_count, char ***array_of_text_cat, unsigned *sentence_count_cat){
    int flag_found = 0;
    *array_of_text_cat = malloc(sizeof(char*) * sentence_count);

    for(int index_sentence = 0; index_sentence < sentence_count - 1; index_sentence++){
        char *sentence = (*array_of_text)[index_sentence];

        for(int index_sentence_check_1 = 0; index_sentence_check_1 < index_sentence; index_sentence_check_1++){  //до нашей строки
            char *sentence_check_1 = malloc(sizeof(char) * (strlen((*array_of_text)[index_sentence_check_1]) + 1));  //free
            strcpy(sentence_check_1, (*array_of_text)[index_sentence_check_1]);
            sentence_check_1[strlen(sentence_check_1) - 2] = '\0';

            if(strstr(sentence, sentence_check_1)){  // != NULL
                char *sentence_2 = malloc(sizeof(char) * (strlen((*array_of_text)[index_sentence_check_1]) + 1));
                
                for(int index_char_cpy = strlen(sentence_check_1), index_char = 0; index_char_cpy < strlen(sentence); index_char++, index_char_cpy++){
                    sentence_2[index_char] = sentence[index_char_cpy];
                }

                for(int index_sentence_check_2 = 0; index_sentence_check_2 < sentence_count; index_sentence_check_2++){
                    if((index_sentence_check_2 == index_sentence) || (index_sentence_check_2 == index_sentence_check_1)){
                        continue;
                    }

                    char* sentence_check_2 = (*array_of_text)[index_sentence_check_2];

                    if(strstr(sentence_2, sentence_check_2)){
                        (*array_of_text_cat)[*sentence_count_cat] = malloc(sizeof(char) * (strlen((*array_of_text)[index_sentence]) + 1));
                        strcpy((*array_of_text_cat)[(*sentence_count_cat)++], (*array_of_text)[index_sentence]);
                    }

                free(sentence_2);
                }
            }

            free(sentence_check_1);
        }

        for(int index_sentence_check_1 = index_sentence + 1; index_sentence_check_1 < sentence_count; index_sentence_check_1++){  //после нашей строки
            char *sentence_check_1 = malloc(sizeof(char) * (strlen((*array_of_text)[index_sentence_check_1]) + 1));  //free
            strcpy(sentence_check_1, (*array_of_text)[index_sentence_check_1]);
            sentence_check_1[strlen(sentence_check_1) - 2] = '\0';

            if(strstr(sentence, sentence_check_1)){  // != NULL
                char *sentence_2 = malloc(sizeof(char) * (strlen((*array_of_text)[index_sentence_check_1]) + 1));
                
                for(int index_char_cpy = strlen(sentence_check_1), index_char = 0; index_char_cpy < strlen(sentence); index_char++, index_char_cpy++){
                    sentence_2[index_char] = sentence[index_char_cpy];
                }

                for(int index_sentence_check_2 = 0; index_sentence_check_2 < sentence_count; index_sentence_check_2++){
                    if((index_sentence_check_2 == index_sentence) || (index_sentence_check_2 == index_sentence_check_1)){
                        continue;
                    }

                    char* sentence_check_2 = (*array_of_text)[index_sentence_check_2];

                    if(strstr(sentence_2, sentence_check_2)){
                        (*array_of_text_cat)[*sentence_count_cat] = malloc(sizeof(char) * (strlen((*array_of_text)[index_sentence]) + 1));
                        strcpy((*array_of_text_cat)[(*sentence_count_cat)++], (*array_of_text)[index_sentence]);
                    }

                free(sentence_2);
                }
            }

            free(sentence_check_1);
        }
        
    }

}

void defaulf_function_output(char ***array_of_text, unsigned sentence_count){
    for(unsigned index_sentence = 0; index_sentence < sentence_count; index_sentence++){
        if((*array_of_text)[index_sentence]){
            printf("%s\n", (*array_of_text)[index_sentence]);
        }
    }    
}

void function_1_output(repeatw_t **array_of_repeatw, unsigned repeat_words_count){
    for(unsigned index_repeat_word = 0; index_repeat_word < repeat_words_count; index_repeat_word++){
        printf("%s : %u\n", (*array_of_repeatw)[index_repeat_word].word, (*array_of_repeatw)[index_repeat_word].count);
        free((*array_of_repeatw)[index_repeat_word].word);
    }

    free(*array_of_repeatw);
}

void function_information(){
    printf("function 0 - Text output after primary processing\n");
    printf("function 1 - Print each word and the number of times it occurs (regardless of case) in the text.\n");
    printf("function 2 - Transform each sentence so that the characters in each word are in reverse order.\n");
    printf("function 3 - Delete sentences that contain a comma.\n");
    printf("function 4 - Sort sentences by decreasing value of the 5th sentence character code.\n");
} 

void function_selection(){
    int function_number;
    char **array_of_text;
    unsigned sentence_count = 0;

    scanf("%d", &function_number);

    switch(function_number){
        case PRIMARY_PROCESSING:
            text_input(&array_of_text, &sentence_count);
            defaulf_function_output(&array_of_text, sentence_count);
            break;

        case REPETITION_OF_WORDS:
            repeatw_t *array_of_repeatw;
            unsigned repeat_words_count = 0;
            text_input(&array_of_text, &sentence_count);
            function_1(&array_of_text, &sentence_count, &array_of_repeatw, &repeat_words_count);
            function_1_output(&array_of_repeatw, repeat_words_count);
            break;

        case WORD_TURN:
            text_input(&array_of_text, &sentence_count);
            function_2(&array_of_text, sentence_count);
            defaulf_function_output(&array_of_text, sentence_count);
            break;

        case SENTENCES_WITHOUT_COMMAS:
            char **array_of_edited_text;
            unsigned edited_sentence_count = 0;
            text_input(&array_of_text, &sentence_count);
            function_3(&array_of_text, &sentence_count, &array_of_edited_text, &edited_sentence_count);
            defaulf_function_output(&array_of_edited_text, edited_sentence_count);
            break;

        case SORT_SENTENCES:
            text_input(&array_of_text, &sentence_count);
            function_4(&array_of_text, &sentence_count);
            defaulf_function_output(&array_of_text, sentence_count);
            break;

        case FUNCTION_INFO:
            function_information();
            break;

        case CAT:
            char **array_of_text_cat;
            unsigned sentence_count_cat = 0;
            text_input(&array_of_text, &sentence_count);
            function_9(&array_of_text, sentence_count, &array_of_text_cat, &sentence_count_cat);
            defaulf_function_output(&array_of_text_cat, sentence_count_cat);
            break;

        default:
            printf("Error: Invalid function number specified\n");
            break;  
    }
}

int main(){
    information_about_the_course_work();
    function_selection();
    return 0;
}