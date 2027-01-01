#ifndef MODELS_H
#define MODELS_H

#define MAX_NAME 50
#define MAX_CODE 20

#define MAX_FACULTY 50
#define MAX_COURSES 100
#define MAX_CLASSROOMS 50
#define MAX_TIMESLOTS 100
#define MAX_SCHEDULE 500

/* Classroom Types */
typedef enum {
    LECTURE_ROOM,
    COMPUTER_LAB,
    SEMINAR_ROOM
} RoomType;

/* Faculty Details */
typedef struct {
    int id;
    char name[MAX_NAME];
    char department[MAX_NAME];
} Faculty;

/* Course Details */
typedef struct {
    int id;
    char course_code[MAX_CODE];
    char course_name[MAX_NAME];

    int faculty_id;
    int student_count;
    int sessions_per_week;

    RoomType required_room;
} Course;

/* Classroom Details */
typedef struct {
    int id;
    char room_name[MAX_NAME];

    int capacity;
    RoomType type;
} Classroom;

/* Time Slot Details */
typedef struct {
    int id;

    int day;
    int start_hour;
    int start_minute;
    int end_hour;
    int end_minute;
} TimeSlot;

/* Timetable Entry */
typedef struct {
    int course_id;
    int faculty_id;
    int classroom_id;
    int timeslot_id;

    int session_number;
} ScheduleEntry;

#endif