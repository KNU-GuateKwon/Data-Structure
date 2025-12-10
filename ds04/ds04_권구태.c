#include <stdio.h>
#include <stdlib.h>

int r = 0;

void recursive(char F[], int left, int right, char search) {
	if (left <= right) {
		int mid = (left + right) / 2;
		if (search < F[mid]) {
			recursive(F, left, mid - 1, search);
		}
		else if (search == F[mid]) {
			printf("Recursive: %d\n", mid);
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

	char N;
	char* F;
	FILE* fp;

	int count = 0;
	int sequentialFlag = 0;
	int iterativeFlag = 0;
	int count_bag = 0;

	F = (char*)malloc(sizeof(char) * 26);
	fopen_s(&fp, "in.txt", "r");

	int i = 0;
	while (fscanf_s(fp, "%c ", &F[i]) != EOF) {
		i++;
		count++;
	}


	printf("L:");
	for (int j = 0; j < count; j++) {
		printf("%c", F[j]);
	}
	printf("\n");

	printf("(scanf_s) ");
	while (scanf_s(" %c", &N, 1)) {
		sequentialFlag = 0;
		iterativeFlag = 0;
		count_bag = count;
		r = 0;
		
		if (N > 122 || N < 97) {
			break;
		}

		printf("(화면 출력)\n");


		while (count_bag--) {
			if (F[count_bag] == N) {
				printf("Sequential: %d\n", count_bag);
				sequentialFlag = 1;
			}
		}
		if (sequentialFlag == 0) {
			printf("Sequential: -1\n");
		}



		int left, right, mid;

		left = 0;
		right = count - 1;

		while (left <= right) {
			mid = (left + right) / 2;

			if (N > F[mid]) {
				left = mid + 1;
			}
			if (N == F[mid]) {
				printf("Iterative: %d\n", mid);
				iterativeFlag = 1;
				break;
			}
			if (N < F[mid]) {
				right = mid - 1;
			}
		}
		if (iterativeFlag == 0) {
			printf("Iterative: -1\n");
		}


		left = 0;
		right = count - 1;
		mid = (left + right) / 2;

		recursive(F, left, right, N);
		if (r == 0) {
			printf("Recursive: -1\n");
		}

		printf("(scanf_s) ");
	}

	free(F);
}