#include <stdio.h>
#include <stdlib.h>

int readmatrix(const char* filename, int*** matrix, int* n, int* m) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }

    if (fscanf(file, "%d %d", n, m) != 2) {
        printf("Error: failed to read matrix dimensions from file\n");
        fclose(file);
        return 0;
    }

    if (*n <= 0 || *m <= 0) {
        printf("Error: invalid matrix dimensions %dx%d\n", *n, *m);
        fclose(file);
        return 0;
    }

    *matrix = (int**)malloc(*n * sizeof(int*));
    if (!*matrix) {
        printf("Error: memory allocation failed for matrix rows\n");
        fclose(file);
        return 0;
    }

    for (int i = 0; i < *n; i++) {
        (*matrix)[i] = (int*)malloc(*m * sizeof(int));
        if (!(*matrix)[i]) {
            printf("Error: memory allocation failed for row %d\n", i);

            for (int j = 0; j < i; j++) {
                free((*matrix)[j]);
            }
            free(*matrix);
            fclose(file);
            return 0;
        }

        for (int j = 0; j < *m; j++) {
            if (fscanf(file, "%d", &(*matrix)[i][j]) != 1) {
                printf("Error: failed to read element [%d][%d] from file\n", i, j);

                for (int k = 0; k <= i; k++) {
                    free((*matrix)[k]);
                }
                free(*matrix);
                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);
    return 1;
}

void freematrix(int** matrix, int n) {
    if (matrix) {
        for (int i = 0; i < n; i++) {
            if (matrix[i]) {
                free(matrix[i]);
            }
        }
        free(matrix);
    }
}

int minelem(int** matrix, int n, int m, int** B) {
    *B = (int*)malloc(n * sizeof(int));
    if (!*B) {
        printf("Error: memory allocation failed for min array\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        (*B)[i] = matrix[i][0];
        for (int j = 1; j < m; j++) {
            if (matrix[i][j] < (*B)[i]) {
                (*B)[i] = matrix[i][j];
            }
        }
    }
    return 1;
}

int summatrix(int** matrix, int n, int m) {
    int S = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            S += matrix[i][j];
        }
    }
    return S;
}

void replaceelement(int** matrix, int n, int m, int S) {
    if (n > 0 && m > 0) {
        matrix[n - 1][m - 1] = S;
    }
}

int writematrix(const char* filename, int** matrix, int n, int m) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file for writing");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (fprintf(file, "%d ", matrix[i][j]) < 0) {
                printf("Error: failed to write element [%d][%d] to file\n", i, j);
                fclose(file);
                return 0;
            }
        }
        if (fprintf(file, "\n") < 0) {
            printf("Error: failed to write newline to file\n");
            fclose(file);
            return 0;
        }
    }

    fclose(file);
    return 1;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int** matrix = NULL;
    int n, m;

    if (!readmatrix(argv[1], &matrix, &n, &m)) {
        return EXIT_FAILURE;
    }

    printf("Matrix %dx%d from file '%s'\n", n, m, argv[1]);

    int* B = NULL;

    if (!minelem(matrix, n, m, &B)) {
        freematrix(matrix, n);
        return EXIT_FAILURE;
    }

    printf("Minimum elements:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", B[i]);
    }
    printf("\n");

    int S = summatrix(matrix, n, m);
    printf("Sum all elements: %d\n", S);

    replaceelement(matrix, n, m, S);
    printf("Replaced last element [%d][%d] with sum %d\n", n - 1, m - 1, S);

    if (!writematrix(argv[1], matrix, n, m)) {
        printf("Error: failed to write matrix to file\n");
        free(B);
        freematrix(matrix, n);
        return EXIT_FAILURE;
    }

    printf("Matrix successfully written to file '%s'\n", argv[1]);

    free(B);
    freematrix(matrix, n);

    printf("Program completed successfully\n");
    return EXIT_SUCCESS;
}