#include "working_with_person.h"

#include <stdio.h>

#include "akinator.h"

char AskYesOrNo(void) {
    char ans = 0;
    char c = 0;
    
    printf("enter 'y' or 'n'\n");
    do {
        ans = getchar();
        while ((c = getchar()) != '\n' && c != EOF);

        if (ans != 'y' && ans != 'n') {
            printf("you entered illigal answer\n");
        }
    } while (ans != 'y' && ans != 'n');

    return ans;
}

int AskQuestion(Akinator_t * akinator) {
    if (akinator->no == NULL && akinator->yes == NULL) {
        return 1;
    }
    printf("%s?\n", akinator->string);
    return 0;
}