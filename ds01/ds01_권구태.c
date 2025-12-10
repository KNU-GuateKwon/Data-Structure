#include <stdio.h>
#include <stdlib.h>

void printMyInfo() {
  printf("컴퓨터학부 2021115744 권구태\n");
}

int main() {
  printMyInfo();

  FILE *fp;
  int n;
  int *L;

  int err = fopen_s(&fp, "in.txt", "r");
  if (err != 0) {
    printf("파일이 없습니다.\n");
    exit(1);
  }

  // n 읽기
  fscanf_s(fp, "%d", &n);
  printf("n: %d\n", n);

  // 배열 동적 할당
  L = (int*)malloc(sizeof(int) * n);
  if (L == NULL) {
    printf("메모리 할당 실패\n");
    exit(1);
  }

  // 배열 값 읽기
  for (int i = 0; i < n; i++) {
    fscanf_s(fp, "%d", &L[i]);
  }
  fclose(fp);

  // 최대값, 두 번째 최대값 찾기
  int max = -1, nd = -1;
  for (int i = 0; i < n; i++) {
    if (L[i] > max) max = L[i];
  }
  for (int i = 0; i < n; i++) {
    if (L[i] != max && L[i] > nd) nd = L[i];
  }

  printf("maximum: %d\n", max);
  printf("2nd maximum: %d\n", nd);

  // 사용자 입력 반복
  while (1) {
    int x;
    printf("(scanf_s) ");
    scanf_s("%d", &x);

    if (x < 0) break; // 음수 입력 시 종료

    int found = 0;
    for (int i = 0; i < n; i++) {
      if (L[i] == x) {
        printf("%d is in L[%d]\n", x, i + 1);
        found = 1;
        break;
      }
    }
    if (!found) {
      printf("%d is not in L\n", x);
    }
  }

  free(L);
  return 0;
}
