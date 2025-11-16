#include "read_data_akinator.h"

#include "akinator.h"

#include <string>

#define MAX_STRING_LENGTH 256

void skip_spases(FILE * file) {
    int c = 0;
    while ((c = getc(file)) != EOF) {
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            ungetc(c, file);
            return;
        }
    }
}

int read_data_akin(Akinator_t ** akinator, FILE * data_file) {
    if (akinator == NULL || data_file == NULL) {
        printf("ERROR: NULL **akinator or data_file %s:%d\n", __FILE__, __LINE__);
        return 1;
    }

    skip_spases(data_file);//////////////////////////////////

    char test_buffer[4] = {0};
    int read_amount = 0;
    if ((read_amount = fscanf(data_file, "%3[^()]", test_buffer)) == 1 && strcmp(test_buffer, "nil") == 0) {
        *akinator = NULL;
        return 0;
    } else if (read_amount > 0) {
        for (int i = 0; *(test_buffer + i) != '\0'; i++) ungetc(*(test_buffer + i), data_file);
    }

    skip_spases(data_file);//////////////////////////////////

    char chr = 0;
    if (fscanf(data_file, "%c", &chr) != 1 || chr != '(') {
        printf("ERROR: expected '(' but got '%c' %s:%d\n", chr, __FILE__, __LINE__);
        free(*akinator);
        *akinator = NULL;
        return 1;
    }

    skip_spases(data_file);//////////////////////////////////
    
    char string[MAX_STRING_LENGTH];
    if (fscanf(data_file, "\"%[^\"]\"", string) != 1) {
        printf("ERROR: read file error %s:%d\n", __FILE__, __LINE__);
        free(*akinator);
        *akinator = NULL;
        return 1;
    }
    
    *akinator = (Akinator_t *) calloc (1, sizeof(Akinator_t));
    if (*akinator == NULL) {
        printf("ERROR: memory allocated %s:%d\n", __FILE__, __LINE__);
        return 1;
    }
    (*akinator)->string = strdup(string);

    
    skip_spases(data_file);//////////////////////////////////

    if (read_data_akin(&(*akinator)->yes, data_file) != 0) {
        AkinatorDestroy(akinator);
        return 1;
    }

    skip_spases(data_file);//////////////////////////////////

    if (read_data_akin(&(*akinator)->no, data_file) != 0) {
        AkinatorDestroy(akinator);
        return 1;
    }

    skip_spases(data_file);//////////////////////////////////
    

    if (fscanf(data_file, "%c", &chr) != 1 || chr != ')') {
        printf("ERROR: expected ')' not found %s:%d\n", __FILE__, __LINE__);
        return 1;
    }

    return 0;

    // if (fscanf(data_file, "\"%[^\"]\"", string) == 0) {
    //     fscanf(data_file, "nil", string);
    // }
    // if (strcmp(string, "nil") == 0) {
    //     (*akinator)->yes = NULL;
    // } else {
    //     read_data_akin(&(*akinator)->yes, data_file);
    // }

    // if (fscanf(data_file, "\"%[^\"]\"", string) == 0) {
    //     fscanf(data_file, "nil", string);
    // }
    // if (strcmp(string, "nil") == 0) {
    //     (*akinator)->no = NULL;
    // } else {
    //     read_data_akin(&(*akinator)->no, data_file);
    // }

}

