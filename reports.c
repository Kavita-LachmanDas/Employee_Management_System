
#include "common.h"

/* Load employee records from file */
int loadEmployees(Employee employees[])
{
    FILE *fp;
    int count = 0;

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
        return 0;

    while (count < 1000 &&
           fscanf(fp, "%d %49s %d %29s %f",
                  &employees[count].id,
                  employees[count].name,
                  &employees[count].age,
                  employees[count].department,
                  &employees[count].salary) == 5)
    {
        count++;
    }

    fclose(fp);

    return count;
}

/* Salary Report */
void showSalaryReport(void)
{
    Employee employees[1000];
    int count, i;
    float totalSalary = 0;

    count = loadEmployees(employees);

    printf("\n========== SALARY REPORT ==========\n");

    if (count == 0)
    {
        printf("No employee records found!\n");
        return;
    }

    printf("%-8s %-20s %-15s\n",
           "ID", "NAME", "SALARY");

    for (i = 0; i < count; i++)
    {
        printf("%-8d %-20s %-15.2f\n",
               employees[i].id,
               employees[i].name,
               employees[i].salary);

        totalSalary += employees[i].salary;
    }

    printf("-----------------------------------\n");
    printf("Total Salary Expense: %.2f\n", totalSalary);
    printf("Average Salary: %.2f\n", totalSalary / count);
}

/* Monthly Attendance Summary */
void showMonthlyAttendanceSummary(void)
{
    FILE *fp;
    Attendance att;

    int present = 0;
    int absent = 0;
    int leave = 0;
    int pending = 0;
    int rejected = 0;

    int monthNumber;
    int year;
    char month[8];
    char recordMonth[8];

    printf("\n===== MONTHLY ATTENDANCE SUMMARY =====\n");

    monthNumber = getValidatedInt("Enter Month (1-12): ", 1, 12);
    year = getValidatedInt("Enter Year (1900-2100): ", 1900, 2100);

    snprintf(month, sizeof(month), "%02d-%04d", monthNumber, year);

    fp = fopen(ATTENDANCE_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    while (fscanf(fp, "%d %10s %19s",
                  &att.employeeId,
                  att.date,
                  att.status) == 3)
    {
        if (strlen(att.date) == 10)
        {
            recordMonth[0] = att.date[3];
            recordMonth[1] = att.date[4];
            recordMonth[2] = att.date[5];
            recordMonth[3] = att.date[6];
            recordMonth[4] = att.date[7];
            recordMonth[5] = att.date[8];
            recordMonth[6] = att.date[9];
            recordMonth[7] = '\0';

            if (strcmp(month, recordMonth) == 0)
            {
                if (strcmp(att.status, "Present") == 0)
                    present++;

                else if (strcmp(att.status, "Absent") == 0)
                    absent++;

                else if (strcmp(att.status, "Leave") == 0)
                    leave++;

                else if (strcmp(att.status, "Pending") == 0)
                    pending++;

                else if (strcmp(att.status, "Rejected") == 0)
                    rejected++;
            }
        }
    }

    fclose(fp);

    printf("\nMonth: %s\n", month);
    printf("Present Records: %d\n", present);
    printf("Absent Records: %d\n", absent);
    printf("Approved Leave Records: %d\n", leave);
    printf("Pending Requests: %d\n", pending);
    printf("Rejected Requests: %d\n", rejected);
}


/* Department Summary */
void showDepartmentSummary(void)
{
    Employee employees[1000];
    char departments[1000][30];
    int departmentCount[1000];

    int count, i, j;
    int found;
    int totalDepartments = 0;

    count = loadEmployees(employees);

    if (count == 0)
    {
        printf("No employee records found!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        found = 0;

        for (j = 0; j < totalDepartments; j++)
        {
            if (strcmp(employees[i].department,
                       departments[j]) == 0)
            {
                departmentCount[j]++;
                found = 1;
                break;
            }
        }

        if (!found)
        {
            strcpy(departments[totalDepartments],
                   employees[i].department);

            departmentCount[totalDepartments] = 1;
            totalDepartments++;
        }
    }

    printf("\n===== DEPARTMENT SUMMARY =====\n");

    for (i = 0; i < totalDepartments; i++)
    {
        printf("%-20s Employees: %d\n",
               departments[i],
               departmentCount[i]);
    }
}

/* Bubble Sort: Sort by Salary */
void sortEmployeesBySalary(void)
{
    Employee employees[1000];
    Employee temp;

    int count, i, j;

    count = loadEmployees(employees);

    if (count == 0)
    {
        printf("No employees to sort!\n");
        return;
    }

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (employees[j].salary >
                employees[j + 1].salary)
            {
                temp = employees[j];
                employees[j] = employees[j + 1];
                employees[j + 1] = temp;
            }
        }
    }

    printf("\n===== EMPLOYEES SORTED BY SALARY =====\n");

    for (i = 0; i < count; i++)
    {
        printf("ID: %d | Name: %s | Salary: %.2f\n",
               employees[i].id,
               employees[i].name,
               employees[i].salary);
    }
}

