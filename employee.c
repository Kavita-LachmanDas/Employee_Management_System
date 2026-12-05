
#include "common.h"

/* Check whether an employee ID already exists */
int employeeIdExists(int id)
{
    FILE *fp;
    Employee emp;

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%d %49s %d %29s %f",
                  &emp.id,
                  emp.name,
                  &emp.age,
                  emp.department,
                  &emp.salary) == 5)
    {
        if (emp.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* Add a new employee */
void addEmployee(void)
{
    FILE *fp;
    Employee emp;

    printf("\n===== ADD EMPLOYEE =====\n");

    printf("Enter Employee ID: ");
    scanf("%d", &emp.id);

    if (emp.id <= 0 || employeeIdExists(emp.id))
    {
        printf("Invalid or already existing Employee ID!\n");
        return;
    }

    printf("Enter Employee Name (one word): ");
    scanf("%49s", emp.name);

    printf("Enter Age: ");
    scanf("%d", &emp.age);

    if (emp.age < 18 || emp.age > 100)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter Department (one word): ");
    scanf("%29s", emp.department);

    printf("Enter Salary: ");
    scanf("%f", &emp.salary);

    if (emp.salary < 0)
    {
        printf("Salary cannot be negative!\n");
        return;
    }

    fp = fopen(EMPLOYEES_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    fprintf(fp, "%d %s %d %s %.2f\n",
            emp.id,
            emp.name,
            emp.age,
            emp.department,
            emp.salary);

    fclose(fp);

    printf("\nEmployee added successfully!\n");
}

/* Display all employees */
void viewEmployees(void)
{
    FILE *fp;
    Employee emp;
    int count = 0;

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    printf("\n================ EMPLOYEE RECORDS ================\n");
    printf("%-8s %-20s %-8s %-18s %-12s\n",
           "ID", "NAME", "AGE", "DEPARTMENT", "SALARY");

    printf("--------------------------------------------------\n");

    while (fscanf(fp, "%d %49s %d %29s %f",
                  &emp.id,
                  emp.name,
                  &emp.age,
                  emp.department,
                  &emp.salary) == 5)
    {
        printf("%-8d %-20s %-8d %-18s %-12.2f\n",
               emp.id,
               emp.name,
               emp.age,
               emp.department,
               emp.salary);

        count++;
    }

    if (count == 0)
        printf("No employee records found!\n");

    fclose(fp);

    printf("--------------------------------------------------\n");
    printf("Total Employees: %d\n", count);
}

/* Search employee using ID */
void searchEmployee(void)
{
    FILE *fp;
    Employee emp;
    int searchId;
    int found = 0;

    printf("\n===== SEARCH EMPLOYEE =====\n");

    printf("Enter Employee ID: ");
    scanf("%d", &searchId);

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    while (fscanf(fp, "%d %49s %d %29s %f",
                  &emp.id,
                  emp.name,
                  &emp.age,
                  emp.department,
                  &emp.salary) == 5)
    {
        if (emp.id == searchId)
        {
            printf("\nEmployee Found!\n");
            printf("ID: %d\n", emp.id);
            printf("Name: %s\n", emp.name);
            printf("Age: %d\n", emp.age);
            printf("Department: %s\n", emp.department);
            printf("Salary: %.2f\n", emp.salary);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Employee not found!\n");
}

/* Update employee details */
void updateEmployee(void)
{
    FILE *fp;
    FILE *temp;
    Employee emp;
    int searchId;
    int found = 0;

    printf("\n===== UPDATE EMPLOYEE =====\n");

    printf("Enter Employee ID to update: ");
    scanf("%d", &searchId);

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %49s %d %29s %f",
                  &emp.id,
                  emp.name,
                  &emp.age,
                  emp.department,
                  &emp.salary) == 5)
    {
        if (emp.id == searchId)
        {
            found = 1;

            printf("Enter New Name: ");
            scanf("%49s", emp.name);

            printf("Enter New Age: ");
            scanf("%d", &emp.age);

            printf("Enter New Department: ");
            scanf("%29s", emp.department);

            printf("Enter New Salary: ");
            scanf("%f", &emp.salary);

            if (emp.age < 18 || emp.age > 100 ||
                emp.salary < 0)
            {
                printf("Invalid details! Update cancelled.\n");
                fclose(fp);
                fclose(temp);
                remove("temp.txt");
                return;
            }
        }

        fprintf(temp, "%d %s %d %s %.2f\n",
                emp.id,
                emp.name,
                emp.age,
                emp.department,
                emp.salary);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove(EMPLOYEES_FILE);
        rename("temp.txt", EMPLOYEES_FILE);
        printf("Employee updated successfully!\n");
    }
    else
    {
        remove("temp.txt");
        printf("Employee not found!\n");
    }
}

/* Delete employee record */
void deleteEmployee(void)
{
    FILE *fp;
    FILE *temp;
    Employee emp;
    int deleteId;
    int found = 0;

    printf("\n===== DELETE EMPLOYEE =====\n");

    printf("Enter Employee ID to delete: ");
    scanf("%d", &deleteId);

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %49s %d %29s %f",
                  &emp.id,
                  emp.name,
                  &emp.age,
                  emp.department,
                  &emp.salary) == 5)
    {
        if (emp.id == deleteId)
        {
            found = 1;
            continue;
        }

        fprintf(temp, "%d %s %d %s %.2f\n",
                emp.id,
                emp.name,
                emp.age,
                emp.department,
                emp.salary);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove(EMPLOYEES_FILE);
        rename("temp.txt", EMPLOYEES_FILE);
        printf("Employee deleted successfully!\n");
    }
    else
    {
        remove("temp.txt");
        printf("Employee not found!\n");
    }
}

/* Employee can view their own profile */
void viewMyProfile(int employeeId)
{
    FILE *fp;
    Employee emp;
    int found = 0;

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    while (fscanf(fp, "%d %49s %d %29s %f",
                  &emp.id,
                  emp.name,
                  &emp.age,
                  emp.department,
                  &emp.salary) == 5)
    {
        if (emp.id == employeeId)
        {
            printf("\n===== MY PROFILE =====\n");
            printf("Employee ID: %d\n", emp.id);
            printf("Name: %s\n", emp.name);
            printf("Age: %d\n", emp.age);
            printf("Department: %s\n", emp.department);
            printf("Salary: %.2f\n", emp.salary);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Profile not found!\n");
}
