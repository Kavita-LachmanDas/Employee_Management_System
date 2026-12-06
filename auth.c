
#include "common.h"
#include <errno.h>
#include <limits.h>

/* Read a complete line safely */
static void readInput(char text[], int size)
{
    int ch;
    size_t length;

    if (fgets(text, size, stdin) == NULL)
    {
        printf("\nNo input received. Program is closing.\n");
        exit(EXIT_SUCCESS);
    }

    length = strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
    else
    {
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear extra characters */
            }

            text[0] = '\0';
        }
    }
}

/* Validate integer input */
int getValidatedInt(const char prompt[], int min, int max)
{
    char input[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", prompt);
        readInput(input, sizeof(input));

        errno = 0;
        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (input[0] != '\0' &&
            *end == '\0' &&
            errno != ERANGE &&
            value >= min &&
            value <= max)
        {
            return (int)value;
        }

        printf("Invalid input! Enter a number between %d and %d.\n",
               min, max);
    }
}

/* Validate float input */
float getValidatedFloat(const char prompt[], float min, float max)
{
    char input[100];
    char *end;
    float value;

    while (1)
    {
        printf("%s", prompt);
        readInput(input, sizeof(input));

        errno = 0;
        value = strtof(input, &end);

        while (isspace((unsigned char)*end))
            end++;

        if (input[0] != '\0' &&
            *end == '\0' &&
            errno != ERANGE &&
            value == value &&
            value >= min &&
            value <= max)
        {
            return value;
        }

        printf("Invalid input! Enter a valid amount between %.2f and %.2f.\n",
               min, max);
    }
}

/* Validate alphabet-only input */
void getValidatedLetters(const char prompt[], char text[], int size)
{
    int valid;
    int i;

    while (1)
    {
        printf("%s", prompt);
        readInput(text, size);

        valid = (text[0] != '\0');

        for (i = 0; text[i] != '\0'; i++)
        {
            if (!isalpha((unsigned char)text[i]))
            {
                valid = 0;
                break;
            }
        }

        if (valid)
            return;

        printf("Invalid input! Only alphabets are allowed. No spaces or numbers.\n");
    }
}

/* Validate username */
void getValidatedUsername(const char prompt[], char username[], int size)
{
    int valid;
    int i;

    while (1)
    {
        printf("%s", prompt);
        readInput(username, size);

        valid = (strlen(username) >= 3);

        for (i = 0; username[i] != '\0'; i++)
        {
            if (!isalpha((unsigned char)username[i]))
            {
                valid = 0;
                break;
            }
        }

        if (valid)
            return;

        printf("Invalid username! Use at least 3 alphabets only.\n");
    }
}

/* Validate password */
void getValidatedPassword(const char prompt[], char password[], int size)
{
    int valid;
    int i;

    while (1)
    {
        printf("%s", prompt);
        readInput(password, size);

        valid = (strlen(password) >= 6);

        for (i = 0; password[i] != '\0'; i++)
        {
            if (!isalnum((unsigned char)password[i]))
            {
                valid = 0;
                break;
            }
        }

        if (valid)
            return;

        printf("Invalid password! Use at least 6 letters or numbers. No spaces or special characters.\n");
    }
}

