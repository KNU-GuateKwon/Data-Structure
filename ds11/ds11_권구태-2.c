#include <stdio.h>
#include <stdlib.h>

typedef struct listNode* listPointer;
typedef struct listNode {
	int data;
	listPointer link;
} ;

void attach(listPointer * first, listPointer *last, int data) {
	listPointer temp;
	temp = (listPointer)malloc(sizeof(*temp));

	temp->data = data;
	temp->link = NULL;

	if (*first == NULL) {
		(*first) = temp;
		(*last) = temp;
	}
	else {
		(*last)->link = temp;
		(*last) = temp;
	}
}

void attach_first(listPointer* first, listPointer* last, int data) {
	listPointer temp;
	temp = (listPointer)malloc(sizeof(*temp));

	temp->data = data;

	if (*first == NULL) {
		temp->link = NULL;
		(*first) = temp;
		(*last) = temp;
	}
	else {
		temp->link = (*first);
		(*first) = temp;
	}
}

void p1() {
	FILE* fp;
	fopen_s(&fp, "in1.txt", "r");

	listPointer first = NULL, last = NULL;

	int N;

	fscanf_s(fp, "%d", &N);
	while (N >= 1) {
		attach(&first, &last, N);
		N /= 2;
	}

	printf("문제 1:\n");
	while (first) {
		printf("%d(%d)\n", first->data, &(first->data));
		first = first->link;
	}
}

void p2() {
	FILE* fp;
	fopen_s(&fp, "in2.txt", "r");

	listPointer first = NULL, last = NULL;

	int N;

	while (fscanf_s(fp, "%d", &N) != EOF) {
		if (N % 2 == 0) {
			attach(&first, &last, N);
		}
		else {
			attach_first(&first, &last, N);
		}
	}

	printf("\n\n문제 2:\n");
	while (first) {
		printf("%d(%d)\n", first->data, &(first->data));
		first = first->link;
	}
}

int main() {
	printf("컴퓨터학부 2021115744 권구태\n");
	p1();
	p2();

	return 0;
}