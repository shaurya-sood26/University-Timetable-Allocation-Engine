#ifndef DATA_H
#define DATA_H

#include "../models.h"

/* Global Data Arrays */

extern Faculty facultyList[MAX_FACULTY];
extern Course courseList[MAX_COURSES];
extern Classroom classroomList[MAX_CLASSROOMS];
extern TimeSlot timeSlotList[MAX_TIMESLOTS];
extern ScheduleEntry scheduleList[MAX_SCHEDULE];

/* Record Counts */

extern int facultyCount;
extern int courseCount;
extern int classroomCount;
extern int timeSlotCount;
extern int scheduleCount;

/* Faculty Management */

void addFaculty(void);
void displayFaculty(void);

/* Course Management */

void addCourse(void);
void displayCourses(void);

/* Classroom Management */

void addClassroom(void);
void displayClassrooms(void);

/* Time Slot Management */

void addTimeSlot(void);
void displayTimeSlots(void);

/* Data Persistence */

void saveData(void);
void loadData(void);
void resetAllData(void);

#endif