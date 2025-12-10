#include <stdio.h>
#include <stdlib.h> 
#include <string.h>


#define MAX 100

typedef struct {
	int key;
	char val[7];
} element;



int main() {
	FILE* fp, * fps;
	fopen_s(&fp, "in.txt", "r");
	fopen_s(&fps, "search.txt", "r");

	int count = 0;
	char temp[7] = { 0 };
	int D;
	printf("scanf_s ");
	scanf_s("%d", &D);

	element hash[MAX] = { 0 };

	while (fgets(temp, sizeof(temp), fp) != NULL) {
		int sum_key = 0;
		int divided_key = 0;


		int len = strlen(temp);
		if (temp[len - 1] == '\n') {
			len -= 1;
			temp[len] = '\0';
		}
		for (int i = 0; i < len; i++) {
			sum_key += temp[i];
		}

		divided_key = sum_key % D;
		while (1) {
			if (hash[divided_key].key != 0) {
				divided_key += 1;
				divided_key = divided_key % D;
			}
			else {
				hash[divided_key].key = sum_key;
				strcpy_s(hash[divided_key].val, 7, temp);
				break;
			}
		}
	}

	for (int i = 0; i < D; i++) {
		if (hash[i].key) {
			printf("%d: %s(%d)\n", i, hash[i].val, hash[i].key);
		}
		else {
			printf("%d: \n", i);
		}
	}

	
	while (fgets(temp, sizeof(temp), fps) != NULL) {
		int sum_key = 0;
		int divided_key = 0;


		int len = strlen(temp);
		if (temp[len - 1] == '\n') {
			len -= 1;
			temp[len] = '\0';
		}
		for (int i = 0; i < len; i++) {
			sum_key += temp[i];
		}

		divided_key = sum_key % D;

		while (1) {
			if (hash[divided_key].key == 0) {
				printf("%s: -1\n", temp);
				break;
			}
			else if (strcmp(hash[divided_key].val, temp) == 0) {
				printf("%s: %d\n", temp, divided_key);
				break;
			}
			else {
				divided_key += 1;
				divided_key = divided_key % D;
			}
		}
	}



	return 0;
}