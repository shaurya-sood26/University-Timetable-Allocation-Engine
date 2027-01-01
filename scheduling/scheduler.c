#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "scheduler.h"

/* Find Course Index */

static int findCourseIndex(int id)
{
    for (int i = 0; i < courseCount; i++)
    {
        if (courseList[i].id == id)
            return i;
    }

    return -1;
}

/* Find Classroom Index */

static int findClassroomIndex(int id)
{
    for (int i = 0; i < classroomCount; i++)
    {
        if (classroomList[i].id == id)
            return i;
    }

    return -1;
}

/* Find Time Slot Index */

static int findTimeSlotIndex(int id)
{
    for (int i = 0; i < timeSlotCount; i++)
    {
        if (timeSlotList[i].id == id)
            return i;
    }

    return -1;
}

/* Check Time Overlap */

static int hasTimeOverlap(TimeSlot a, TimeSlot b)
{
    if (a.day != b.day)
        return 0;

    int startA = a.start_hour * 60 + a.start_minute;
    int endA = a.end_hour * 60 + a.end_minute;

    int startB = b.start_hour * 60 + b.start_minute;
    int endB = b.end_hour * 60 + b.end_minute;

    return startA < endB && startB < endA;
}

/* Validate Classroom and Time Slot */

int isPlacementValid(int courseIndex,
                     int classroomIndex,
                     int timeSlotIndex)
{
    if (courseIndex < 0 || courseIndex >= courseCount ||
        classroomIndex < 0 || classroomIndex >= classroomCount ||
        timeSlotIndex < 0 || timeSlotIndex >= timeSlotCount)
        return 0;

    Course course = courseList[courseIndex];
    Classroom room = classroomList[classroomIndex];
    TimeSlot slot = timeSlotList[timeSlotIndex];

    /* Check Room Capacity */

    if (room.capacity < course.student_count)
        return 0;

    /* Check Room Type */

    if (room.type != course.required_room)
        return 0;

    /* Check Existing Schedule Conflicts */

    for (int i = 0; i < scheduleCount; i++)
    {
        int existingSlotIndex =
            findTimeSlotIndex(scheduleList[i].timeslot_id);

        if (existingSlotIndex == -1)
            continue;

        TimeSlot existingSlot = timeSlotList[existingSlotIndex];

        if (hasTimeOverlap(slot, existingSlot))
        {
            /* Faculty Conflict */

            if (scheduleList[i].faculty_id == course.faculty_id)
                return 0;

            /* Classroom Conflict */

            if (scheduleList[i].classroom_id == room.id)
                return 0;

            /* Same Course Conflict */

            if (scheduleList[i].course_id == course.id)
                return 0;
        }
    }

    return 1;
}

/* Add Schedule Entry to Array */

void appendScheduleEntry(int courseIndex,
                         int classroomIndex,
                         int timeSlotIndex)
{
    if (scheduleCount >= MAX_SCHEDULE)
        return;

    ScheduleEntry entry;

    entry.course_id = courseList[courseIndex].id;
    entry.faculty_id = courseList[courseIndex].faculty_id;
    entry.classroom_id = classroomList[classroomIndex].id;
    entry.timeslot_id = timeSlotList[timeSlotIndex].id;
    entry.session_number = 1;

    scheduleList[scheduleCount++] = entry;
}

/* Manual Timetable Allocation */

void addScheduleEntry(void)
{
    if (scheduleCount >= MAX_SCHEDULE)
    {
        printf("Schedule limit reached.\n");
        return;
    }

    int courseID, roomID, slotID;

    printf("\nEnter Course ID: ");
    if (scanf("%d", &courseID) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }

    printf("Enter Classroom ID: ");
    if (scanf("%d", &roomID) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }

    printf("Enter Time Slot ID: ");
    if (scanf("%d", &slotID) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }

    int courseIndex = findCourseIndex(courseID);
    int roomIndex = findClassroomIndex(roomID);
    int slotIndex = findTimeSlotIndex(slotID);

    if (courseIndex == -1 ||
        roomIndex == -1 ||
        slotIndex == -1)
    {
        printf("Invalid Course, Classroom or Time Slot ID.\n");
        return;
    }

    if (!isPlacementValid(courseIndex, roomIndex, slotIndex))
    {
        printf("Scheduling conflict! Entry cannot be added.\n");
        return;
    }

    appendScheduleEntry(courseIndex, roomIndex, slotIndex);

    printf("Schedule entry added successfully.\n");
}