/* Validate DD-MM-YYYY date */
void getValidatedDate(const char prompt[], char date[])
{
    int day, month, year;
    int daysInMonth;
    int leapYear;
    int valid;
    int i;

    while (1)
    {
        printf("%s", prompt);
        readInput(date, 11);

        valid = (strlen(date) == 10);

        if (valid)
        {
            for (i = 0; i < 10; i++)
            {
                if (i == 2 || i == 5)
                {
                    if (date[i] != '-')
                        valid = 0;
                }
                else if (!isdigit((unsigned char)date[i]))
                {
                    valid = 0;
                }
            }
        }

        if (valid)
        {
            day = (date[0] - '0') * 10 + (date[1] - '0');
            month = (date[3] - '0') * 10 + (date[4] - '0');

            year = (date[6] - '0') * 1000 +
                   (date[7] - '0') * 100 +
                   (date[8] - '0') * 10 +
                   (date[9] - '0');

            leapYear = (year % 400 == 0 ||
                       (year % 4 == 0 && year % 100 != 0));

            if (month >= 1 && month <= 12 &&
                year >= 1900 && year <= 2100)
            {
                if (month == 2)
                    daysInMonth = leapYear ? 29 : 28;
                else if (month == 4 || month == 6 ||
                         month == 9 || month == 11)
                    daysInMonth = 30;
                else
                    daysInMonth = 31;

                if (day >= 1 && day <= daysInMonth)
                    return;
            }
        }

        printf("Invalid date! Enter a real date in DD-MM-YYYY format.\n");
    }
}

/* Create data files if they do not exist */
void ensureDataFiles(void)
{
    FILE *fp;
    User temp;
    int adminFound = 0;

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

    fp = fopen(USERS_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to read users file!\n");
        return;
    }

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

    if (!adminFound)
    {
        fp = fopen(USERS_FILE, "a");

        if (fp == NULL)
        {
            printf("Unable to create default admin!\n");
            return;
        }

        fprintf(fp, "admin admin123 Admin 0\n");
        fclose(fp);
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

    while (1)
    {
        printf("Enter admin registration key: ");
        readInput(registrationKey, sizeof(registrationKey));

        if (strcmp(registrationKey, "EMS2026") == 0)
            break;

        printf("Invalid registration key! Try again.\n");
    }

    while (1)
    {
        getValidatedUsername("Create username: ",
                             newUser.username,
                             sizeof(newUser.username));

        if (!usernameExists(newUser.username))
            break;

        printf("Username already exists! Choose another username.\n");
    }

    getValidatedPassword("Create password: ",
                         newUser.password,
                         sizeof(newUser.password));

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

    printf("\nAdmin account created successfully!\n");
}

/* Employee Registration */
void employeeSignUp(void)
{
    FILE *fp;
    User newUser;
    User temp;
    int employeeId;
    int accountExists = 0;

    printf("\n===== EMPLOYEE SIGN UP =====\n");

    employeeId = getValidatedInt("Enter your Employee ID: ", 1, INT_MAX);

    if (!employeeIdExists(employeeId))
    {
        printf("Employee ID does not exist!\n");
        printf("Please contact the Admin first.\n");
        return;
    }

    fp = fopen(USERS_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open users file!\n");
        return;
    }

    while (fscanf(fp, "%29s %29s %14s %d",
                  temp.username,
                  temp.password,
                  temp.role,
                  &temp.employeeId) == 4)
    {
        if (temp.employeeId == employeeId &&
            strcmp(temp.role, "Employee") == 0)
        {
            accountExists = 1;
            break;
        }
    }

    fclose(fp);

    if (accountExists)
    {
        printf("This employee already has an account!\n");
        return;
    }

    while (1)
    {
        getValidatedUsername("Create username: ",
                             newUser.username,
                             sizeof(newUser.username));

        if (!usernameExists(newUser.username))
            break;

        printf("Username already exists! Choose another username.\n");
    }

    getValidatedPassword("Create password: ",
                         newUser.password,
                         sizeof(newUser.password));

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

    printf("\nEmployee account created successfully!\n");
}

/* Sign In */
int signIn(User *loggedInUser)
{
    FILE *fp;
    User temp;
    char username[30];
    char password[30];

    printf("\n===== SIGN IN =====\n");

    getValidatedUsername("Enter username: ",
                         username,
                         sizeof(username));

    getValidatedPassword("Enter password: ",
                         password,
                         sizeof(password));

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
            fclose(fp);

            printf("\nLogin successful!\n");
            printf("Welcome, %s!\n", loggedInUser->username);

            return 1;
        }
    }

    fclose(fp);

    printf("\nInvalid username or password!\n");
    return 0;
}
