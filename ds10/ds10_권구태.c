#include <stdio.h>
#include <stdlib.h>

#define COMPARE(a, b) ((a) > (b) ? 1 : ((a) < (b) ? -1 : 0))

typedef struct listNode* listPointer;
typedef struct listNode {
    int coef;
    int expon;
    listPointer link;
} listNode;

void insert(listPointer* first, listPointer* rear, int coef, int expon) {
    listPointer temp = (listPointer)malloc(sizeof(listNode));
    temp->coef = coef;
    temp->expon = expon;
    temp->link = NULL;

    if (*first == NULL) {
        *first = temp;
        *rear = temp;
    }
    else {
        (*rear)->link = temp;
        *rear = temp;
    }
}

listPointer padd(listPointer a, listPointer b) {
    listPointer c = NULL, rear = NULL;
    int sum;

    while (a && b) {
        switch (COMPARE(a->expon, b->expon)) {
        case 1: // a->expon > b->expon
            insert(&c, &rear, a->coef, a->expon);
            a = a->link;
            break;
        case -1: // a->expon < b->expon
            insert(&c, &rear, b->coef, b->expon);
            b = b->link;
            break;
        case 0: // a->expon == b->expon
            sum = a->coef + b->coef;
            if (sum != 0) {
                insert(&c, &rear, sum, a->expon);
            }
            a = a->link;
            b = b->link;
            break;
        }
    }

    while (a) {
        insert(&c, &rear, a->coef, a->expon);
        a = a->link;
    }
    while (b) {
        insert(&c, &rear, b->coef, b->expon);
        b = b->link;
    }

    return c;
}


void printPolynomial(listPointer p) {
    if (!p) {
        printf("0\n");
        return;
    }
    while (p) {
        printf("%d %d ", p->coef, p->expon);
        p = p->link;
    }
    printf("\n");
}

int main() {
    FILE* aFile, * bFile;
    fopen_s(&aFile, "a.txt", "r");
    fopen_s(&bFile, "b.txt", "r");

    if (!aFile || !bFile) {
        printf("파일 열기 실패\n");
        return 1;
    }

    listPointer a_first = NULL, a_rear = NULL;
    listPointer b_first = NULL, b_rear = NULL;

    int N, coef, expon;

    fscanf_s(aFile, "%d", &N);
    for (int i = 0; i < N; i++) {
        fscanf_s(aFile, "%d %d", &coef, &expon);
        insert(&a_first, &a_rear, coef, expon);
    }

    fscanf_s(bFile, "%d", &N);
    for (int i = 0; i < N; i++) {
        fscanf_s(bFile, "%d %d", &coef, &expon);
        insert(&b_first, &b_rear, coef, expon);
    }

    fclose(aFile);
    fclose(bFile);

    printf("컴퓨터학부 2021115744 권구태\n");

    listPointer c = NULL;
    c = padd(a_first, b_first);

    printPolynomial(c);



    return 0;
}
