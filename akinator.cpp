#include "akinator.h"

#include <stdio.h>
#include <stdlib.h>
#include <string>

#include "working_with_person.h"

#define Fail 1

/**
 * @brief создает акинатора без какой либо информации и в корневую вершину кладет "unkown thing"
 */
Akinator_t * AkinatorInit(void) {
    Akinator_t * akin = (Akinator_t *) calloc (1, sizeof(Akinator_t));
    if (akin == NULL) {
        printf("ERROR: memory allocated failed %s:%d\n", __FILE__, __LINE__);
        return NULL;
    }

    akin->yes = NULL;
    akin->no = NULL;
    char * string = strdup("unknown thing");
    //char * string = (char *) calloc (strlen("unkown thing") + 1, sizeof(char));
    //strcpy(string, "unkown thing");
    akin->string = string;
    return akin;
}

void AkinatorDestroy(Akinator_t ** akinator) {
    if (akinator == NULL || *akinator == NULL) return;

    AkinatorDestroy(&(*akinator)->yes);
    AkinatorDestroy(&(*akinator)->no );

    (*akinator)->yes = NULL;
    (*akinator)->no  = NULL;
    free((*akinator)->string);
    free(*akinator);
    *akinator = NULL;
    return;
}

/**
 * @brief полностью инициализирует веришину с ответом
 * 
 * @param akinator указатель на указатель на вершину в которую будет положен аллоцированная вершина
 * @param answer   ответ на предидущий ответ которые сразу кладется в инициализированную вершину
 */
int AkinatorNodeInit(Akinator_t ** akinator, char * answer) {
    if (akinator == NULL || answer == NULL) {
        printf("ERROR: akinator or answer NULL pointer %s:%d\n", __FILE__, __LINE__);
        return 1;
    }

    // root 
    // / 
    //.   x
    *akinator = (Akinator_t *) calloc (1, sizeof(Akinator_t));
    if (*akinator == NULL) {
        free(answer);
        printf("ERROR: memory allocated failed %s:%d\n", __FILE__, __LINE__);
        return 1;
    }

    //char * string = (char *) calloc (strlen(answer) + 1, sizeof(char));
    //strcpy(string, answer);
    (*akinator)->string = answer;
    (*akinator)->yes = NULL;
    (*akinator)->no = NULL;
    return 0;
}

/**
 * @brief добавляет вопрос и продолжает раст дерева акинатора дальше.
 *        В нет кладется предидущий ответ а на его место кладется вопрос на который ответ не подошел
 * 
 * @param akinator указатель на нынешнюю вершину акинатора
 * @param question вопрос который будет положен в нынешнюю вершину
 * @param answer_yes тот ответ которого добивался пользователь но не получил
 */
int AkinatorAdd(Akinator_t * akinator, char * question, char * answer_yes) {
    if (akinator == NULL) {
        free(question);
        free(answer_yes);
        printf("ERROR: akinator NULL pointer %s:%d\n", __FILE__, __LINE__);
        return 1;
    }
    //char * question = (char *) calloc (strlen(question) + 1, sizeof(char));
    char * answer_no = strdup(akinator->string);
    
    if (AkinatorNodeInit(&akinator->yes, answer_yes) == Fail) {
        free(question);//////
        //free(answer_yes);
        AkinatorDestroy(&akinator->yes);
        printf("ERROR: adding node error %s:%d\n", __FILE__, __LINE__);
        return 1;
    }
    if (AkinatorNodeInit(&akinator->no, answer_no) == Fail) {
        free(question);//////
        //free(answer_yes);
        AkinatorDestroy(&akinator->no );
        AkinatorDestroy(&akinator->yes);
        printf("ERROR: adding node error %s:%d\n", __FILE__, __LINE__);
        return 1;
    }
    free(akinator->string);
    akinator->string = question;
    return 0;
}


/**
 * @brief Собственно сама игра в акинатора точнее один раунд
 *        Завершается либо победой акинатора, либо добавлением нового ответа и вопроса который отличаетс этот ответ
 */
int PlayingAkinator(Akinator_t * akinator) {
    if (akinator == NULL) {
        printf("ERROR: akinator NULL pointer %s:%d\n", __FILE__, __LINE__);
        return 1;
    }
    
    if (akinator->yes == NULL && akinator->no == NULL) {//дошли до ответа
        printf("Have you thought of this answer: %s?\n", akinator->string);

        if (AskYesOrNo() == 'y') {
            printf("PERFECT, AKINATOR WON!!!!\n");
            return 0;
        }//иначе нужно спросить что за вешь пользователь загадал

        printf("So please enter the feature that distinguishes your answer from this one\n");

        char * question = NULL;
        char * answer = NULL;
        size_t len = 0;

        if (getline(&question, &len, stdin) == -1) {
            printf("ERROR: reading question error %s:%d\n", __FILE__, __LINE__);
            return 1;
        }

        printf("And please enter your answer\n");

        question[strlen(question) - 1] = '\0';//убираю \n

        if (getline(&answer, &len, stdin) == -1) {
            printf("ERROR: reading answer error %s:%d\n", __FILE__, __LINE__);
            free(question);
            return 1;
        }
        answer[strlen(answer) - 1] = '\0';//убираю \n

        if (AkinatorAdd(akinator, question, answer) == Fail) {
            //free(question);
            //free(answer);
            return 1;
        }
        printf("NEXT TIME I WONT LOOSE\n");
        return 0;
    }

    //это не ответ те это вопрос

    printf("%s?\n", akinator->string);
    char ans = AskYesOrNo();
    if (ans == 'y') return PlayingAkinator(akinator->yes);
    if (ans == 'n') return PlayingAkinator(akinator->no );

    //если до этого дошло то это явоно ошибка
    return 1;
}





