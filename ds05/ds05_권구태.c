#include <stdio.h>
#include <stdlib.h>


typedef struct {
	int coef;
	int expon;
} polynomial;


int main() {
	polynomial a[20] = { 0 }, b[20] = { 0 };
	int num_a = 0, num_b = 0;
	FILE* fp_a;
	FILE* fp_b;
	FILE* fp_c;


	int result_a = fopen_s(&fp_a, "file a.txt", "r");
	int result_b = fopen_s(&fp_b, "file b.txt", "r");
	int result_c = fopen_s(&fp_c, "file c.txt", "w");



	fscanf_s(fp_a, "%d\n", &num_a);
	fscanf_s(fp_b, "%d\n", &num_b);


	int* C = (int*)malloc(sizeof(int) * (num_a * 2 + num_b * 2));


	for (int i = 0; i < num_a; i++) {
		fscanf_s(fp_a, "%d ", &a[i].coef);
		fscanf_s(fp_a, "%d ", &a[i].expon);
	}
	for (int i = 0; i < num_b; i++) {
		fscanf_s(fp_b, "%d %d", &b[i].coef, &b[i].expon);
	}


	printf("컴퓨터학부 2021115744 권구태\n");



	int local_a = 0, local_b = 0, count_c = 0, count = 0;

	while (1) {

		if (a[local_a].expon > b[local_b].expon) {
			C[count_c++] = a[local_a].coef;
			C[count_c++] = a[local_a].expon;
			count++;
			local_a++;
			if (local_a == (num_a)) {
				break;
			}
		}
		else if (a[local_a].expon == b[local_b].expon) {
			int sum = a[local_a].coef + b[local_b].coef;
			if (sum) {
				C[count_c++] = sum;
				C[count_c++] = a[local_a].expon;
				count++;
			}
			local_a++;
			local_b++;
			if ((local_a == (num_a)) || (local_b == (num_b))) {
				break;
			}

		}
		else if (a[local_a].expon < b[local_b].expon) {
			C[count_c++] = b[local_b].coef;
			C[count_c++] = b[local_b].expon;
			local_b++;
			count++;
			if (local_b == (num_b)) {
				break;
			}
		}
		else {
			printf("fault\n");
		}
	}

	for (; local_a <= num_a - 1; local_a++) {
		C[count_c++] = a[local_a].coef;
		C[count_c++] = a[local_a].expon;
		count++;
	}
	for (; local_b <= num_b - 1; local_b++) {
		C[count_c++] = b[local_b].coef;
		C[count_c++] = b[local_b].expon;
		count++;
	}

	fprintf_s(fp_c, "컴퓨터학부 2021115744 권구태\n");

	fprintf_s(fp_c, "%d\n", count);
	printf("%d\n", count);

	for (int i = 0; i < count * 2; i++) {
		fprintf_s(fp_c, "%d ", C[i]);
		printf("%d ", C[i]);
	}

	free(C);
	
	return 0;
}