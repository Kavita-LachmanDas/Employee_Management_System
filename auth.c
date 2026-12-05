
#include "common.h"

/* Create data files if they do not exist */
void ensureDataFiles(void)
{
    FILE *fp;

    fp = fopen(USERS_FILE, "a");
    if (fp == NULL)
    {
        printf("Error opening users file!\n");
        return;
    }
    fclose(fp);

    fp = fopen(EMPLOYEES_FILE, "a");
    if (fp == NULL)
    {
        printf("Error opening employees file!\n");
        return;
    }
    fclose(fp);

    fp = fopen(ATTENDANCE_FILE, "a");
    if (fp == NULL)
    {
        printf("Error opening attendance file!\n");
        return;
    }
    fclose(fp);

    /* Add default admin if no admin exists */
    fp = fopen(USERS_FILE, "r");

    if (fp != NULL)
    {
        User temp;
        int adminFound = 0;

        while (fscanf(fp, "%29s %29s %14s %d",
                      temp.username,
                      temp.password,
                      temp.role,
                      &temp.employeeId) == 4)
        {
            if (strcmp(temp.role, "Admin") == 0)
            {
                adminFound = 1;
                break;
            }
        }

        fclose(fp);

        if (adminFound == 0)
        {
            fp = fopen(USERS_FILE, "a");

            if (fp != NULL)
            {
                fprintf(fp, "admin admin123 Admin 0\n");
                fclose(fp);
            }
        }
    }
}

/* Check whether username already exists */
int usernameExists(char username[])
{
    FILE *fp;
    User temp;

    fp = fopen(USERS_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%29s %29s %14s %d",
                  temp.username,
                  temp.password,
                  temp.role,
                  &temp.employeeId) == 4)
    {
        if (strcmp(temp.username, username) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* Admin Registration */
void adminSignUp(void)
{
    FILE *fp;
    User newUser;
    char registrationKey[30];

    printf("\n===== ADMIN SIGN UP =====\n");

    printf("Enter admin registration key: ");
    scanf("%29s", registrationKey);

    if (strcmp(registrationKey, "EMS2026") != 0)
    {
        printf("Invalid registration key!\n");
        return;
    }

    printf("Create username: ");
    scanf("%29s", newUser.username);

    if (usernameExists(newUser.username))
    {
        printf("Username already exists!\n");
        return;
    }

    printf("Create password: ");
    scanf("%29s", newUser.password);

    strcpy(newUser.role, "Admin");
    newUser.employeeId = 0;

    fp = fopen(USERS_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open users file!\n");
        return;
    }

    fprintf(fp, "%s %s %s %d\n",
            newUser.username,
            newUser.password,
            newUser.role,
            newUser.employeeId);

    fclose(fp);

    printf("Admin account created successfully!\n");
}

/* Employee Registration */
void employeeSignUp(void)
{
    FILE *fp;
    User newUser;
    int employeeId;

    printf("\n===== EMPLOYEE SIGN UP =====\n");

    printf("Enter your Employee ID: ");
    scanf("%d", &employeeId);

    if (!employeeIdExists(employeeId))
    {
        printf("Employee ID does not exist!\n");
        printf("Please contact the Admin first.\n");
        return;
    }

    fp = fopen(USERS_FILE, "r");

    if (fp != NULL)
    {
        User temp;

        while (fscanf(fp, "%29s %29s %14s %d",
                      temp.username,
                      temp.password,
                      temp.role,
                      &temp.employeeId) == 4)
        {
            if (temp.employeeId == employeeId &&
                strcmp(temp.role, "Employee") == 0)
            {
                printf("This employee already has an account!\n");
                fclose(fp);
                return;
            }
        }

        fclose(fp);
    }

    printf("Create username: ");
    scanf("%29s", newUser.username);

    if (usernameExists(newUser.username))
    {
        printf("Username already exists!\n");
        return;
    }

    printf("Create password: ");
    scanf("%29s", newUser.password);

    strcpy(newUser.role, "Employee");
    newUser.employeeId = employeeId;

    fp = fopen(USERS_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open users file!\n");
        return;
    }

    fprintf(fp, "%s %s %s %d\n",
            newUser.username,
            newUser.password,
            newUser.role,
            newUser.employeeId);

    fclose(fp);

    printf("Employee account created successfully!\n");
}

/* Sign In */
int signIn(User *loggedInUser)
{
    FILE *fp;
    User temp;
    char username[30];
    char password[30];
    int found = 0;

    printf("\n===== SIGN IN =====\n");

    printf("Enter username: ");
    scanf("%29s", username);

    printf("Enter password: ");
    scanf("%29s", password);

    fp = fopen(USERS_FILE, "r");

    if (fp == NULL)
    {
        printf("Users file not found!\n");
        return 0;
    }

    while (fscanf(fp, "%29s %29s %14s %d",
                  temp.username,
                  temp.password,
                  temp.role,
                  &temp.employeeId) == 4)
    {
        if (strcmp(username, temp.username) == 0 &&
            strcmp(password, temp.password) == 0)
        {
            *loggedInUser = temp;
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
    {
        printf("\nLogin successful!\n");
        printf("Welcome, %s!\n", loggedInUser->username);
        return 1;
    }

    printf("\nInvalid username or password!\n");
    return 0;
}
