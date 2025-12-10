#include <stdio.h>
#include <string.h>

#define MAX 10

char backwardStack[MAX][50];
char forwardStack[MAX][50];
char currentPage[50] = "HOME";

int topBack = -1;
int topForward = -1;

// Push into backward stack
void pushBack(char page[]) {
    if (topBack == MAX - 1) {
        printf("\nBackward History Full!\n");
        return;
    }
    strcpy(backwardStack[++topBack], page);
}

// Push into forward stack
void pushForward(char page[]) {
    if (topForward == MAX - 1) {
        printf("\nForward History Full!\n");
        return;
    }
    strcpy(forwardStack[++topForward], page);
}

// Pop from backward stack
void popBack(char page[]) {
    if (topBack == -1) {
        strcpy(page, "NULL");
    } else {
        strcpy(page, backwardStack[topBack--]);
    }
}

// Pop from forward stack
void popForward(char page[]) {
    if (topForward == -1) {
        strcpy(page, "NULL");
    } else {
        strcpy(page, forwardStack[topForward--]);
    }
}

// Clear forward stack
void clearForward() {
    topForward = -1;
}

void visitNewPage() {
    char newPage[50];
    printf("\nEnter page name: ");
    scanf("%s", newPage);

    pushBack(currentPage);   // Save current page into backward stack
    strcpy(currentPage, newPage);

    clearForward();   // Forward history gets cleared
    printf("\nCurrent Page: %s\n", currentPage);
}

void goBack() {
    if (topBack == -1) {
        printf("\nNo more pages to go BACK!\n");
        return;
    }

    pushForward(currentPage);

    char prevPage[50];
    popBack(prevPage);
    strcpy(currentPage, prevPage);

    printf("\nMoved BACK. Current Page: %s\n", currentPage);
}

void goForward() {
    if (topForward == -1) {
        printf("\nNo more pages to go FORWARD!\n");
        return;
    }

    pushBack(currentPage);

    char nextPage[50];
    popForward(nextPage);
    strcpy(currentPage, nextPage);

    printf("\nMoved FORWARD. Current Page: %s\n", currentPage);
}

void showHistory() {
    printf("\n--- Browser History ---\n");

    printf("\nCurrent Page: %s\n", currentPage);

    printf("\nBackward History:\n");
    for (int i = topBack; i >= 0; i--) {
        printf("%s\n", backwardStack[i]);
    }

    printf("\nForward History:\n");
    for (int i = topForward; i >= 0; i--) {
        printf("%s\n", forwardStack[i]);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n\n--- Browser Navigation System ---\n");
        printf("1. Visit New Page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Show Current Page & History\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: visitNewPage(); break;
            case 2: goBack(); break;
            case 3: goForward(); break;
            case 4: showHistory(); break;
            case 5: return 0;
            default: printf("\nInvalid choice!\n");
        }
    }
}
