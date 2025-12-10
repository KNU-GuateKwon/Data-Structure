#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20

typedef struct {
	int row;
	int col;
	int dir;
} stack;

int main() {
	int maze[MAX][MAX] = { 0 };
	int visited[MAX][MAX] = { 0 };
	int top = -1;

	// 북, 북동, 동, 동남, 남, 남서, 서, 북서
	// 1 2 3 4 5 6 7 8
	int dx[8] = { -1, -1, 0, 1, 1, 1, 0, -1}; // row
	int dy[8] = { 0, 1, 1, 1, 0, -1, -1, -1}; // col


	stack arr[MAX * MAX];

	FILE* fp1, * fp2;

	fopen_s(&fp1, "in.txt", "r");
	fopen_s(&fp2, "output.txt", "w");

	char line[MAX + 2];
	char one;
	int flag = 1;
	int maze_size = 0;
	int i, j = 1;

	while (fgets(line, MAX, fp1) != NULL) {

		if (flag == 1) {
			maze_size = strlen(line) - 1;
			if (maze_size > MAX) {
				printf("미로의 사이즈가 너무 큽니다.\n");
				exit(1);
			}

			for (i = 0; i <= maze_size + 1; i++) {
				maze[0][i] = 1;
				maze[i][0] = 1;
				maze[i][maze_size + 1] = 1;
				maze[maze_size + 1][i] = 1;
			}
			flag = 0;
		}
		for (i = 1; i <= maze_size; i++) {
			one = line[i - 1];
			maze[j][i] = (one == '0') ? 0 : 1;
		}
		j++;
	}

	int s, t, u, v;
	printf("컴퓨터학부 2021115744 권구태\nScanf_s\n");
	scanf_s("%d %d %d %d", &s, &t, &u, &v);

	if (maze[s][t] == 1) {
		printf("잘못 입력하였습니다.\n");
	}

	int next_x, next_y;

	// init
	top++;
	arr[top].row = s;
	arr[top].col = t;
	arr[top].dir = 0;
	visited[arr[top].row][arr[top].col] = 1;


	while (1) {
		// 다음 position
		next_x = arr[top].row + dx[arr[top].dir];
		next_y = arr[top].col + dy[arr[top].dir];

		// 벽 아니고 && 기존에 방문했던 곳이 아니면, 갈 수 있음
		if ((maze[next_x][next_y] == 0) && (visited[next_x][next_y] == 0)) {
			top++;
			arr[top].row = next_x;
			arr[top].col = next_y;
			arr[top].dir = 0;
			visited[arr[top].row][arr[top].col] = 1;
		}
		else {
			arr[top].dir++;

			// 다음으로 갈 곳이 없음 -> 되돌아 가야 함.
			if (arr[top].dir > 7) {
				arr[top].row = 0;
				arr[top].col = 0;
				top--;
				if (top == -1) {
					break;
				}
			}
		}



		if ((arr[top].row == u) && (arr[top].col == v)) {
			break;
		}
	}
	
	if (top == -1) {
		fprintf(fp2, "No path");
	}
	else {
		int path[MAX][MAX] = { 0 };
		for (i = 0; i <= top; i++) {
			path[arr[i].row][arr[i].col] = 1;
		}

		for (i = 1; i <= maze_size; i++) {
			for (j = 1; j <= maze_size; j++) {
				if (path[i][j]) fprintf(fp2, "x ");
				else fprintf(fp2, "%d ", maze[i][j]);
			}
			fprintf(fp2, "\n");
		}

	}



	fclose(fp1);
	fclose(fp2);

	return 0;
}