/* Selection Sort: Sort by Employee ID */
void sortEmployeesById(Employee employees[], int count)
{
    int i, j, minIndex;
    Employee temp;

    for (i = 0; i < count - 1; i++)
    {
        minIndex = i;

        for (j = i + 1; j < count; j++)
        {
            if (employees[j].id < employees[minIndex].id)
            {
                minIndex = j;
            }
        }

        if (minIndex != i)
        {
            temp = employees[i];
            employees[i] = employees[minIndex];
            employees[minIndex] = temp;
        }
    }
}

/* Linear Search */
int linearSearchEmployee(Employee employees[],
                         int count,
                         int targetId)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (employees[i].id == targetId)
            return i;
    }

    return -1;
}

/* Binary Search: Array must be sorted by ID */
int binarySearchEmployee(Employee employees[],
                         int count,
                         int targetId)
{
    int low = 0;
    int high = count - 1;
    int mid;

    while (low <= high)
    {
        mid = (low + high) / 2;

        if (employees[mid].id == targetId)
            return mid;

        else if (employees[mid].id < targetId)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return -1;
}

/* Reports Menu */
void showReportsMenu(void)
{
    int choice;

    Employee employees[1000];
    int count;
    int id;
    int result;

    do
    {
        printf("\n========== REPORTS MENU ==========\n");
        printf("1. Salary Report\n");
        printf("2. Monthly Attendance Summary\n");
        printf("3. Department Summary\n");
        printf("4. Sort Employees by Salary\n");
        printf("5. Search Employee (Linear Search)\n");
        printf("6. Search Employee (Binary Search)\n");
        printf("7. Dynamic Memory and Ragged Array Demo\n");
        printf("0. Back to Main Menu\n");

        choice = getValidatedInt("Enter your choice: ", 0, 7);

        switch (choice)
        {
            case 1:
                showSalaryReport();
                break;

            case 2:
                showMonthlyAttendanceSummary();
                break;

            case 3:
                showDepartmentSummary();
                break;

            case 4:
                sortEmployeesBySalary();
                break;

            case 5:
                count = loadEmployees(employees);

                if (count == 0)
                {
                    printf("No employee records available to search!\n");
                    break;
                }

                id = getValidatedInt("Enter Employee ID: ", 1, 2147483647);

                result = linearSearchEmployee(employees, count, id);

                if (result != -1)
                    printf("Employee Found: %s\n", employees[result].name);
                else
                    printf("Employee not found!\n");

                break;

            case 6:
                count = loadEmployees(employees);

                if (count == 0)
                {
                    printf("No employee records available to search!\n");
                    break;
                }

                sortEmployeesById(employees, count);

                id = getValidatedInt("Enter Employee ID: ", 1, 2147483647);

                result = binarySearchEmployee(employees, count, id);

                if (result != -1)
                    printf("Employee Found: %s\n", employees[result].name);
                else
                    printf("Employee not found!\n");

                break;

            case 7:
                showDynamicEmployeeAnalysis();
                break;

            case 0:
                printf("Returning to menu...\n");
                break;
        }

    } while (choice != 0);
}


/* Dynamic Memory and Ragged Array Implementation */
void showDynamicEmployeeAnalysis(void)
{
    FILE *fp;

    Employee *employees;
    Employee temp;

    int count = 0;
    int capacity = 2;

    int i, j;
    int departmentCount = 0;
    int found;

    char (*departmentNames)[30];

    int *departmentCounts;
    int *positions;
    int **departmentEmployeeIds;

    /* 1. Allocate initial employee memory using malloc */
    employees = (Employee *)malloc(
        capacity * sizeof(Employee)
    );

    if (employees == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        free(employees);
        return;
    }

    /* 2. Read employee records and increase memory using realloc */
    while (fscanf(fp, "%d %49s %d %29s %f",
                  &temp.id,
                  temp.name,
                  &temp.age,
                  temp.department,
                  &temp.salary) == 5)
    {
        if (count == capacity)
        {
            capacity = capacity * 2;

            Employee *newEmployees;

            newEmployees = (Employee *)realloc(
                employees,
                capacity * sizeof(Employee)
            );

            if (newEmployees == NULL)
            {
                printf("Memory expansion failed!\n");

                fclose(fp);
                free(employees);
                return;
            }

            employees = newEmployees;
        }

        employees[count] = temp;
        count++;
    }

    fclose(fp);

    if (count == 0)
    {
        printf("No employee records found!\n");
        free(employees);
        return;
    }

    /* 3. Allocate department memory */
    departmentNames = (char (*)[30])malloc(
        count * sizeof(*departmentNames)
    );

    departmentCounts = (int *)calloc(
        count, sizeof(int)
    );

    positions = (int *)calloc(
        count, sizeof(int)
    );

    departmentEmployeeIds = (int **)malloc(
        count * sizeof(int *)
    );

    if (departmentNames == NULL ||
        departmentCounts == NULL ||
        positions == NULL ||
        departmentEmployeeIds == NULL)
    {
        printf("Department memory allocation failed!\n");

        free(employees);
        free(departmentNames);
        free(departmentCounts);
        free(positions);
        free(departmentEmployeeIds);

        return;
    }

    /* 4. Find unique departments and count employees */
    for (i = 0; i < count; i++)
    {
        found = 0;

        for (j = 0; j < departmentCount; j++)
        {
            if (strcmp(employees[i].department,
                       departmentNames[j]) == 0)
            {
                departmentCounts[j]++;
                found = 1;
                break;
            }
        }

        if (!found)
        {
            strcpy(departmentNames[departmentCount],
                   employees[i].department);

            departmentCounts[departmentCount] = 1;

            departmentCount++;
        }
    }

    /* 5. Allocate different-sized rows: Ragged Array */
    for (i = 0; i < departmentCount; i++)
    {
        departmentEmployeeIds[i] = (int *)malloc(
            departmentCounts[i] * sizeof(int)
        );

        if (departmentEmployeeIds[i] == NULL)
        {
            printf("Ragged array allocation failed!\n");

            for (j = 0; j < i; j++)
            {
                free(departmentEmployeeIds[j]);
            }

            free(departmentEmployeeIds);
            free(departmentNames);
            free(departmentCounts);
            free(positions);
            free(employees);

            return;
        }
    }

    /* 6. Store employee IDs in their department rows */
    for (i = 0; i < count; i++)
    {
        for (j = 0; j < departmentCount; j++)
        {
            if (strcmp(employees[i].department,
                       departmentNames[j]) == 0)
            {
                departmentEmployeeIds[j][positions[j]] =
                    employees[i].id;

                positions[j]++;
                break;
            }
        }
    }

    /* 7. Display dynamic employee analysis */
    printf("\n===== DYNAMIC EMPLOYEE ANALYSIS =====\n");

    printf("Total Employees: %d\n", count);
    printf("Allocated Employee Capacity: %d\n", capacity);
    printf("Total Departments: %d\n", departmentCount);

    for (i = 0; i < departmentCount; i++)
    {
        printf("\nDepartment: %s\n", departmentNames[i]);

        printf("Employee IDs: ");

        for (j = 0; j < departmentCounts[i]; j++)
        {
            printf("%d ", departmentEmployeeIds[i][j]);
        }

        printf("\nTotal Employees: %d\n",
               departmentCounts[i]);
    }

    /* 8. Release allocated memory */
    for (i = 0; i < departmentCount; i++)
    {
        free(departmentEmployeeIds[i]);
    }

    free(departmentEmployeeIds);
    free(departmentNames);
    free(departmentCounts);
    free(positions);
    free(employees);

    printf("\nDynamic memory released successfully!\n");
}