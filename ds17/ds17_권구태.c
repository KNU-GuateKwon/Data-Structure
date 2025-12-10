#include <stdio.h>
#include <stdlib.h>

#define MAX 50

typedef struct graphNode* graphPointer;
typedef struct graphNode {
    int data;
    graphPointer link;
};


int visited[MAX] = { 0 };

graphPointer queue[MAX] = { 0 };

void enqueue(graphPointer node, int *rear) {
    queue[++(*rear)] = node;
}

graphPointer dequeue(int* front) {
    graphPointer temp = queue[++(*front)];
    queue[(*front)] = NULL;
    return temp;
}


void bfs(graphPointer node[], int input) {
    int front = -1, rear = -1;

    visited[input] = 1;
    printf("%d ", input);

    while (node[input]) {
        if (!visited[node[input]->data]) {
            enqueue(node[input], &rear);
            visited[node[input]->data] = 1;
        }
        node[input] = node[input]->link;
    }

    graphPointer temp;
    
    while (1) {
        if (rear == front) break;
        temp = dequeue(&front);
        printf("%d ", temp->data);

        while (node[temp->data]) {
            if (node[temp->data]) {
                if (!visited[node[temp->data]->data]) {
                    enqueue(node[temp->data], &rear);
                    visited[node[temp->data]->data] = 1;
                }
                node[temp->data] = node[temp->data]->link;
            }
            else {
                break;
            }
        }
    }
    printf("\n");
}

graphPointer attach(graphPointer* first, int data) {
    graphPointer temp = (graphPointer)malloc(sizeof(*temp));
    graphPointer curr = *first;

    temp->data = data;
    temp->link = NULL;

    if ((*first) == NULL) {
        (*first) = temp;
    }
    else {
        while (1) {
            if (curr->link == NULL) {
                curr->link = temp;
                break;
            }
            else {
                curr = curr->link;
            }
        }
    }
}

void checked_connected(graphPointer node[], int input) {
    int front = -1, rear = -1;

    visited[input] = 1;

    while (node[input]) {
        if (!visited[node[input]->data]) {
            enqueue(node[input], &rear);
            visited[node[input]->data] = 1;
        }
        node[input] = node[input]->link;
    }

    graphPointer temp;

    while (1) {
        if (rear == front) break;
        temp = dequeue(&front);

        while (node[temp->data]) {
            if (node[temp->data]) {
                if (!visited[node[temp->data]->data]) {
                    enqueue(node[temp->data], &rear);
                    visited[node[temp->data]->data] = 1;
                }
                node[temp->data] = node[temp->data]->link;
            }
            else {
                break;
            }
        }
    }
}

void init_visited() {
    for (int i = 0; i < MAX; i++) {
        visited[i] = 0;
    }
}

void init_first_bag(graphPointer first_bag[], graphPointer first[], int n) {
    for (int i = 1; i <= n; i++) {
        first_bag[i] = first[i];
    }
}

void print_vertex(graphPointer first_bag[], int n) {
    for (int i = 1; i <= n; i++) {
        printf("Vertex %d: ", i);
        while (first_bag[i]) {
            printf("%d ", first_bag[i]->data);
            first_bag[i] = first_bag[i]->link;
        }
        printf("\n");
    }
}


int main() {
    FILE* fp;
    int result = fopen_s(&fp, "in.txt", "r");
    if (result != 0) {
        exit(0);
    }

    int n;
    int input;
    int connected_component = 0;

    fscanf_s(fp, "%d", &n);

    graphPointer first[MAX] = { NULL }, first_bag[MAX];

    int temp;

    // n = 4, i = 2, j = 2 3 4
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j < i; j++) {
            fscanf_s(fp, "%d", &temp);
            if (temp == 1) {
                attach(&first[j], i);
                attach(&first[i], j);
            }
        }
    }

    init_first_bag(first_bag, first, n);

    printf("컴퓨터학부 2021115744 권구태\n");

    print_vertex(first_bag, n);
    init_first_bag(first_bag, first, n);

    while (1) {
        printf("scanf_s 입력: ");
        scanf_s("%d", &input);
        if (input == -1 || input <= 0 || input > 7) break;
        
        init_visited();
        bfs(first_bag, input);
        connected_component = 1;

        init_first_bag(first_bag, first, n);

        for (int i = 1; i <= n; i++) {
            if (!visited[i]) {
                checked_connected(first_bag, i);
                connected_component++;
            }
        }

        init_first_bag(first_bag, first, n);    
    }
    printf("\nconnected component 개수: %d\n", connected_component);


    return 0;
}