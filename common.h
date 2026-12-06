
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* File Names */
#define USERS_FILE "users.txt"
#define EMPLOYEES_FILE "employees.txt"
#define ATTENDANCE_FILE "attendance.txt"

/* Employee Structure */
typedef struct
{
    int id;
    char name[50];
    int age;
    char department[30];
    float salary;

} Employee;

/* User Structure */
typedef struct
{
    char username[30];
    char password[30];
    char role[15];
    int employeeId;

} User;

/* Attendance Structure */
typedef struct
{
    int employeeId;
    char date[11];
    char status[20];
    char reason[100];

} Attendance;

/* Reusable Input Validation Functions */
int getValidatedInt(const char prompt[], int min, int max);

float getValidatedFloat(const char prompt[], float min, float max);

void getValidatedLetters(const char prompt[], char text[], int size);

void getValidatedUsername(const char prompt[], char username[], int size);

void getValidatedPassword(const char prompt[], char password[], int size);

void getValidatedDate(const char prompt[], char date[]);

/* Authentication Functions */
void ensureDataFiles(void);
int signIn(User *loggedInUser);
void employeeSignUp(void);
void adminSignUp(void);
int usernameExists(char username[]);

/* Employee Management Functions */
void addEmployee(void);
void viewEmployees(void);
void searchEmployee(void);
void updateEmployee(void);
void deleteEmployee(void);
void viewMyProfile(int employeeId);
int employeeIdExists(int employeeId);

/* Attendance Functions */
void markAttendance(void);
void viewAllAttendance(void);
void reviewLeaveRequests(void);
void requestLeave(int employeeId);
void viewMyAttendance(int employeeId);

/* Reports and Sorting Functions */
void showReportsMenu(void);
void showSalaryReport(void);
void showMonthlyAttendanceSummary(void);
void showDepartmentSummary(void);
void sortEmployeesBySalary(void);
void sortEmployeesById(Employee employees[], int count);

int binarySearchEmployee(
    Employee employees[],
    int count,
    int targetId
);

int linearSearchEmployee(
    Employee employees[],
    int count,
    int targetId
);

/* Dynamic Memory Function */
void showDynamicEmployeeAnalysis(void);

/* Dashboard Functions */
void adminMenu(User user);
void employeeMenu(User user);

#endif
