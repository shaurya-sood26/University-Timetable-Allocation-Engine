#include <stdio.h>
#include <stdlib.h>

#include "data/data.h"
#include "scheduling/scheduler.h"

/* Display Main Menu */

void displayMenu(void)
{
    printf("\n");
    printf("===============================================\n");
    printf(" UNIVERSITY TIMETABLE AND CLASSROOM ALLOCATION\n");
    printf("===============================================\n");

    printf("1.  Add Faculty\n");
    printf("2.  Display Faculty\n");
    printf("3.  Add Course\n");
    printf("4.  Display Courses\n");
    printf("5.  Add Classroom\n");
    printf("6.  Display Classrooms\n");
    printf("7.  Add Time Slot\n");
    printf("8.  Display Time Slots\n");
    printf("9.  Manual Timetable Allocation\n");
    printf("10. Generate Timetable using Greedy\n");
    printf("11. Generate Timetable using Backtracking\n");
    printf("12. Generate Timetable using Branch and Bound\n");
    printf("13. Allocate Rooms using Interval Partitioning\n");
    printf("14. Sort Courses using Merge Sort\n");
    printf("15. Search Courses using Binary Search\n");
    printf("16. Display Timetable\n");
    printf("17. Compare Scheduling Algorithms\n");
    printf("18. Clear Timetable\n");
    printf("19. Reset All Data\n");
    printf("0.  Exit\n");

    printf("===============================================\n");
    printf("Enter your choice: ");
}

/* Read menu choice */

int readMenuChoice(void)
{
    char input[50];
    char *end;
    long choice;

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    choice = strtol(input, &end, 10);

    if (end == input)
        return -1;

    while (*end == ' ' || *end == '\t')
        end++;

    if (*end != '\n' && *end != '\0')
        return -1;

    return (int)choice;
}

/* Main Function */

int main(void)
{
    int choice;

    /* Load previously saved data */

    loadData();

    do
    {
        displayMenu();

        choice = readMenuChoice();

        switch (choice)
        {
            case 1:
                addFaculty();
                break;

            case 2:
                displayFaculty();
                break;

            case 3:
                addCourse();
                break;

            case 4:
                displayCourses();
                break;

            case 5:
                addClassroom();
                break;

            case 6:
                displayClassrooms();
                break;

            case 7:
                addTimeSlot();
                break;

            case 8:
                displayTimeSlots();
                break;

            case 9:
                addScheduleEntry();
                break;

            case 10:
                generateGreedyTimetable();
                break;

            case 11:
                generateBacktrackingTimetable();
                break;

            case 12:
                generateBranchBoundTimetable();
                break;

            case 13:
                allocateRoomsIntervalPartitioning();
                break;

            case 14:
                sortCoursesByID();
                break;

            case 15:
                searchCourseByID();
                break;

            case 16:
                displaySchedule();
                break;

            case 17:
                compareSchedulingAlgorithms();
                break;

            case 18:
                clearSchedule();
                break;
                case 19:
                resetAllData();
                break;

            case 0:
                printf("\nSaving project data...\n");
                saveData();
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

        

        if (choice != 0)
            saveData();

    } while (choice != 0);

    return 0;
}