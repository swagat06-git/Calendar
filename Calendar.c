#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
int getDaysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};    
    if (month == 2 && isLeapYear(year))
        return 29;
    return days[month - 1];
}
int getStartDay(int month, int year) {
    if (month < 3) {
        month += 12;
        year--;
    }    
    int q = 1; // day of month (1st)
    int m = month;
    int k = year % 100; // year of century
    int j = year / 100; // zero-based century   
    int h = (q + (13 * (m + 1)) / 5 + k + k / 4 + j / 4 - 2 * j) % 7;
    int day = ((h + 6) % 7);    
    return day;
}
const char* getMonthName(int month) {
    const char* months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    return months[month - 1];
}
void printMonth(int month, int year) {
    int daysInMonth = getDaysInMonth(month, year);
    int startDay = getStartDay(month, year);    
    printf("\n  %s %d\n", getMonthName(month), year);
    printf(" Sun Mon Tue Wed Thu Fri Sat\n");
    printf("-----------------------------\n");
    for (int i = 0; i < startDay; i++)
        printf("    ");
    for (int day = 1; day <= daysInMonth; day++) {
        printf("%4d", day);        
        if ((day + startDay) % 7 == 0)
            printf("\n");
    }
    printf("\n");
}
void printYear(int year) {
    printf("\n");
    printf("=====================================\n");
    printf("         Calendar for %d\n", year);
    printf("=====================================\n");
    
    for (int month = 1; month <= 12; month++) {
        printMonth(month, year);
    }
}
void printYearCompact(int year) {
    printf("\n");
    printf("===============================================================\n");
    printf("                     Calendar for %d\n", year);
    printf("===============================================================\n\n");    
    for (int row = 0; row < 4; row++) { 
        for (int col = 0; col < 3; col++) {
            int month = row * 3 + col + 1;
            printf("    %-20s", getMonthName(month));
            if (col < 2) printf("   ");
        }
        printf("\n");
        for (int col = 0; col < 3; col++) {
            printf(" Su Mo Tu We Th Fr Sa   ");
        }
        printf("\n");
        int days[3][42] = {0}; 
        int daysInMonth[3], startDay[3];        
        for (int col = 0; col < 3; col++) {
            int month = row * 3 + col + 1;
            daysInMonth[col] = getDaysInMonth(month, year);
            startDay[col] = getStartDay(month, year);         
            int pos = startDay[col];
            for (int day = 1; day <= daysInMonth[col]; day++) {
                days[col][pos++] = day;
            }
        }
        for (int week = 0; week < 6; week++) {
            for (int col = 0; col < 3; col++) {
                for (int d = 0; d < 7; d++) {
                    int idx = week * 7 + d;
                    if (days[col][idx] > 0)
                        printf("%3d", days[col][idx]);
                    else
                        printf("   ");
                }
                printf("   ");
            }
            printf("\n");
        }
        printf("\n");
    }
}
void displayMenu() {
    printf("\n===== Calendar Program =====\n\n");
    printf("1. Display calendar for a specific month\n");
    printf("2. Display calendar for entire year (detailed)\n");
    printf("3. Display calendar for entire year (compact)\n");
    printf("4. Check if a year is leap year\n");
    printf("5. Exit\n");
    printf("\nEnter your choice: ");
}
int main() {
    int choice, month, year;    
    while (1) {
        displayMenu();
        scanf("%d", &choice);        
        switch(choice) {
            case 1:
                printf("\nEnter month (1-12): ");
                scanf("%d", &month);
                printf("Enter year: ");
                scanf("%d", &year);               
                if (month < 1 || month > 12) {
                    printf("Invalid month! Please enter a value between 1 and 12.\n");
                } else if (year < 1) {
                    printf("Invalid year! Please enter a positive year.\n");
                } else {
                    printMonth(month, year);
                }
                break;                
            case 2:
                printf("\nEnter year: ");
                scanf("%d", &year);                
                if (year < 1) {
                    printf("Invalid year! Please enter a positive year.\n");
                } else {
                    printYear(year);
                }
                break;                
            case 3:
                printf("\nEnter year: ");
                scanf("%d", &year);
                if (year < 1) {
                    printf("Invalid year! Please enter a positive year.\n");
                } else {
                    printYearCompact(year);
                }
                break;                
            case 4:
                printf("\nEnter year: ");
                scanf("%d", &year);                
                if (year < 1) {
                    printf("Invalid year! Please enter a positive year.\n");
                } else {
                    if (isLeapYear(year))
                        printf("%d is a leap year!\n", year);
                    else
                        printf("%d is not a leap year.\n", year);
                }
                break;                
            case 5:
                printf("\nThank you for using the Calendar Program!\n");
                exit(0);       
            default:
                printf("\nInvalid choice! Please enter a number between 1 and 5.\n");
        }        
        printf("\nPress Enter to continue...");
        getchar();
        getchar();       
    }    
    return 0;
}
