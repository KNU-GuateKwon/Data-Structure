#include <stdio.h>
#include <stdlib.h>

#define MAX_COL 100

typedef struct {
	int row;
	int col;
	int value;
} sparse;

int main() {

	FILE* fp1, * fp2;
	sparse m1[20], m2[20];
	
	int result1 = fopen_s(&fp1, "in.txt", "r");
	int result2 = fopen_s(&fp2, "output.txt", "w");

	if ((result1 == 0) && (result2 == 0)) {
		fscanf_s(fp1, "%d %d", &m1[0].row, &m1[0].col);

		int local_row = m1[0].row, local_col = m1[0].col;

		int* M = (int*)malloc(sizeof(int) * local_row * local_col);
		int non_zero_count = 0;
		int i = 0;
		while(fscanf_s(fp1, "%d ", &M[i]) != EOF) {
			if (M[i]) {
				m1[non_zero_count + 1].row = i / local_col;
				m1[non_zero_count + 1].col = i % local_col;
				m1[non_zero_count + 1].value = M[i];
				non_zero_count++;
			}
			i++;
		}
		m1[0].value = non_zero_count;

		printf("컴퓨터학부 2021115744 권구태\n");
		printf("%d %d %d\n", local_row, local_col, non_zero_count);
		for (int i = 1; i <= non_zero_count; i++) {
			printf("%d %d %d\n", m1[i].row, m1[i].col, m1[i].value);
		}

		int row_term[MAX_COL] = { 0 }, starting_point[MAX_COL] = { 0 };

		int j = 0;
		for (i = 1; i <= non_zero_count; i++) {
			row_term[m1[i].col]++;
		}
		starting_point[0] = 1;
		for (i = 1; i < local_col; i++) {
			starting_point[i] = starting_point[i - 1] + row_term[i - 1];
		}
		for (i = 1; i <= non_zero_count; i++) {
			j = starting_point[m1[i].col]++; // 얘가 j를 업 시키는게 아니라 자기 자신을 업 시키니까 가능
			m2[j].col = m1[i].row;
			m2[j].row = m1[i].col;
			m2[j].value = m1[i].value;
		}

		fprintf_s(fp2, "%d %d %d\n", m1[0].row, m1[0].col, m1[0].value);
		for (int i = 1; i <= non_zero_count; i++) {
			fprintf_s(fp2, "%d %d %d\n", m2[i].row, m2[i].col, m2[i].value);
		}

	}


	return 0;
}