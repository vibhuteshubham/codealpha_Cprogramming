
#include <stdio.h>
#define MAX 10

void inputMatrix(int a[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            printf("Enter element [%d][%d]: ", i + 1, j + 1);
            scanf("%d", &a[i][j]);
        }
}

void displayMatrix(int a[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            printf("%d\t", a[i][j]);
        printf("\n");
    }
}

void addMatrix(int a[MAX][MAX], int b[MAX][MAX], int r, int c) {
    int result[MAX][MAX];

    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            result[i][j] = a[i][j] + b[i][j];

    printf("Addition Result:\n");
    displayMatrix(result, r, c);
}

void multiplyMatrix(int a[MAX][MAX], int b[MAX][MAX],
                    int r1, int c1, int c2) {
    int result[MAX][MAX] = {0};

    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++)
            for (int k = 0; k < c1; k++)
                result[i][j] += a[i][k] * b[k][j];

    printf("Multiplication Result:\n");
    displayMatrix(result, r1, c2);
}

void transposeMatrix(int a[MAX][MAX], int r, int c) {
    int result[MAX][MAX];

    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            result[j][i] = a[i][j];

    printf("Transpose Result:\n");
    displayMatrix(result, c, r);
}

int main() {
    int choice, a[MAX][MAX], b[MAX][MAX];
    int r1, c1, r2, c2;

    do {
        printf("\n--- MATRIX OPERATIONS ---\n");
        printf("1. Addition\n2. Multiplication\n3. Transpose\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2) {
            printf("Enter first matrix rows and columns: ");
            scanf("%d%d", &r1, &c1);

            if (r1 < 1 || r1 > MAX || c1 < 1 || c1 > MAX) {
                printf("Invalid size!\n");
                continue;
            }

            inputMatrix(a, r1, c1);

            printf("Enter second matrix rows and columns: ");
            scanf("%d%d", &r2, &c2);

            if (r2 < 1 || r2 > MAX || c2 < 1 || c2 > MAX) {
                printf("Invalid size!\n");
                continue;
            }

            inputMatrix(b, r2, c2);

            if (choice == 1) {
                if (r1 == r2 && c1 == c2)
                    addMatrix(a, b, r1, c1);
                else
                    printf("Matrix dimensions must be equal.\n");
            } else {
                if (c1 == r2)
                    multiplyMatrix(a, b, r1, c1, c2);
                else
                    printf("Invalid dimensions for multiplication.\n");
            }

        } else if (choice == 3) {
            printf("Enter rows and columns: ");
            scanf("%d%d", &r1, &c1);

            if (r1 < 1 || r1 > MAX || c1 < 1 || c1 > MAX) {
                printf("Invalid size!\n");
                continue;
            }

            inputMatrix(a, r1, c1);
            transposeMatrix(a, r1, c1);

        } else if (choice == 4) {
            printf("Program ended.\n");
        } else {
            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
