#include <stdio.h>
#include <stdlib.h>

typedef struct treeNode* treePointer;
typedef struct treeNode {
	int data;
	treePointer right, left;
};

treePointer tree(int data) {
	treePointer temp;
	temp = (treePointer)malloc(sizeof(*temp));

	temp->data = data;

	if (data > 5) {
		temp->left = NULL;
		temp->right = NULL;
	}
	else {
		temp->left = tree(data * 2);
		temp->right = tree(data + 2);
	}

	return temp;
}

typedef struct {
	treePointer data[100];
	int front, rear;
} Queue;

void initQueue(Queue* q) { q->front = q->rear = 0; }
int isEmpty(Queue* q) { return q->front == q->rear; }
void enqueue(Queue* q, treePointer node) { q->data[q->rear++] = node; }
treePointer dequeue(Queue* q) { return q->data[q->front++]; }

void levelOrder(treePointer root) {
	if (!root) return;

	Queue q;
	initQueue(&q);
	enqueue(&q, root);

	while (!isEmpty(&q)) {
		treePointer curr = dequeue(&q);
		printf("%d ", curr->data);
		if (curr->left) enqueue(&q, curr->left);
		if (curr->right) enqueue(&q, curr->right);
	}
}

int main() {
	printf("2021115744 컴퓨터학부 권구태\n");
	int n;
	printf("Scanf_s 입력\nn: ");
	scanf_s("%d", &n);

	treePointer root = tree(n);

	levelOrder(root);

	return 0;
}
