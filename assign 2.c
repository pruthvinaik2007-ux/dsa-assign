#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[20];
    int emp_id;

    enum { FULL_TIME, CONTRACT } type;

    union {
        float salary;

        struct {
            float hourly_rate;
            int hours_worked;
        } contract_info;

    } pay;

} Employee;

int main() {
    int n, i;
    float total_bill = 0, total_pay;

    Employee *ptr;

    // a. Read number of employees
    printf("Enter number of employees: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid number of employees!\n");
        return 1;
    }

    // Dynamically allocate memory
    ptr = (Employee *)malloc(n * sizeof(Employee));

    if (ptr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // b. Read employee details
    for (i = 0; i < n; i++) {

        printf("\nEnter details of Employee %d\n", i + 1);

        printf("Enter Name: ");
        scanf(" %19[^\n]", (ptr + i)->name);

        printf("Enter Employee ID: ");
        scanf("%d", &(ptr + i)->emp_id);

        printf("Enter Employee Type (0-Full Time, 1-Contract): ");
        scanf("%d", (int *)&(ptr + i)->type);

        if ((ptr + i)->type == FULL_TIME) {

            printf("Enter Monthly Salary: ");
            scanf("%f", &(ptr + i)->pay.salary);

        }
        else if ((ptr + i)->type == CONTRACT) {

            printf("Enter Hourly Rate: ");
            scanf("%f", &(ptr + i)->pay.contract_info.hourly_rate);

            printf("Enter Hours Worked: ");
            scanf("%d", &(ptr + i)->pay.contract_info.hours_worked);

        }
        else {
            printf("Invalid employee type!\n");
            free(ptr);
            return 1;
        }
    }

    // c. Print payslip for every employee
    printf("\n========== EMPLOYEE PAYSLIPS ==========\n");

    for (i = 0; i < n; i++) {

        printf("\nEmployee ID: %d\n", (ptr + i)->emp_id);
        printf("Employee Name: %s\n", (ptr + i)->name);

        if ((ptr + i)->type == FULL_TIME) {

            total_pay = (ptr + i)->pay.salary;

            printf("Employee Type: Full Time\n");
            printf("Monthly Salary: %.2f\n", total_pay);

        }
        else {

            total_pay = (ptr + i)->pay.contract_info.hourly_rate *
                        (ptr + i)->pay.contract_info.hours_worked;

            printf("Employee Type: Contract\n");
            printf("Hourly Rate: %.2f\n",
                   (ptr + i)->pay.contract_info.hourly_rate);

            printf("Hours Worked: %d\n",
                   (ptr + i)->pay.contract_info.hours_worked);

            printf("Total Pay: %.2f\n", total_pay);
        }

        total_bill += total_pay;

        printf("Total Employee Pay: %.2f\n", total_pay);
    }

    // d. Print total salary bill
    printf("\n========== COMPANY SALARY BILL ==========\n");

    printf("Total Salary Bill = %.2f\n", total_bill);

    // Free allocated memory
    free(ptr);
    ptr = NULL;

    printf("\nMemory freed successfully!\n");

    return 0;
}
