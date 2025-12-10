#include <stdio.h>
#include <stdlib.h>


typedef struct listNode* listPointer;
typedef struct listNode {
	int data;
	listPointer link;
};

listPointer create(int data) {
	listPointer node;
	node = (listPointer)malloc(sizeof(struct listNode));
	node->link = NULL;
	node->data = data;
	return node;
}

void insert(listPointer* first, listPointer x, int data) {
	listPointer temp;
	temp = (listPointer)malloc(sizeof(struct listNode));
	temp->data = data;
	if (*first) {
		temp->link = x->link;
		x->link = temp;
	}
	else {
		temp->link = NULL;
		*first = temp;
	}
}

void p1() {
	printf("문제 1:\n");

	FILE *fp1;
	fopen_s(&fp1, "in.txt", "r");

	int num;
	fscanf_s(fp1, "%d", &num);
	listPointer first = create(num);
	listPointer first_bag = first;
	listPointer x = first;


	while (fscanf_s(fp1, "%d", &num) != EOF) {
		x->link = create(num);
		x = x->link;
	}

	listPointer temporary;
	while (first) {
		temporary = first;
		printf("%d (%d)\n", temporary->data, &temporary->link);
		first = first->link;
		free(temporary);
	}
}

void p2() {
	printf("문제 2:\n");

	FILE* fp1;
	fopen_s(&fp1, "in.txt", "r");

	int num;
	fscanf_s(fp1, "%d", &num);
	listPointer first = create(num);
	listPointer first_bag = first;
	listPointer x = first;


	while (fscanf_s(fp1, "%d", &num) != EOF) {
		x = create(num);
		x->link = first;
		first = x;
	}

	listPointer temporary;
	while (first) {
		temporary = first;
		printf("%d (%d)\n", temporary->data, &temporary->link);
		first = first->link;
		free(temporary);
	}
}

int main() {

	printf("컴퓨터학부 학번: 2021115744, 이름: 권구태\n");

	p1();
	p2();
	return 0;
}