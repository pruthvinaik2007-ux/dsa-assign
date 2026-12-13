 #include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll_no;
    char name[20];
    float marks;
};

int main() {
    int n, i, choice;
    float sum = 0, average;
    struct Student *ptr, *temp, *highest;

    // a. Get number of students
    printf("Enter number of students: ");
    scanf("%d", &n);

    // Dynamically allocate memory using malloc
    ptr = (struct Student *)malloc(n * sizeof(struct Student));

    if (ptr == NULL) {
        printf("Memory allocation failed!");
        return 1;
    }

    // b. Read student records
    for (i = 0; i < n; i++) {
        printf("\nEnter details of student %d\n", i + 1);

        printf("Roll number: ");
        scanf("%d", &(ptr + i)->roll_no);

        printf("Name: ");
        scanf("%19s", (ptr + i)->name);

        printf("Marks: ");
        scanf("%f", &(ptr + i)->marks);
    }

    // e. Ask whether to add 2 more students
    printf("\nDo you want to add 2 more students? (1-Yes / 0-No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        temp = (struct Student *)realloc(ptr, (n + 2) * sizeof(struct Student));

        if (temp == NULL) {
            printf("Memory reallocation failed!");
            free(ptr);
            return 1;
        }

        ptr = temp;

        for (i = n; i < n + 2; i++) {
            printf("\nEnter details of student %d\n", i + 1);

            printf("Roll number: ");
            scanf("%d", &(ptr + i)->roll_no);

            printf("Name: ");
            scanf("%19s", (ptr + i)->name);

            printf("Marks: ");
            scanf("%f", &(ptr + i)->marks);
        }

        n = n + 2;
    }

    // c. Calculate average and find highest marks
    highest = ptr;

    for (i = 0; i < n; i++) {
        sum += (ptr + i)->marks;

        if ((ptr + i)->marks > highest->marks) {
            highest = ptr + i;
        }
    }

    average = sum / n;

    // Display results
    printf("\n========== STUDENT RESULTS ==========\n");

    printf("Average Marks = %.2f\n", average);

    printf("\nStudent with Highest Marks:\n");
    printf("Roll Number: %d\n", highest->roll_no);
    printf("Name: %s\n", highest->name);
    printf("Marks: %.2f\n", highest->marks);

    // d. Free allocated memory
    free(ptr);
    ptr = NULL;

    printf("\nMemory freed successfully!\n");

    return 0;
}
