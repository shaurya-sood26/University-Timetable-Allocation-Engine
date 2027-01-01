#include <stdio.h>
#include "scheduler.h"

#define MAX_TASKS MAX_SCHEDULE

static int taskCourse[MAX_TASKS];
static int taskCount = 0;

/* Recursive Backtracking Function */

static int solveBacktracking(int taskIndex)
{
    /* All sessions have been scheduled */

    if (taskIndex == taskCount)
        return 1;

    int courseIndex = taskCourse[taskIndex];

    /* Try every available time slot */

    for (int t = 0; t < timeSlotCount; t++)
    {
        /* Try every available classroom */

        for (int r = 0; r < classroomCount; r++)
        {
            if (scheduleCount >= MAX_SCHEDULE)
                return 0;

            if (isPlacementValid(courseIndex, r, t))
            {
                /* Make a decision */

                appendScheduleEntry(courseIndex, r, t);

                printf("Trying: %s | Room: %s | Slot: %d\n",
                       courseList[courseIndex].course_name,
                       classroomList[r].room_name,
                       timeSlotList[t].id);

                /* Explore the next session */

                if (solveBacktracking(taskIndex + 1))
                    return 1;

                /* Undo the decision */

                scheduleCount--;

                printf("Backtracking: Trying another option.\n");
            }
        }
    }

    return 0;
}

/* Main Backtracking Algorithm */

void generateBacktrackingTimetable(void)
{
    printf("\n========== BACKTRACKING TIMETABLE ==========\n");

    if (courseCount == 0 ||
        classroomCount == 0 ||
        timeSlotCount == 0)
    {
        printf("Please add courses, classrooms and time slots first.\n");
        return;
    }

    if (scheduleCount > 0)
    {
        printf("Please clear the existing timetable first.\n");
        return;
    }

    taskCount = 0;

    /* Create a task for every required session */

    for (int i = 0; i < courseCount; i++)
    {
        for (int j = 0; j < courseList[i].sessions_per_week; j++)
        {
            if (taskCount >= MAX_TASKS)
            {
                printf("Too many required sessions.\n");
                return;
            }

            taskCourse[taskCount++] = i;
        }
    }

    printf("Total sessions required: %d\n", taskCount);

    /* Run recursive backtracking */

    if (solveBacktracking(0))
    {
        printf("\nComplete timetable generated successfully!\n");
        printf("Scheduled Sessions: %d\n", scheduleCount);
    }
    else
    {
        scheduleCount = 0;

        printf("\nNo complete timetable could be generated.\n");
        printf("All attempted assignments were undone.\n");
    }
}