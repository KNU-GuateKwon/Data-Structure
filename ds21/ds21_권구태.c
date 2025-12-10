#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    char arr[6];
} element;

int digit(element a, int i, int r) {
    char ch = a.arr[i];
    //printf("%s\n", a.arr);
    switch (ch) {
        case '0': return 0;
        case '1': return 1;
        case '2': return 2;
        case '3': return 3;
        case '4': return 4;
        case '5': return 5;
        case '6': return 6;
        case '7': return 7;
        case '8': return 8;
        case '9': return 9;
        case 'A': return 10;
        case 'B': return 11;
        case 'C': return 12;
        case 'D': return 13;
        case 'E': return 14;
        case 'F': return 15;
    }
    return -1;
}

int radixSort(element a[], int link[], int d, int r, int n) {
    int front[16] = { 0 }, rear[16] = { 0 };
    int i, bin, current, first, last;

    first = 1;
    for (i = 1; i < n; i++) link[i] = i + 1;
    link[n] = 0;

    for (i = d - 1; i >= 0; i--) {

        for (bin = 0; bin < r; bin++) {
            front[bin] = 0;
            rear[bin] = 0;
        }

        for (current = first; current; current = link[current]) {
            bin = digit(a[current], i, r);

            if (front[bin] == 0)
                front[bin] = current;
            else
                link[rear[bin]] = current;

            rear[bin] = current;
        }

        for (bin = 0; bin < r && !front[bin]; bin++);

        first = front[bin];
        last = rear[bin];

        for (bin++; bin < r; bin++) {
            if (front[bin]) {
                link[last] = front[bin];
                last = rear[bin];
            }
        }

        link[last] = 0;
    }

    return first;
}

int main() {

    element a[MAX];
    int link[MAX];
    int row = 1;

    FILE* fp;
    fopen_s(&fp, "in.txt", "r");

    while (fgets(a[row].arr, sizeof(a[row].arr), fp)) {
        a[row].arr[4] = '\0';
        printf("%s\n", a[row].arr);

        row++;
    }
    row--;


    fclose(fp);

    int start = radixSort(a, link, 4, 16, row);

    int cur = start;
    while (cur != 0) {
        printf("%s\n", a[cur].arr);
        cur = link[cur];
    }

    return 0;
}
