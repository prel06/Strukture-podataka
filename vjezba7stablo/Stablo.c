#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

typedef struct directory* dirPosition;
typedef struct directory {
    char name[50];
    dirPosition subDir;
    dirPosition next;
}directory;

typedef struct Stack* stackPosition;
typedef struct Stack {
    dirPosition dirLevel;
    stackPosition next;
}Stack;
int push(stackPosition head, dirPosition dir) {
    stackPosition novi = (stackPosition)malloc(sizeof(Stack));
    if (!novi) {
        return -1;
    }
    novi->dirLevel = dir;
    novi->next = head->next;
    head->next = novi;
    return 0;

}

dirPosition pop(stackPosition head) {
    stackPosition temp = head->next;
    dirPosition dir;



    if (!temp) return NULL;
    dir = temp->dirLevel;
    head->next = temp->next;
    free(temp);
    return dir;
}








int makedir(dirPosition P, char* name) {
    dirPosition novi, temp;


    for (temp = P->subDir; temp != NULL; temp = temp->next) {
        if (strcmp(temp->name, name) == 0) {
            printf("Direktorij '%s' vec postoji.\n", name);
            return -1;
        }
    }

    novi = (dirPosition)malloc(sizeof(directory));
    if (!novi) return -1;
    strcpy(novi->name, name);
    novi->subDir = NULL;
    novi->next = NULL;


    if (P->subDir == NULL) {
        P->subDir = novi;
    }
    else {
        temp = P->subDir;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = novi;
    }
    return 0;
}


void listDir(dirPosition P) {
    dirPosition temp = P->subDir;
    if (!temp) {
        printf("Prazno\n");
        return;
    }

    while (temp) {
        printf("%s\n", temp->name);
        temp = temp->next;
    }
}

dirPosition findDir(dirPosition P, char* name) {
    dirPosition temp = P->subDir;
    while (temp) {
        if (strcmp(temp->name, name) == 0)
            return temp;
        temp = temp->next;
    }
    return NULL;
}


void freeTree(dirPosition P) {
    if (!P) return;
    freeTree(P->subDir);
    freeTree(P->next);

    free(P);
}



void printPath(stackPosition head, dirPosition curr) {

    stackPosition s = head->next;
    char* names[100];
    int n = 0, i;
    while (s && n < 100) {
        names[n++] = s->dirLevel->name;
        s = s->next;
    }
    for (i = n - 1; i >= 0; i--)
        printf("%s\\", names[i]);
    printf("%s>", curr->name);
}



int main() {
    directory root;
    Stack stackHead;

    dirPosition curr;
    int choice;

    char name[50];

    strcpy(root.name, "C:");
    root.subDir = NULL;
    root.next = NULL;

    stackHead.dirLevel = NULL;

    stackHead.next = NULL;

    curr = &root;

    do {
        printf("\n1 - md\n2 - cd dir\n3 - cd..\n4 - dir\n5 - izlaz\n");
        printPath(&stackHead, curr);
        printf(" ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');

            continue;
        }

        switch (choice) {
        case 1:
            printf("Ime novog direktorija: ");
            scanf("%49s", name);
            makedir(curr, name);
            break;

        case 2: {
            dirPosition target;
            printf("U koji direktorij: ");
            scanf("%49s", name);
            target = findDir(curr, name);
            if (target) {
                push(&stackHead, curr);
                curr = target;
            }
            else {
                printf("Direktorij '%s' ne postoji.\n", name);
            }
            break;
        }




        case 3: {
            dirPosition parent = pop(&stackHead);
            if (parent)
                curr = parent;
            else
                printf("Vec ste u korijenskom direktoriju.\n");
            break;
        }

        case 4:
            listDir(curr);
            break;

        case 5:
            printf("Izlaz\n");
            break;

        default:
            printf("Poreska.\n");
        }
    } while (choice != 5);




    freeTree(root.subDir);
    while (pop(&stackHead));

    return 0;
}