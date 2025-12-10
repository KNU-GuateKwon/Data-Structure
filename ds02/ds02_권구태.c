#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int fibo(int n) {
	if ((n - 2) >= 0) { return (fibo(n - 1) + fibo(n - 2)); }
	else {
		return n;
	}
}

int main() {
	printf("컴퓨터학부 2021115744 권구태\n");

	clock_t start, finish;
	double elapsed;
	int N;
	int* F;

	while (1) {
		printf("(scanf_s) ");
		scanf_s("%d", &N);

		if (N < 0 || N > 45) {
			exit(1);
		}
		F = (int*)malloc(sizeof(int) * (N + 1));

		start = clock();

		if (N == 0) {
			F[0] = 0;
			printf("Iterative: %d ", *(F));
		}
		else if (N == 1) {
			F[0] = 0;
			F[1] = 1;
			printf("Iterative: %d ", *(F + (1)));
		}
		else {
			F[0] = 0;
			F[1] = 1;

			int i;
			for (i = 2; i <= N; i++) {
				F[i] = F[i - 1] + F[i - 2];
			}

			printf("Iterative: %d ", *(F + (i - 1)));
		}

		
		free(F);

		finish = clock();
		
		elapsed = ((double)(finish)-(double)(start)) / CLOCKS_PER_SEC;
		printf("(%fms)\n", elapsed * 1000.0);

		start = clock();

		printf("Recursive %d ", fibo(N));

		finish = clock();

		elapsed = ((double)(finish)-(double)(start)) / CLOCKS_PER_SEC;
		printf("(%fms)\n", elapsed * 1000.0);
	}
	return 0;
}