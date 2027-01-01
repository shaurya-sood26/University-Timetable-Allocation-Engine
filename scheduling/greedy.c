#include <stdio.h>
#include "scheduler.h"

void generateGreedyTimetable(void)
{
    printf("\n========== GREEDY TIMETABLE GENERATION ==========\n");

    if (courseCount == 0 || classroomCount == 0 || timeSlotCount == 0)
    {
        printf("Please add courses, classrooms and time slots first.\n");
        return;
    }

    if (scheduleCount > 0)
    {
        printf("Please clear the existing timetable first.\n");
        return;
    }

    int totalSessions = 0;
    int scheduledSessions = 0;

    for (int i = 0; i < courseCount; i++)
    {
        totalSessions += courseList[i].sessions_per_week;
    }

    printf("\nTotal sessions required: %d\n", totalSessions);

    for (int i = 0; i < courseCount; i++)
    {
        Course course = courseList[i];

        printf("\nScheduling Course: %s\n", course.course_name);

        for (int session = 0;
             session < course.sessions_per_week;
             session++)
        {
            int assigned = 0;

            for (int t = 0; t < timeSlotCount && !assigned; t++)
            {
                for (int r = 0; r < classroomCount; r++)
                {
                    if (isPlacementValid(i, r, t))
                    {
                        appendScheduleEntry(i, r, t);

                        printf("Session %d assigned successfully.\n",
                               session + 1);

                        printf("Classroom: %s\n",
                               classroomList[r].room_name);

                        printf("Time Slot ID: %d\n",
                               timeSlotList[t].id);

                        scheduledSessions++;
                        assigned = 1;
                        break;
                    }
                }
            }

            if (!assigned)
            {
                printf("Could not schedule Session %d for %s.\n",
                       session + 1, course.course_name);

                break;
            }
        }
    }

    printf("\n========== GREEDY RESULT ==========\n");

    printf("Required Sessions: %d\n", totalSessions);
    printf("Scheduled Sessions: %d\n", scheduledSessions);
    printf("Unscheduled Sessions: %d\n",
           totalSessions - scheduledSessions);

    if (scheduledSessions == totalSessions)
        printf("Complete timetable generated successfully!\n");
    else
        printf("Partial timetable generated.\n");
}