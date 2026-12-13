#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row, col, value;
} term;

// Fast Transpose Function
void fast_transpose(term a[], term b[], int row_terms[], int starting_pos[]) {
    int i, j, num_cols = a[0].col;
    
    for (i = 0; i < num_cols; i++)
        row_terms[i] = 0;

    for (i = 1; i <= a[0].value; i++)
        row_terms[a[i].col]++;

    starting_pos[0] = 1;

    for (i = 1; i < num_cols; i++)
        starting_pos[i] = starting_pos[i-1] + row_terms[i-1];

    printf("\nRow Terms: ");
    for (i = 0; i < num_cols; i++)
        printf("%d ", row_terms[i]);

    printf("\nStarting Positions: ");
    for (i = 0; i < num_cols; i++)
        printf("%d ", starting_pos[i]);

    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].value = a[0].value;

    for (i = 1; i <= a[0].value; i++) {
        j = a[i].col;
        int pos = starting_pos[j]++;

        b[pos].row = a[i].col;
        b[pos].col = a[i].row;
        b[pos].value = a[i].value;
    }
}

// Print Triples
void display(term a[]) {
    int i;

    printf("\nRow\tCol\tValue\n");

    for (i = 0; i <= a[0].value; i++)
        printf("%d\t%d\t%d\n", a[i].row, a[i].col, a[i].value);
}

int main() {
    int r, c, i, j, k = 1;
    int *row_terms, *starting_pos;

    printf("Enter rows and columns: ");
    scanf("%d%d", &r, &c);

    term *a = malloc((r*c+1) * sizeof(term));
    term *b = malloc((r*c+1) * sizeof(term));

    row_terms = malloc(c * sizeof(int));
    starting_pos = malloc(c * sizeof(int));

    if (!a || !b || !row_terms || !starting_pos) {
        printf("Memory allocation failed!");
        free(a);
        free(b);
        free(row_terms);
        free(starting_pos);
        return 1;
    }

    a[0].row = r;
    a[0].col = c;
    a[0].value = 0;

    printf("Enter matrix elements:\n");

    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            int x;
            scanf("%d", &x);

            if (x != 0) {
                a[k].row = i;
                a[k].col = j;
                a[k].value = x;
                k++;
                a[0].value++;
            }
        }
    }

    printf("\nOriginal Matrix Triples:");
    display(a);

    fast_transpose(a, b, row_terms, starting_pos);

    printf("\n\nTransposed Matrix Triples:");
    display(b);

    printf("\nTriples are in row-major order.\n");

    free(a);
    free(b);
    free(row_terms);
    free(starting_pos);

    return 0;
}
