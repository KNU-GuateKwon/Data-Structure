#include <stdlib.h>
#include <stdio.h>

typedef struct treeNode* treePointer;
typedef struct treeNode {
	int priority;
	treePointer left, right;
};

int func_search(treePointer node, int priority) {
	int height = 0;
	treePointer for_search = (treePointer)malloc(sizeof(*for_search));
	for_search = node;

	while (for_search) {
		height++;
		if (for_search->priority == priority) {
			return height;
		}
		else if (priority > for_search->priority) {
			for_search = for_search->right;
		}
		else {
			for_search = for_search->left;
		}
	}
	return 0;
}

treePointer modifiedSearch(treePointer node, int priority) {
	if (node == NULL) {
		return NULL;
	}

	treePointer for_search = (treePointer)malloc(sizeof(*for_search));
	for_search = node;


	while (for_search) {
		if ((for_search)->priority == priority) {
			return NULL;
		}
		else if (priority > for_search->priority) {
			if (for_search->right == NULL) {
				return for_search;
			}
			else {
				for_search = for_search->right;
			}
		}
		else {
			if (for_search->left == NULL) {
				return for_search;
			}
			else {
				for_search = for_search->left;
			}
		}
	}
}

void insert(treePointer* node, int k) {
	treePointer ptr, temp = modifiedSearch(*node, k);
	if (temp || !(*node)) {
		ptr = (treePointer)malloc(sizeof(*ptr));
		ptr->priority = k;
		ptr->left = ptr->right = NULL;
		if ((*node)) {
			if (k < temp->priority) temp->left = ptr;
			else temp->right = ptr;
		}
		else {
			(*node) = ptr;
		}
	}
}

int main() {
	FILE* fp, * search;
	fopen_s(&fp, "in.txt", "r");
	fopen_s(&search, "search.txt", "r");

	treePointer root_bag, root = NULL;
	int recv, search_num;
	while (fscanf_s(fp, "%d ", &recv) != EOF) {
		insert(&root, recv);
	}


	while (fscanf_s(search, "%d ", &recv) != EOF) {
		int isin = func_search(root, recv);
		if (isin) {
			printf("%d ", isin);
		}
		else {
			printf("F ");
		}
	}

	return 0;
}