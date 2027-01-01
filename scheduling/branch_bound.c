#include <stdio.h>
#include <limits.h>
#include <string.h>
#include "scheduler.h"

#define MAX_TASKS MAX_SCHEDULE

static int taskCourse[MAX_TASKS];
static int taskCount = 0;

static int bestCost;
static ScheduleEntry bestSchedule[MAX_SCHEDULE];
static int bestScheduleCount;

static long long exploredNodes;
static long long prunedNodes;

/* Recursive Least-Cost Branch and Bound */

static void solveBranchBound(int taskIndex, int currentCost)
{
    exploredNodes++;

    /* Bound: this branch cannot improve the best solution */

    if (currentCost >= bestCost)
    {
        prunedNodes++;
        return;
    }

    /* A complete solution has been found */

    if (taskIndex == taskCount)
    {
        bestCost = currentCost;
        bestScheduleCount = scheduleCount;

        memcpy(bestSchedule, scheduleList,
               scheduleCount * sizeof(ScheduleEntry));

        return;
    }

    int courseIndex = taskCourse[taskIndex];

    /* Explore available time slots and classrooms */

    for (int t = 0; t < timeSlotCount; t++)
    {
        for (int r = 0; r < classroomCount; r++)
        {
            if (scheduleCount >= MAX_SCHEDULE)
                return;

            if (isPlacementValid(courseIndex, r, t))
            {
                /* Assign a session */

                appendScheduleEntry(courseIndex, r, t);

                int newCost = currentCost + t;

                solveBranchBound(taskIndex + 1, newCost);

                /* Undo assignment */

                scheduleCount--;
            }
        }
    }
}

/* Main Branch and Bound Algorithm */

void generateBranchBoundTimetable(void)
{
    printf("\n========== BRANCH AND BOUND ==========\n");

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

    /* Create one task for each required session */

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

    bestCost = INT_MAX;
    bestScheduleCount = 0;
    exploredNodes = 0;
    prunedNodes = 0;

    printf("Required Sessions: %d\n", taskCount);

    /* Search for the minimum-cost complete timetable */

    solveBranchBound(0, 0);

    /* Restore the best solution */

    scheduleCount = bestScheduleCount;

    if (bestScheduleCount > 0)
    {
        memcpy(scheduleList, bestSchedule,
               bestScheduleCount * sizeof(ScheduleEntry));

        printf("\nOptimal timetable found!\n");
        printf("Total Scheduling Cost: %d\n", bestCost);
    }
    else
    {
        printf("\nNo complete timetable could be generated.\n");
    }

    printf("Explored Nodes: %lld\n", exploredNodes);
    printf("Pruned Nodes: %lld\n", prunedNodes);
}