#include <stdio.h>
#include <stdlib.h>

#define MAX 50

typedef struct spanningTree {
    int weight;
    int vertex1;
    int vertex2;
} ST;

typedef struct graphNode* graphPointer;
typedef struct graphNode {
    int data;
    graphPointer link;
};

int graph[MAX] = { 0 }, height[MAX] = { 0 };


ST insertion(ST tempST, ST arr[], int i) {
    arr[0] = tempST;
    if (i == 1) {
        arr[i] = tempST;
    }
    else {
        while (tempST.weight < arr[i - 1].weight) {
            arr[i] = arr[i - 1];
            i--;
        }
        arr[i] = tempST;
    }
}

void weightedUnion(int a, int b) {
    if (height[a] < height[b])
        graph[a] = b;
    else if (height[a] > height[b])
        graph[b] = a;
    else {
        graph[b] = a;
        height[a]++;
    }
}

int find(int a) {
    if (graph[a] == a)
        return a; 
    else
        return graph[a] = find(graph[a]);
}


int main() {
    FILE* fp;
    int result = fopen_s(&fp, "in.txt", "r");
    if (result != 0) {
        exit(0);
    }

    ST arr[MAX] = { 0 };

    int n;
    fscanf_s(fp, "%d", &n);
   
    int temp, count = 0;
    ST tempST = { 0 };
    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j <= n; j++) {
            fscanf_s(fp, "%d", &temp);
            if (temp != 0) {
                tempST.vertex1 = i;
                tempST.vertex2 = j;
                tempST.weight = temp;
                count++;
                insertion(tempST, arr, count);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        graph[i] = i;
        height[i] = 0;
    }

    for (int i = 1; i <= count; i++) {
        printf("%d (%d, %d)\n", arr[i].weight, arr[i].vertex1, arr[i].vertex2);
    }

    int matrix[MAX][MAX] = { 0 };


    for (int i = 1; i <= count; i++) {
        int a = find(arr[i].vertex1);
        int b = find(arr[i].vertex2);
        if (a != b) {
            weightedUnion(a, b);
            matrix[arr[i].vertex1][arr[i].vertex2] = arr[i].weight;
        }
    }

    printf("\n\n%d\n", n);
    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j <= n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    
    

    return 0;
}