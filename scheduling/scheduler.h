#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "../data/data.h"

/* Manual Scheduling */

void addScheduleEntry(void);

/* Timetable Operations */

void displaySchedule(void);
void clearSchedule(void);

/* Common Scheduling Validation */

int isPlacementValid(int courseIndex,
                     int classroomIndex,
                     int timeSlotIndex);

void appendScheduleEntry(int courseIndex,
                         int classroomIndex,
                         int timeSlotIndex);

/* Scheduling Algorithms */

void generateGreedyTimetable(void);
void generateBacktrackingTimetable(void);
void generateBranchBoundTimetable(void);
void allocateRoomsIntervalPartitioning(void);

/* Sorting and Searching Algorithm */

void sortCoursesByID(void);
void searchCourseByID(void);

/* Algorithm Comparison */

void compareSchedulingAlgorithms(void);

#endif