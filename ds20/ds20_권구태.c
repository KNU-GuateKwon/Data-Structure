#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int si;
    char ci;
} Record;

Record* records = NULL;
int n = 0;

void merge(Record arr[], int left, int mid, int right, int key) {
    int i = left, j = mid + 1, k = 0;
    Record* temp = (Record*)malloc((right - left + 1) * sizeof(Record));
    while (i <= mid && j <= right) {
        int cond;
        if (key == 1) cond = arr[i].si >= arr[j].si;      
        else cond = arr[i].ci >= arr[j].ci;              
        if (cond) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left, k = 0; i <= right; i++, k++) arr[i] = temp[k];
    free(temp);
}

void mergeSort(Record arr[], int left, int right, int key) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid, key);
        mergeSort(arr, mid + 1, right, key);
        merge(arr, left, mid, right, key);
    }
}

void P1() {
    printf("문제 1:\n");
    FILE* fp;
    fopen_s(&fp, "in.txt", "r");
    if (!fp) {
        printf("실행되지 않음\n");
        return;
    }
    fscanf_s(fp, "%d %c", &n, &records[0].ci);
    fseek(fp, 0, SEEK_SET);

    // 파일 읽기
    records = (Record*)malloc(1000 * sizeof(Record)); 
    n = 0;
    while (fscanf_s(fp, "%d %c", &records[n].si, &records[n].ci) == 2) n++;
    fclose(fp);

    int key;
    printf("<scanf_s> ");
    scanf_s("%d", &key);
    mergeSort(records, 0, n - 1, key);

    for (int i = 0; i < n; i++)
        printf("%d %c\n", records[i].si, records[i].ci);
}

void swap(Record* a, Record* b) {
    Record t = *a;
    *a = *b;
    *b = t;
}

void heapify(Record arr[], int n, int i, int key) {
    int smallest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && ((key == 1 && arr[l].si < arr[smallest].si) || (key == 2 && arr[l].ci < arr[smallest].ci)))
        smallest = l;
    if (r < n && ((key == 1 && arr[r].si < arr[smallest].si) || (key == 2 && arr[r].ci < arr[smallest].ci)))
        smallest = r;
    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        heapify(arr, n, smallest, key);
    }
}

void buildMinHeap(Record arr[], int n, int key) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i, key);
}

void heapSort(Record arr[], int n, int key) {
    buildMinHeap(arr, n, key);
    printf("Min heap:\n");
    for (int i = 0; i < n; i++)
        printf("%d %c\n", arr[i].si, arr[i].ci);

    for (int i = n - 1; i >= 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0, key);
    }
}

void P2() {
    printf("문제 2:\n");
    FILE* fp = fopen("in.txt", "r");
    if (!fp) {
        printf("실행되지 않음\n");
        return;
    }

    int n2 = 0;
    Record* arr = (Record*)malloc(1000 * sizeof(Record));
    while (fscanf_s(fp, "%d %c", &arr[n2].si, &arr[n2].ci) == 2) n2++;
    fclose(fp);

    int key;
    printf("<scanf_s> ");
    scanf_s("%d", &key);

    heapSort(arr, n2, key);

    printf("Sorted list:\n");
    for (int i = 0; i < n2; i++)
        printf("%d %c\n", arr[i].si, arr[i].ci);


    free(arr);
}

void main() {
    records = (Record*)malloc(1000 * sizeof(Record));
    P1();
    P2();
    free(records);
}
