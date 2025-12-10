#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define SWAP(a, b, c) c = a, a = b, b = c

typedef	struct {
	int i;
	int j;
	int vertex;
} element;

void quickSort(element a[], int left, int right) {
	int pivot, i, j;
	element temp;

	if (left < right) {
		i = left;
		j = right + 1;
		pivot = a[left].vertex;
		do {
			do i++; while (a[i].vertex < pivot);
			do j--; while (a[j].vertex > pivot);
			if (i < j) SWAP(a[i], a[j], temp);
		} while (i < j);
		SWAP(a[left], a[j], temp);
		quickSort(a, left, j - 1);
		quickSort(a, j + 1, right);
	}
}

void merge(element a[], element merge[], int i, int m, int n) {
	int j, k, t;
	j = m + 1;
	k = i;

	while (i <= m && j <= n) {
		if (a[i].vertex <= a[j].vertex) {
			merge[k++] = a[i++];
		}
		else {
			merge[k++] = a[j++];
		}
	}

	if (i > m) {
		for (t = j; t <= n; t++) {
			merge[k++] = a[t];
		}
	}
	else {
		for (t = i; t <= m; t++) {
			merge[k++] = a[t];
		}
	}
}

void mergePass(element initList[], element mergedList[], int n, int s) {
	int i, j;
	for (i = 1; i <= n - 2 * s + 1; i += 2*s) {
		merge(initList, mergedList, i, i + s - 1, i + 2 * s - 1);
	}
	if (i + s - 1 < n) {
		merge(initList, mergedList, i, i + s - 1, n);
	}
	else {
		for (j = i; j <= n; j++) {
			mergedList[j] = initList[j];
		}
	}
}

void mergeSort(element a[], int n) {
	int s = 1;
	element extra[MAX];
	while (s < n) {
		mergePass(a, extra, n, s);
		s *= 2;
		mergePass(extra, a, n, s);
		s *= 2;
	}
}

void printArray(element a[], int len) {
	for (int i = 1; i <= len; i++) {
		printf("%d (%d, %d)\n",  a[i].vertex, a[i].i, a[i].j);
	}
}

int main() {
	element merge[MAX] = { 0 };
	element merged[MAX] = { 0 };
	element quick[MAX] = { 0 };

	FILE* fp;
	fopen_s(&fp, "in.txt", "r");

	int n;
	fscanf_s(fp, "%d", &n);

	int temp;
	int count = 0;
	for (int i = 1; i < n; i++) {
		for (int j = 1; j <= n - i; j++) {
			fscanf_s(fp, "%d", &temp);
			if (temp != 0) {
				quick[++count].i = i;
				quick[count].j = j;
				quick[count].vertex = temp;

				merge[count].i = i;
				merge[count].j = j;
				merge[count].vertex = temp;
			}
		}	
	}
	printf("컴퓨터학부 2021115744 권구태\n\n");
	printf("quick\n");
	quickSort(quick, 1, count);
	printArray(quick, count);
	printf("\n\nmerge\n");
	mergeSort(merge, count);
	printArray(merge, count);

	return 0;
}