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

void print_inorder(treePointer node) {
	if (node) {
		print_inorder(node->left);
		printf("%d ", node->data);
		print_inorder(node->right);
	}
}


void print_leafnode(treePointer node) {
	if (node) {
		print_leafnode(node->left);
		if ((node->left == NULL) && (node->right == NULL)) {
			printf("%d ", node->data);
		}
		print_leafnode(node->right);
	}
}

treePointer copy_tree(treePointer copy) {
	treePointer temp = (treePointer)malloc(sizeof(*temp));

	temp->data = copy->data;

	if ((copy->left == NULL) && (copy->right == NULL)) {
		temp->left = NULL;
		temp->right = NULL;
	}
	else {
		temp->left = copy_tree(copy->left);
		temp->right = copy_tree(copy->right);
	}

	return temp;
}


int main() {
	int n;
	printf("n: ");
	scanf_s("%d", &n);

	treePointer root = tree(n);

	print_inorder(root);
	printf("\n\n");

	//print_leafnode(root);
	printf("\n\n");

	//treePointer copy = copy_tree(root);
	//print_inorder(copy);
	printf("\n\n");


	return 0;
}