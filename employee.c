
#include "common.h"
#include <limits.h>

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

    while (1)
    {
        emp.id = getValidatedInt("Enter Employee ID: ", 1, INT_MAX);

        if (!employeeIdExists(emp.id))
            break;

        printf("This Employee ID already exists! Enter another ID.\n");
    }

    getValidatedLetters("Enter Employee Name (one word): ",
                        emp.name, sizeof(emp.name));

    emp.age = getValidatedInt("Enter Age (18-100): ", 18, 100);

    getValidatedLetters("Enter Department (one word): ",
                        emp.department, sizeof(emp.department));

    emp.salary = getValidatedFloat("Enter Salary: ",
                                   0.0f, 1000000000.0f);

    fp = fopen(EMPLOYEES_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    fprintf(fp, "%d %s %d %s %.2f\n",
            emp.id, emp.name, emp.age,
            emp.department, emp.salary);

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
                  &emp.id, emp.name, &emp.age,
                  emp.department, &emp.salary) == 5)
    {
        printf("%-8d %-20s %-8d %-18s %-12.2f\n",
               emp.id, emp.name, emp.age,
               emp.department, emp.salary);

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

    searchId = getValidatedInt("Enter Employee ID: ", 1, INT_MAX);

    fp = fopen(EMPLOYEES_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open employee file!\n");
        return;
    }

    while (fscanf(fp, "%d %49s %d %29s %f",
                  &emp.id, emp.name, &emp.age,
                  emp.department, &emp.salary) == 5)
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

    searchId = getValidatedInt("Enter Employee ID to update: ",
                               1, INT_MAX);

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
                  &emp.id, emp.name, &emp.age,
                  emp.department, &emp.salary) == 5)
    {
        if (emp.id == searchId)
        {
            found = 1;

            printf("\nEnter New Employee Details:\n");

            getValidatedLetters("Enter New Name: ",
                                emp.name, sizeof(emp.name));

            emp.age = getValidatedInt("Enter New Age (18-100): ",
                                      18, 100);

            getValidatedLetters("Enter New Department: ",
                                emp.department,
                                sizeof(emp.department));

            emp.salary = getValidatedFloat("Enter New Salary: ",
                                           0.0f, 1000000000.0f);
        }

        fprintf(temp, "%d %s %d %s %.2f\n",
                emp.id, emp.name, emp.age,
                emp.department, emp.salary);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (remove(EMPLOYEES_FILE) != 0)
        {
            printf("Unable to replace employee file!\n");
            remove("temp.txt");
            return;
        }

        if (rename("temp.txt", EMPLOYEES_FILE) != 0)
        {
            printf("Error saving updated employee record!\n");
            return;
        }

        printf("\nEmployee updated successfully!\n");
    }
    else
    {
        remove("temp.txt");
        printf("Employee not found!\n");
    }
}

/* Remove employee login account */
static int deleteEmployeeAccount(int employeeId)
{
    FILE *fp;
    FILE *temp;
    User user;
    int found = 0;

    fp = fopen(USERS_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open users file!\n");
        return 0;
    }

    temp = fopen("users_temp.txt", "w");

    if (temp == NULL)
    {
        printf("Unable to create temporary users file!\n");
        fclose(fp);
        return 0;
    }

    while (fscanf(fp, "%29s %29s %14s %d",
                  user.username, user.password,
                  user.role, &user.employeeId) == 4)
    {
        if (user.employeeId == employeeId &&
            strcmp(user.role, "Employee") == 0)
        {
            found = 1;
            continue;
        }

        fprintf(temp, "%s %s %s %d\n",
                user.username, user.password,
                user.role, user.employeeId);
    }

    fclose(fp);
    fclose(temp);

    if (remove(USERS_FILE) != 0)
    {
        printf("Unable to replace users file!\n");
        remove("users_temp.txt");
        return 0;
    }

    if (rename("users_temp.txt", USERS_FILE) != 0)
    {
        printf("Error saving users file!\n");
        return 0;
    }

    return found;
}

/* Delete employee record and login account */
void deleteEmployee(void)
{
    FILE *fp;
    FILE *temp;
    Employee emp;

    int deleteId;
    int found = 0;

    printf("\n===== DELETE EMPLOYEE =====\n");

    deleteId = getValidatedInt("Enter Employee ID to delete: ",
                               1, INT_MAX);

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
                  &emp.id, emp.name, &emp.age,
                  emp.department, &emp.salary) == 5)
    {
        if (emp.id == deleteId)
        {
            found = 1;
            continue;
        }

        fprintf(temp, "%d %s %d %s %.2f\n",
                emp.id, emp.name, emp.age,
                emp.department, emp.salary);
    }

    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove("temp.txt");
        printf("Employee not found!\n");
        return;
    }

    if (remove(EMPLOYEES_FILE) != 0)
    {
        printf("Unable to replace employee file!\n");
        remove("temp.txt");
        return;
    }

    if (rename("temp.txt", EMPLOYEES_FILE) != 0)
    {
        printf("Error saving employee records!\n");
        return;
    }

    if (deleteEmployeeAccount(deleteId))
    {
        printf("\nEmployee record and login account deleted successfully!\n");
        printf("This employee can no longer sign in.\n");
    }
    else
    {
        printf("\nEmployee record deleted successfully!\n");
        printf("No linked employee login account was found.\n");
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
                  &emp.id, emp.name, &emp.age,
                  emp.department, &emp.salary) == 5)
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