/* Display Timetable */

void displaySchedule(void)
{
    printf("\n========== UNIVERSITY TIMETABLE ==========\n");

    if (scheduleCount == 0)
    {
        printf("No timetable entries available.\n");
        return;
    }

    for (int i = 0; i < scheduleCount; i++)
    {
        ScheduleEntry entry = scheduleList[i];

        int slotIndex = findTimeSlotIndex(entry.timeslot_id);
        int courseIndex = findCourseIndex(entry.course_id);
        int roomIndex = findClassroomIndex(entry.classroom_id);

        if (slotIndex == -1 ||
            courseIndex == -1 ||
            roomIndex == -1)
            continue;

        TimeSlot slot = timeSlotList[slotIndex];

        printf("\nCourse: %s",
               courseList[courseIndex].course_name);

        printf("\nFaculty ID: %d", entry.faculty_id);

        printf("\nClassroom: %s",
               classroomList[roomIndex].room_name);

        printf("\nDay: %d", slot.day);

        printf("\nTime: %02d:%02d - %02d:%02d",
               slot.start_hour,
               slot.start_minute,
               slot.end_hour,
               slot.end_minute);

        printf("\n-------------------------------------------\n");
    }
}

/* Clear Timetable */

void clearSchedule(void)
{
    scheduleCount = 0;

    printf("Timetable cleared successfully.\n");
}
void compareSchedulingAlgorithms(void)
{
    printf("\n========== ALGORITHM COMPARISON ==========\n");

    if (courseCount == 0 ||
        classroomCount == 0 ||
        timeSlotCount == 0)
    {
        printf("Please add courses, classrooms and time slots first.\n");
        return;
    }

    /* Preserve the existing timetable */

    ScheduleEntry savedSchedule[MAX_SCHEDULE];
    int savedCount = scheduleCount;

    memcpy(savedSchedule, scheduleList,
           savedCount * sizeof(ScheduleEntry));

    int greedyCount;
    int backtrackingCount;
    int branchBoundCount;

    double greedyTime;
    double backtrackingTime;
    double branchBoundTime;

    clock_t start, end;

    /* Run Greedy */

    scheduleCount = 0;

    start = clock();
    generateGreedyTimetable();
    end = clock();

    greedyTime = (double)(end - start) / CLOCKS_PER_SEC;
    greedyCount = scheduleCount;

    /* Run Backtracking */

    scheduleCount = 0;

    start = clock();
    generateBacktrackingTimetable();
    end = clock();

    backtrackingTime = (double)(end - start) / CLOCKS_PER_SEC;
    backtrackingCount = scheduleCount;

    /* Run Branch and Bound */

    scheduleCount = 0;

    start = clock();
    generateBranchBoundTimetable();
    end = clock();

    branchBoundTime = (double)(end - start) / CLOCKS_PER_SEC;
    branchBoundCount = scheduleCount;

    /* Restore the original timetable */

    scheduleCount = savedCount;

    memcpy(scheduleList, savedSchedule,
           savedCount * sizeof(ScheduleEntry));

    /* Display comparison */

    printf("\n========== COMPARISON RESULTS ==========\n");

    printf("\nAlgorithm          Scheduled Sessions       Time (seconds)\n");

    printf("Greedy             %-24d %.6f\n",
           greedyCount, greedyTime);

    printf("Backtracking       %-24d %.6f\n",
           backtrackingCount, backtrackingTime);

    printf("Branch and Bound   %-24d %.6f\n",
           branchBoundCount, branchBoundTime);

    printf("\nComparison completed successfully.\n");
}