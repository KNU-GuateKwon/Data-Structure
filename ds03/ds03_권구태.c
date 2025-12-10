#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int r = 0;

void recursive(int F[], int left, int right, int search) {
	if (left <= right) {
		int mid = (left + right) / 2;
		if (search < F[mid]) {
			recursive(F, left, mid - 1, search);
		}
		else if (search == F[mid]) {
			printf("Recursive: %d", mid);
			r = 1;
		}
		else if (search > F[mid]) {
			recursive(F, mid + 1, right, search);
		}
	}
	return;
}


int main() {
	printf("컴퓨터학부 2021115744 권구태\n");

	clock_t start, finish;
	double elapsed;
	int N;
	int* F;
	FILE *fp;

	while (1) {
		int count = 0;
		int sequentialFlag = 0;
		int iterativeFlag = 0;
		int count_bag = 0;
		r = 0;

		printf("(scanf_s) ");
		scanf_s("%d", &N);

		if (N <= 0) {
			exit(1);
		}
		F = (int*)malloc(sizeof(int) * (100 + 1));

		fopen_s(&fp, "in.txt", "r");

		int temp;
		fscanf_s(fp, "%d", &temp);
		int i = 0;
		while (fscanf_s(fp, "%d", &F[i]) != EOF) {
			i++;
			count++;
		}


		count_bag = count;

		printf("(화면 출력)\n");

		start = clock();

		while (count_bag--) {
			if (*(F + count_bag) == N) {
				printf("Sequential: %d ", count_bag);
				sequentialFlag = 1;
			}
		}
		if (sequentialFlag == 0) {
			printf("Sequential: Fail ");
		}

		finish = clock();

		elapsed = ((double)(finish)-(double)(start)) / CLOCKS_PER_SEC;
		printf("<%fms>\n", elapsed * 1000.0);



		start = clock();

		int left, right, mid;

		left = 0;
		right = count - 1;

		while (left <= right) {
			mid = (left + right) / 2;

			if (N > F[mid]) {
				left = mid + 1;
			}
			if (N == F[mid]) {
				printf("Iterative: %d", mid);
				iterativeFlag = 1;
				break;
			}
			if (N < F[mid]) {
				right = mid - 1;
			}
		}
		if (iterativeFlag == 0) {
			printf("Iterative: Fail");
		}
		finish = clock();

		elapsed = ((double)(finish)-(double)(start)) / CLOCKS_PER_SEC;
		printf("<%fms>\n", elapsed * 1000.0);




		start = clock();

		left = 0;
		right = count - 1;
		mid = (left + right) / 2;

		recursive(F, left, right, N);
		if (r == 0) {
			printf("Recursive: Fail");
		}
		

		finish = clock();

		elapsed = ((double)(finish)-(double)(start)) / CLOCKS_PER_SEC;
		printf("<%fms>\n", elapsed * 1000.0);


		free(F);
	}
}