#ifndef AKINATOR_H
#define AKINATOR_H
#include <stdio.h>

typedef struct Akinator_t {
    char * string;
    struct Akinator_t * yes;
    struct Akinator_t * no;
} Akinator_t;

Akinator_t * AkinatorInit(void);
void AkinatorDestroy(Akinator_t ** akinator);

int AkinatorAdd(Akinator_t * akinator, char * question, char * answer_yes);

int PlayingAkinator(Akinator_t * akinator);


////////MAKEGRAPH_AKIN
void PrintNode_akin(FILE * dot_file, Akinator_t * akinator);
void PrintAkinator_akin(FILE * dot_file, Akinator_t * akinator);
void MakeGraph_akin(FILE * dot_file, Akinator_t * akinator);

void GenerateFolder(char * buffer, size_t buffer_size);
void GenerateFilename(char * buffer, size_t buffer_size, const char * folder);

void MakeImage(Akinator_t * akinator, char * folder, char ** png_name);
////////MAKEHTML_AKIN
FILE * CreateHTML(char * folder);
FILE * ContinueHTML(char * folder);

void WriteTitle_akin(FILE * HTML_file);
void WriteEnd_akin(FILE * HTML_file);
void MakeHTML(char * folder);
void FinalizeHTML(char * folder);
void PrintImageHTML (Akinator_t * akinator, char * folder);


#endif //AKINATOR_H