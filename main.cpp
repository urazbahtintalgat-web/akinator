#include "akinator.h"

#include "read_data_akinator.h"

#include <stdio.h>
#include <string>

int main() {
    ///////Akinator_t * akinator = AkinatorInit();
    
    /////char * aaa = NULL;
    /////size_t l = 0;
    /////getline(&aaa, &l, stdin);
    /////printf("%d\n\n\n", (int) l);
    //char * question;
    //size_t n;
    //getline(&question, &n, stdin);
    //char * correct_ans;
    //getline(&correct_ans, &n, stdin);
    //AkinatorAdd(akinator, question, correct_ans);
    //printf("%s", akinator->string);
    Akinator_t * akinator = NULL;
    FILE * data_file = fopen("data_file", "r");
    read_data_akin(&akinator, data_file);


    char folder[256];
    GenerateFolder(folder, 256);

    MakeHTML(folder);
    for (int i = 0; i < 5; i++){
        PlayingAkinator(akinator);
        PrintImageHTML(akinator, folder);
    }
    FinalizeHTML(folder);
    return 0;
}