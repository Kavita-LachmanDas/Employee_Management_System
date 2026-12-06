
#include "common.h"

/* Admin Menu */
void adminMenu(User user)
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("          ADMIN DASHBOARD\n");
        printf("====================================\n");
        printf("Welcome, %s!\n", user.username);
        printf("------------------------------------\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. Mark Attendance\n");
        printf("7. View All Attendance\n");
        printf("8. Review Leave Requests\n");
        printf("9. View Reports\n");
        printf("0. Logout\n");
        printf("------------------------------------\n");

        choice = getValidatedInt("Enter your choice: ", 0, 9);

        switch (choice)
        {
            case 1:
                addEmployee();
                break;
            case 2:
                viewEmployees();
                break;
            case 3:
                searchEmployee();
                break;
            case 4:
                updateEmployee();
                break;
            case 5:
                deleteEmployee();
                break;
            case 6:
                markAttendance();
                break;
            case 7:
                viewAllAttendance();
                break;
            case 8:
                reviewLeaveRequests();
                break;
            case 9:
                showReportsMenu();
                break;
            case 0:
                printf("\nAdmin logged out successfully!\n");
                break;
        }

    } while (choice != 0);
}

/* Employee Menu */
void employeeMenu(User user)
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("         EMPLOYEE DASHBOARD\n");
        printf("====================================\n");
        printf("Welcome, %s!\n", user.username);
        printf("------------------------------------\n");
        printf("1. View My Profile\n");
        printf("2. View My Attendance\n");
        printf("3. Request Leave\n");
        printf("0. Logout\n");
        printf("------------------------------------\n");

        choice = getValidatedInt("Enter your choice: ", 0, 3);

        switch (choice)
        {
            case 1:
                viewMyProfile(user.employeeId);
                break;
            case 2:
                viewMyAttendance(user.employeeId);
                break;
            case 3:
                requestLeave(user.employeeId);
                break;
            case 0:
                printf("\nEmployee logged out successfully!\n");
                break;
        }

    } while (choice != 0);
}

/* Main Function */
int main(void)
{
    int choice;
    User loggedInUser;

    ensureDataFiles();

    do
    {
        printf("\n========================================\n");
        printf("       EMPLOYEE MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf("1. Employee Sign Up\n");
        printf("2. Sign In\n");
        printf("0. Exit\n");
        printf("----------------------------------------\n");

        choice = getValidatedInt("Enter your choice: ", 0, 2);

        switch (choice)
        {
            case 1:
                employeeSignUp();
                break;

            case 2:
                if (signIn(&loggedInUser))
                {
                    if (strcmp(loggedInUser.role, "Admin") == 0)
                    {
                        adminMenu(loggedInUser);
                    }
                    else if (strcmp(loggedInUser.role, "Employee") == 0)
                    {
                        employeeMenu(loggedInUser);
                    }
                    else
                    {
                        printf("Invalid user role!\n");
                    }
                }
                break;

            case 0:
                printf("\nThank you for using Employee Management System!\n");
                printf("Goodbye!\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
