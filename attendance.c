
#include "common.h"

/* Read old and new attendance records */
static int readAttendanceRecord(FILE *fp, Attendance *att)
{
    char line[256];
    int result;

    if (fgets(line, sizeof(line), fp) == NULL)
        return 0;

    att->reason[0] = '\0';

    result = sscanf(line, "%d %10s %19s %99[^\n]",
                    &att->employeeId,
                    att->date,
                    att->status,
                    att->reason);

    return (result >= 3);
}

/* Safely get leave reason with spaces */
static void getLeaveReason(char reason[], int size)
{
    int ch;
    int i;
    int start;
    int end;
    int valid;

    while (1)
    {
        printf("Enter Leave Reason: ");

        if (fgets(reason, size, stdin) == NULL)
        {
            printf("\nNo input received. Program is closing.\n");
            exit(EXIT_SUCCESS);
        }

        if (strchr(reason, '\n') == NULL && !feof(stdin))
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear extra input */
            }

            printf("Reason is too long! Maximum %d characters allowed.\n",
                   size - 1);
            continue;
        }

        reason[strcspn(reason, "\n")] = '\0';

        start = 0;
        end = (int)strlen(reason) - 1;

        while (reason[start] != '\0' &&
               isspace((unsigned char)reason[start]))
        {
            start++;
        }

        while (end >= start &&
               isspace((unsigned char)reason[end]))
        {
            end--;
        }

        valid = (end >= start);

        if (!valid)
        {
            printf("Reason cannot be empty!\n");
            continue;
        }

        for (i = start; i <= end; i++)
        {
            if (!isprint((unsigned char)reason[i]))
            {
                valid = 0;
                break;
            }
        }

        if (!valid)
        {
            printf("Invalid reason! Please enter readable text.\n");
            continue;
        }

        memmove(reason, reason + start, end - start + 1);
        reason[end - start + 1] = '\0';

        return;
    }
}

/* Check whether an employee already has a record for a date */
int attendanceRecordExists(int employeeId, const char date[])
{
    FILE *fp;
    Attendance att;

    fp = fopen(ATTENDANCE_FILE, "r");

    if (fp == NULL)
        return 0;

    while (readAttendanceRecord(fp, &att))
    {
        if (att.employeeId == employeeId &&
            strcmp(att.date, date) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* Mark employee attendance */
void markAttendance(void)
{
    FILE *fp;
    Attendance att;
    int choice;

    printf("\n===== MARK ATTENDANCE =====\n");

    att.employeeId = getValidatedInt(
        "Enter Employee ID: ", 1, 2147483647
    );

    if (!employeeIdExists(att.employeeId))
    {
        printf("Employee not found! Please enter an existing Employee ID.\n");
        return;
    }

    while (1)
    {
        getValidatedDate("Enter Date (DD-MM-YYYY): ", att.date);

        if (!attendanceRecordExists(att.employeeId, att.date))
            break;

        printf("Attendance record already exists for this employee on this date!\n");
        printf("Please enter another date.\n");
    }

    printf("\n1. Present\n");
    printf("2. Absent\n");
    printf("3. Leave\n");

    choice = getValidatedInt("Enter choice: ", 1, 3);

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
    }

    strcpy(att.reason, "-");

    fp = fopen(ATTENDANCE_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    fprintf(fp, "%d %s %s %s\n",
            att.employeeId,
            att.date,
            att.status,
            att.reason);

    fclose(fp);

    printf("\nAttendance marked successfully!\n");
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
    printf("%-12s %-15s %-15s %-30s\n",
           "EMPLOYEE ID", "DATE", "STATUS", "REASON");

    printf("--------------------------------------------------------------------------\n");

    while (readAttendanceRecord(fp, &att))
    {
        printf("%-12d %-15s %-15s %-30s\n",
               att.employeeId,
               att.date,
               att.status,
               att.reason[0] == '\0' ? "-" : att.reason);

        count++;
    }

    if (count == 0)
        printf("No attendance records found!\n");

    fclose(fp);

    printf("--------------------------------------------------------------------------\n");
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

    while (1)
    {
        getValidatedDate("Enter Leave Date (DD-MM-YYYY): ", att.date);

        if (!attendanceRecordExists(employeeId, att.date))
            break;

        printf("An attendance or leave record already exists for this date!\n");
        printf("Please choose another date.\n");
    }

    getLeaveReason(att.reason, sizeof(att.reason));

    strcpy(att.status, "Pending");

    fp = fopen(ATTENDANCE_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open attendance file!\n");
        return;
    }

    fprintf(fp, "%d %s %s %s\n",
            att.employeeId,
            att.date,
            att.status,
            att.reason);

    fclose(fp);

    printf("\n====================================\n");
    printf("Leave request submitted successfully!\n");
    printf("Leave Date: %s\n", att.date);
    printf("Reason: %s\n", att.reason);
    printf("Status: Pending\n");
    printf("====================================\n");
}

/* Admin reviews pending leave requests */
void reviewLeaveRequests(void)
{
    FILE *fp;
    FILE *temp;
    Attendance att;

    int found = 0;
    int choice;
    int updated = 0;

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

    while (readAttendanceRecord(fp, &att))
    {
        if (strcmp(att.status, "Pending") == 0)
        {
            found = 1;

            printf("\n------------------------------------\n");
            printf("Employee ID : %d\n", att.employeeId);
            printf("Leave Date  : %s\n", att.date);
            printf("Reason      : %s\n",
                   att.reason[0] == '\0' ? "Not provided (old record)" : att.reason);
            printf("Status      : %s\n", att.status);
            printf("------------------------------------\n");

            printf("\n1. Approve\n");
            printf("2. Reject\n");
            printf("3. Keep Pending\n");

            choice = getValidatedInt("Enter choice: ", 1, 3);

            if (choice == 1)
            {
                strcpy(att.status, "Leave");
                printf("Leave approved!\n");
                updated = 1;
            }
            else if (choice == 2)
            {
                strcpy(att.status, "Rejected");
                printf("Leave rejected!\n");
                updated = 1;
            }
            else
            {
                printf("Request kept pending.\n");
            }
        }

        fprintf(temp, "%d %s %s %s\n",
                att.employeeId,
                att.date,
                att.status,
                att.reason[0] == '\0' ? "-" : att.reason);
    }

    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove("attendance_temp.txt");
        printf("No pending leave requests!\n");
        return;
    }

    if (remove(ATTENDANCE_FILE) != 0)
    {
        printf("Unable to replace attendance file!\n");
        remove("attendance_temp.txt");
        return;
    }

    if (rename("attendance_temp.txt", ATTENDANCE_FILE) != 0)
    {
        printf("Error saving attendance updates!\n");
        return;
    }

    if (updated)
        printf("\nLeave request records updated successfully!\n");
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
    printf("%-15s %-15s %-30s\n",
           "DATE", "STATUS", "REASON");

    printf("------------------------------------------------------------\n");

    while (readAttendanceRecord(fp, &att))
    {
        if (att.employeeId == employeeId)
        {
            printf("%-15s %-15s %-30s\n",
                   att.date,
                   att.status,
                   att.reason[0] == '\0' ? "-" : att.reason);

            count++;
        }
    }

    if (count == 0)
        printf("No attendance records found!\n");

    fclose(fp);
    printf("------------------------------------------------------------\n");
}
