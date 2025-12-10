#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct treeNode* treePointer;
typedef struct treeNode {
    int priority;
    treePointer left, right;
};

treePointer modifiedSearch(treePointer node, int priority) {
    if (node == NULL) return NULL;

    treePointer parent = NULL;
    while (node) {
        parent = node;
        if (priority == node->priority)
            return NULL; 
        else if (priority < node->priority)
            node = node->left;
        else
            node = node->right;
    }
    return parent;
}

treePointer findCurr(treePointer node, int priority) {
    while (node) {
        if (priority == node->priority) return node;
        else if (priority < node->priority) node = node->left;
        else node = node->right;
    }
    return NULL;
}

void insert(treePointer* node, int k) {
    treePointer temp = modifiedSearch(*node, k);
    if (temp == NULL && *node != NULL) return;

    treePointer ptr = (treePointer)malloc(sizeof(*ptr));
    ptr->priority = k;
    ptr->left = ptr->right = NULL;

    if (*node == NULL) {
        *node = ptr;
    }
    else {
        if (k < temp->priority)
            temp->left = ptr;
        else
            temp->right = ptr;
    }
}

treePointer queue[MAX];
int front, rear;

int push(treePointer node) {
    if (rear == MAX - 1) {
        printf("queue full\n");
        return 0;
    }
    queue[rear++] = node;
    return 1;
}
treePointer pop() {
    if (front == rear) return NULL;
    return queue[front++];
}

void level_order_print_tree(treePointer node) {
    if (node == NULL) return;
    front = 0; rear = 0;
    push(node);

    while (1) {
        treePointer temp = pop();
        if (temp == NULL) break;
        printf("%d ", temp->priority);
        if (temp->left) push(temp->left);
        if (temp->right) push(temp->right);
    }
    printf("\n");
}

treePointer deleteNode(treePointer root, int priority) {
    if (root == NULL) return root;

    if (priority < root->priority)
        root->left = deleteNode(root->left, priority);
    else if (priority > root->priority)
        root->right = deleteNode(root->right, priority);
    else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        else if (root->left == NULL) {
            treePointer temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            treePointer temp = root->left;
            free(root);
            return temp;
        }
        else {
            treePointer succParent = root;
            treePointer succ = root->right;
            while (succ->left != NULL) {
                succParent = succ;
                succ = succ->left;
            }

            root->priority = succ->priority;
            if (succParent->left == succ)
                succParent->left = succ->right;
            else
                succParent->right = succ->right;
            free(succ);
        }
    }
    return root;
}

int main() {
    FILE* fp;

    treePointer root = NULL;
    int recv;

    while (fscanf_s(fp, "%d", &recv) != EOF) {
        insert(&root, recv);
    }
    fclose(fp);

    int num;
    while (1) {
        level_order_print_tree(root);
        printf("Scanf: ");
        scanf_s("%d", &num);
        if (num == -1) break;

        treePointer curr = findCurr(root, num);
        if (!curr) {
            printf("not exist\n");
            continue;
        }

        root = deleteNode(root, num);
    }

    return 0;
}
