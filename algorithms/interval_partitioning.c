#include <stdio.h>
#include "scheduler.h"

void allocateRoomsIntervalPartitioning(void)
{
    printf("\n========== INTERVAL PARTITIONING ==========\n");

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

    int assigned[MAX_COURSES] = {0};
    int slotOrder[MAX_TIMESLOTS];

    int scheduled = 0;
    int totalRequired = 0;

    /* Count all required sessions */

    for (int i = 0; i < courseCount; i++)
    {
        totalRequired += courseList[i].sessions_per_week;
    }

    /* Store time slot indices */

    for (int i = 0; i < timeSlotCount; i++)
    {
        slotOrder[i] = i;
    }

    /* Sort slots by day and starting time */

    for (int i = 0; i < timeSlotCount - 1; i++)
    {
        for (int j = 0; j < timeSlotCount - i - 1; j++)
        {
            TimeSlot a = timeSlotList[slotOrder[j]];
            TimeSlot b = timeSlotList[slotOrder[j + 1]];

            int swap = 0;

            if (a.day > b.day ||
                (a.day == b.day &&
                 a.start_hour * 60 + a.start_minute >
                 b.start_hour * 60 + b.start_minute))
            {
                swap = 1;
            }

            if (swap)
            {
                int temp = slotOrder[j];
                slotOrder[j] = slotOrder[j + 1];
                slotOrder[j + 1] = temp;
            }
        }
    }

    /* Allocate sessions to classrooms */

    for (int i = 0; i < timeSlotCount; i++)
    {
        int t = slotOrder[i];

        for (int j = 0; j < courseCount; j++)
        {
            if (assigned[j] >= courseList[j].sessions_per_week)
                continue;

            for (int r = 0; r < classroomCount; r++)
            {
                if (scheduleCount >= MAX_SCHEDULE)
                    break;

                if (isPlacementValid(j, r, t))
                {
                    appendScheduleEntry(j, r, t);

                    assigned[j]++;
                    scheduled++;

                    printf("Course: %s | Room: %s | Slot ID: %d\n",
                           courseList[j].course_name,
                           classroomList[r].room_name,
                           timeSlotList[t].id);

                    break;
                }
            }
        }
    }

    printf("\n========== ALLOCATION RESULT ==========\n");
    printf("Required Sessions: %d\n", totalRequired);
    printf("Allocated Sessions: %d\n", scheduled);
    printf("Unallocated Sessions: %d\n",
           totalRequired - scheduled);
}