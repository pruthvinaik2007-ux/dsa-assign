#include <stdio.h>

typedef struct {
    int degree;
    float coef[101];
} polynomial;

// Read polynomial
polynomial read() {
    polynomial p;
    int i;

    printf("Enter degree: ");
    scanf("%d", &p.degree);

    printf("Enter coefficients from highest degree to constant:\n");

    for (i = 0; i <= p.degree; i++)
        scanf("%f", &p.coef[i]);

    return p;
}

// Add two polynomials
polynomial add(polynomial a, polynomial b) {
    polynomial c;
    int i, d = a.degree > b.degree ? a.degree : b.degree;

    c.degree = d;

    for (i = 0; i <= d; i++) {
        float x = 0, y = 0;

        if (i >= d - a.degree)
            x = a.coef[i - (d - a.degree)];

        if (i >= d - b.degree)
            y = b.coef[i - (d - b.degree)];

        c.coef[i] = x + y;
    }

    return c;
}

// Display polynomial
void display(polynomial p) {
    int i, exp, first = 1;

    for (i = 0; i <= p.degree; i++) {
        exp = p.degree - i;

        if (p.coef[i] == 0)
            continue;

        if (!first && p.coef[i] > 0)
            printf(" + ");
        else if (p.coef[i] < 0)
            printf(" - ");

        if (p.coef[i] < 0)
            printf("%.2f", -p.coef[i]);
        else
            printf("%.2f", p.coef[i]);

        if (exp > 1)
            printf("x^%d", exp);
        else if (exp == 1)
            printf("x");

        first = 0;
    }

    if (first)
        printf("0");

    printf("\n");
}

int main() {
    polynomial a, b, c;

    printf("Enter first polynomial:\n");
    a = read();

    printf("\nEnter second polynomial:\n");
    b = read();

    c = add(a, b);

    printf("\nFirst Polynomial: ");
    display(a);

    printf("Second Polynomial: ");
    display(b);

    printf("Sum: ");
    display(c);

    return 0;
}
