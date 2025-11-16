#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <assert.h>
#include <sys/stat.h>

#include "akinator.h"
//all to make graph
void PrintNode_akin(FILE * dot_file, Akinator_t * akinator) {
    fprintf(dot_file, "    Node_%p [shape=Mrecord, style=filled, fillcolor=lightblue", (void*) akinator);
    fprintf(dot_file, ", label=\"{<pointer> Node_%p | <string> %s | {<yes> yes = Node_%p | <no> no = Node_%p}}\"]\n", (void*) akinator, akinator->string, (void*) akinator->yes, (void*) akinator->no);
    return;
}

void PrintAkinator_akin(FILE * dot_file, Akinator_t * akinator) {
    if (akinator->yes != NULL) {
        PrintNode_akin(dot_file, akinator->yes);
        fprintf(dot_file, "Node_%p:yes -> Node_%p [color=green]\n", (void *) akinator, (void *) akinator->yes);
        PrintAkinator_akin(dot_file, akinator->yes);
    }
    if (akinator->no != NULL) {
        PrintNode_akin(dot_file, akinator->no);
        fprintf(dot_file, "Node_%p:no -> Node_%p [color=red]\n", (void *) akinator, (void *) akinator->no);
        PrintAkinator_akin(dot_file, akinator->no);
    }
}

void MakeGraph_akin(FILE * dot_file, Akinator_t * akinator) {
    assert(dot_file);
    assert(akinator);


    fprintf(dot_file, "digraph akinator {\n");
    fprintf(dot_file, "rankdir=TB\n");
    fprintf(dot_file, "node [shape=star, style=filled, fillcolor=red, color=red]\n");
    fprintf(dot_file, "\n");

    PrintNode_akin(dot_file, akinator);
    PrintAkinator_akin(dot_file, akinator);

    fprintf(dot_file, "}");
    fclose(dot_file);
    return;
}

//generate images


void GenerateFolder(char * buffer, size_t buffer_size) {
    time_t now_time = time(NULL);
    struct tm * local_time = localtime(&now_time);
    
    snprintf(buffer, buffer_size, "%02d-%02d_%02d-%02d-%02d", 
             local_time->tm_mon, local_time->tm_mday,
             local_time->tm_hour, local_time->tm_min, local_time->tm_sec);

    mkdir(buffer, 0755);
}


void GenerateFilename(char * buffer, size_t buffer_size, const char * folder) {
    
    static int counter = 0;

    snprintf(buffer, buffer_size, "%s/%03d.svg", folder, counter++);

}




//make image
void MakeImage(Akinator_t * akinator, char * folder, char ** png_name) {
    //printf("1111\n\n");//////////
    time_t now_time = time(NULL);
    struct tm * local_time = localtime(&now_time);

    char png_filename[256];
    GenerateFilename(png_filename, 256, folder);
    //printf("%s\n\n", png_filename);////////////////

    char dot_filename[256];
    strcpy(dot_filename, png_filename);
    char * png_ptr = strstr(dot_filename, ".svg");
    strcpy(png_ptr, ".dot");
    //printf("%s\n\n", dot_filename);///////////////

    FILE * dot_file = fopen(dot_filename, "w");
    if (dot_file == NULL) return;
    //printf("2222\n\n");////////////
    MakeGraph_akin(dot_file, akinator);

    
    char command[256];
    snprintf(command, sizeof(command), "dot -Tsvg \"%s\" -o \"%s\"", dot_filename, png_filename);

    if (system(command) == 0) {
        printf("Tree image made: %s\n", png_filename);
    }
    
    *png_name = strdup(png_filename);
    remove(dot_filename);
}