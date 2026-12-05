
#include "common.h"

/* Mark employee attendance */
void markAttendance(void)
{
    FILE *fp;
    Attendance att;
    int choice;

    printf("\n===== MARK ATTENDANCE =====\n");

    printf("Enter Employee ID: ");
    scanf("%d", &att.employeeId);

    if (!employeeIdExists(att.employeeId))
    {
        printf("Employee not found!\n");
        return;
    }

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%10s", att.date);

    printf("\n1. Present\n");
    printf("2. Absent\n");
    printf("3. Leave\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            strcpy(att.status, "Present");
            break;

        case 2:
            strcpy(att.status, "Absent");
            break;

        case 3:
            strcpy(att.status, "Leave");
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    fp = fopen(ATTENDANCE_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    fprintf(fp, "%d %s %s\n",
            att.employeeId,
            att.date,
            att.status);

    fclose(fp);

    printf("Attendance marked successfully!\n");
}

/* View attendance of all employees */
void viewAllAttendance(void)
{
    FILE *fp;
    Attendance att;
    int count = 0;

    fp = fopen(ATTENDANCE_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    printf("\n========== ALL ATTENDANCE RECORDS ==========\n");
    printf("%-12s %-15s %-15s\n",
           "EMPLOYEE ID", "DATE", "STATUS");

    printf("--------------------------------------------\n");

    while (fscanf(fp, "%d %10s %19s",
                  &att.employeeId,
                  att.date,
                  att.status) == 3)
    {
        printf("%-12d %-15s %-15s\n",
               att.employeeId,
               att.date,
               att.status);

        count++;
    }

    if (count == 0)
        printf("No attendance records found!\n");

    fclose(fp);

    printf("--------------------------------------------\n");
    printf("Total Records: %d\n", count);
}

/* Employee requests leave */
void requestLeave(int employeeId)
{
    FILE *fp;
    Attendance att;

    printf("\n===== LEAVE REQUEST =====\n");

    if (!employeeIdExists(employeeId))
    {
        printf("Employee record not found!\n");
        return;
    }

    att.employeeId = employeeId;

    printf("Enter Leave Date (DD-MM-YYYY): ");
    scanf("%10s", att.date);

    strcpy(att.status, "Pending");

    fp = fopen(ATTENDANCE_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    fprintf(fp, "%d %s %s\n",
            att.employeeId,
            att.date,
            att.status);

    fclose(fp);

    printf("Leave request submitted successfully!\n");
}

/* Admin reviews pending leave requests */
void reviewLeaveRequests(void)
{
    FILE *fp;
    FILE *temp;
    Attendance att;
    int found = 0;
    int choice;

    fp = fopen(ATTENDANCE_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    temp = fopen("attendance_temp.txt", "w");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    printf("\n===== REVIEW LEAVE REQUESTS =====\n");

    while (fscanf(fp, "%d %10s %19s",
                  &att.employeeId,
                  att.date,
                  att.status) == 3)
    {
        if (strcmp(att.status, "Pending") == 0)
        {
            found = 1;

            printf("\nEmployee ID: %d\n", att.employeeId);
            printf("Leave Date: %s\n", att.date);

            printf("1. Approve\n");
            printf("2. Reject\n");
            printf("3. Keep Pending\n");
            printf("Enter choice: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                strcpy(att.status, "Leave");
                printf("Leave approved!\n");
            }
            else if (choice == 2)
            {
                strcpy(att.status, "Rejected");
                printf("Leave rejected!\n");
            }
            else
            {
                printf("Request kept pending.\n");
            }
        }

        fprintf(temp, "%d %s %s\n",
                att.employeeId,
                att.date,
                att.status);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove(ATTENDANCE_FILE);
        rename("attendance_temp.txt", ATTENDANCE_FILE);
    }
    else
    {
        remove("attendance_temp.txt");
        printf("No pending leave requests!\n");
    }
}

/* Employee views their own attendance */
void viewMyAttendance(int employeeId)
{
    FILE *fp;
    Attendance att;
    int count = 0;

    fp = fopen(ATTENDANCE_FILE, "r");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    printf("\n===== MY ATTENDANCE =====\n");
    printf("%-15s %-15s\n", "DATE", "STATUS");

    printf("------------------------------\n");

    while (fscanf(fp, "%d %10s %19s",
                  &att.employeeId,
                  att.date,
                  att.status) == 3)
    {
        if (att.employeeId == employeeId)
        {
            printf("%-15s %-15s\n",
                   att.date,
                   att.status);

            count++;
        }
    }

    if (count == 0)
        printf("No attendance records found!\n");

    fclose(fp);
}
