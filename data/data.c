#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "data.h"

/* Global Data Arrays */

Faculty facultyList[MAX_FACULTY];
Course courseList[MAX_COURSES];
Classroom classroomList[MAX_CLASSROOMS];
TimeSlot timeSlotList[MAX_TIMESLOTS];
ScheduleEntry scheduleList[MAX_SCHEDULE];

/* Record Counts */

int facultyCount = 0;
int courseCount = 0;
int classroomCount = 0;
int timeSlotCount = 0;
int scheduleCount = 0;

/* Input Helper Functions */

static int readInteger(const char *message)
{
    int value;

    printf("%s", message);

    while (scanf("%d", &value) != 1) {
        printf("Invalid input. Enter a number: ");

        while (getchar() != '\n');
    }

    while (getchar() != '\n');

    return value;
}

static void readString(const char *message, char *buffer, int size)
{
    printf("%s", message);

    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

static int facultyExists(int id)
{
    for (int i = 0; i < facultyCount; i++) {
        if (facultyList[i].id == id)
            return 1;
    }

    return 0;
}

static int courseExists(int id)
{
    for (int i = 0; i < courseCount; i++) {
        if (courseList[i].id == id)
            return 1;
    }

    return 0;
}

static int classroomExists(int id)
{
    for (int i = 0; i < classroomCount; i++) {
        if (classroomList[i].id == id)
            return 1;
    }

    return 0;
}

static int timeSlotExists(int id)
{
    for (int i = 0; i < timeSlotCount; i++) {
        if (timeSlotList[i].id == id)
            return 1;
    }

    return 0;
}

/* Faculty Management */

void addFaculty(void)
{
    if (facultyCount >= MAX_FACULTY) {
        printf("Faculty limit reached.\n");
        return;
    }

    Faculty f;

    f.id = readInteger("Enter Faculty ID: ");

    if (facultyExists(f.id)) {
        printf("Faculty ID already exists.\n");
        return;
    }

    readString("Enter Faculty Name: ", f.name, MAX_NAME);
    readString("Enter Department: ", f.department, MAX_NAME);

    if (strlen(f.name) == 0 || strlen(f.department) == 0) {
        printf("Fields cannot be empty.\n");
        return;
    }

    facultyList[facultyCount++] = f;

    printf("Faculty added successfully.\n");
}

void displayFaculty(void)
{
    printf("\n========== FACULTY LIST ==========\n");

    if (facultyCount == 0) {
        printf("No faculty records found.\n");
        return;
    }

    for (int i = 0; i < facultyCount; i++) {
        printf("\nID: %d\n", facultyList[i].id);
        printf("Name: %s\n", facultyList[i].name);
        printf("Department: %s\n", facultyList[i].department);
    }
}

/* Course Management */

void addCourse(void)
{
    if (courseCount >= MAX_COURSES) {
        printf("Course limit reached.\n");
        return;
    }

    Course c;

    c.id = readInteger("Enter Course ID: ");

    if (courseExists(c.id)) {
        printf("Course ID already exists.\n");
        return;
    }

    readString("Enter Course Code: ", c.course_code, MAX_CODE);
    readString("Enter Course Name: ", c.course_name, MAX_NAME);

    c.faculty_id = readInteger("Enter Faculty ID: ");

    if (!facultyExists(c.faculty_id)) {
        printf("Faculty not found. Add faculty first.\n");
        return;
    }

    c.student_count = readInteger("Enter Student Count: ");
    c.sessions_per_week = readInteger("Enter Sessions Per Week: ");

    if (c.student_count <= 0 || c.sessions_per_week <= 0) {
        printf("Invalid student count or session count.\n");
        return;
    }

    printf("\nRequired Room Type:\n");
    printf("1. Lecture Room\n");
    printf("2. Computer Lab\n");
    printf("3. Seminar Room\n");

    int type = readInteger("Choose Room Type: ");

    if (type < 1 || type > 3) {
        printf("Invalid room type.\n");
        return;
    }

    c.required_room = (RoomType)(type - 1);

    courseList[courseCount++] = c;

    printf("Course added successfully.\n");
}

void displayCourses(void)
{
    printf("\n========== COURSE LIST ==========\n");

    if (courseCount == 0) {
        printf("No course records found.\n");
        return;
    }

    for (int i = 0; i < courseCount; i++) {
        printf("\nID: %d\n", courseList[i].id);
        printf("Code: %s\n", courseList[i].course_code);
        printf("Name: %s\n", courseList[i].course_name);
        printf("Faculty ID: %d\n", courseList[i].faculty_id);
        printf("Students: %d\n", courseList[i].student_count);
        printf("Sessions Per Week: %d\n",
               courseList[i].sessions_per_week);
        printf("Required Room Type: %d\n",
               courseList[i].required_room + 1);
    }
}

/* Classroom Management */

void addClassroom(void)
{
    if (classroomCount >= MAX_CLASSROOMS) {
        printf("Classroom limit reached.\n");
        return;
    }

    Classroom r;

    r.id = readInteger("Enter Classroom ID: ");

    if (classroomExists(r.id)) {
        printf("Classroom ID already exists.\n");
        return;
    }

    readString("Enter Classroom Name: ", r.room_name, MAX_NAME);

    r.capacity = readInteger("Enter Classroom Capacity: ");

    if (r.capacity <= 0 || strlen(r.room_name) == 0) {
        printf("Invalid classroom details.\n");
        return;
    }

    printf("\nClassroom Type:\n");
    printf("1. Lecture Room\n");
    printf("2. Computer Lab\n");
    printf("3. Seminar Room\n");

    int type = readInteger("Choose Classroom Type: ");

    if (type < 1 || type > 3) {
        printf("Invalid classroom type.\n");
        return;
    }

    r.type = (RoomType)(type - 1);

    classroomList[classroomCount++] = r;

    printf("Classroom added successfully.\n");
}

void displayClassrooms(void)
{
    printf("\n========== CLASSROOM LIST ==========\n");

    if (classroomCount == 0) {
        printf("No classroom records found.\n");
        return;
    }

    for (int i = 0; i < classroomCount; i++) {
        printf("\nID: %d\n", classroomList[i].id);
        printf("Name: %s\n", classroomList[i].room_name);
        printf("Capacity: %d\n", classroomList[i].capacity);
        printf("Type: %d\n", classroomList[i].type + 1);
    }
}

/* Time Slot Management */

void addTimeSlot(void)
{
    if (timeSlotCount >= MAX_TIMESLOTS) {
        printf("Time slot limit reached.\n");
        return;
    }

    TimeSlot t;

    t.id = readInteger("Enter Time Slot ID: ");

    if (timeSlotExists(t.id)) {
        printf("Time Slot ID already exists.\n");
        return;
    }

    printf("\nDays:\n");
    printf("1. Monday\n");
    printf("2. Tuesday\n");
    printf("3. Wednesday\n");
    printf("4. Thursday\n");
    printf("5. Friday\n");

    t.day = readInteger("Choose Day: ");

    if (t.day < 1 || t.day > 5) {
        printf("Invalid day.\n");
        return;
    }

    printf("Enter Start Hour (0-23): ");
    t.start_hour = readInteger("");

    printf("Enter Start Minute (0-59): ");
    t.start_minute = readInteger("");

    printf("Enter End Hour (0-23): ");
    t.end_hour = readInteger("");

    printf("Enter End Minute (0-59): ");
    t.end_minute = readInteger("");

    int start = t.start_hour * 60 + t.start_minute;
    int end = t.end_hour * 60 + t.end_minute;

    if (t.start_hour < 0 || t.start_hour > 23 ||
        t.end_hour < 0 || t.end_hour > 23 ||
        t.start_minute < 0 || t.start_minute > 59 ||
        t.end_minute < 0 || t.end_minute > 59 ||
        start >= end) {

        printf("Invalid time range.\n");
        return;
    }

    timeSlotList[timeSlotCount++] = t;

    printf("Time slot added successfully.\n");
}

void displayTimeSlots(void)
{
    printf("\n========== TIME SLOT LIST ==========\n");

    if (timeSlotCount == 0) {
        printf("No time slots found.\n");
        return;
    }

    for (int i = 0; i < timeSlotCount; i++) {
        TimeSlot t = timeSlotList[i];

        printf("\nID: %d\n", t.id);
        printf("Day: %d\n", t.day);

        printf("Time: %02d:%02d - %02d:%02d\n",
               t.start_hour, t.start_minute,
               t.end_hour, t.end_minute);
    }
}

/* Data Persistence */

#define DATA_FILE "data.bin"

static const char FILE_MAGIC[8] = {
    'U', 'T', 'A', 'E', 'V', '2', '0', '1'
};

void saveData(void)
{
    FILE *file = fopen(DATA_FILE, "wb");

    if (file == NULL) {
        printf("Error saving data.\n");
        return;
    }

    int success = 1;

    if (fwrite(FILE_MAGIC, sizeof(FILE_MAGIC), 1, file) != 1)
        success = 0;

    if (success &&
        fwrite(&facultyCount, sizeof(int), 1, file) != 1)
        success = 0;

    if (success &&
        fwrite(&courseCount, sizeof(int), 1, file) != 1)
        success = 0;

    if (success &&
        fwrite(&classroomCount, sizeof(int), 1, file) != 1)
        success = 0;

    if (success &&
        fwrite(&timeSlotCount, sizeof(int), 1, file) != 1)
        success = 0;

    if (success &&
        fwrite(&scheduleCount, sizeof(int), 1, file) != 1)
        success = 0;

    if (success &&
        fwrite(facultyList, sizeof(Faculty), facultyCount, file)
        != (size_t)facultyCount)
        success = 0;

    if (success &&
        fwrite(courseList, sizeof(Course), courseCount, file)
        != (size_t)courseCount)
        success = 0;

    if (success &&
        fwrite(classroomList, sizeof(Classroom), classroomCount, file)
        != (size_t)classroomCount)
        success = 0;

    if (success &&
        fwrite(timeSlotList, sizeof(TimeSlot), timeSlotCount, file)
        != (size_t)timeSlotCount)
        success = 0;

    if (success &&
        fwrite(scheduleList, sizeof(ScheduleEntry), scheduleCount, file)
        != (size_t)scheduleCount)
        success = 0;

    if (fclose(file) != 0)
        success = 0;

    if (success)
        printf("Data saved successfully.\n");
    else
        printf("Error while writing data.\n");
}

void loadData(void)
{
    FILE *file = fopen(DATA_FILE, "rb");

    if (file == NULL) {
        printf("No previous data found. Starting fresh.\n");
        return;
    }

    char magic[8];

    int fc, cc, rc, tc, sc;

    int valid =
        fread(magic, sizeof(magic), 1, file) == 1 &&
        memcmp(magic, FILE_MAGIC, sizeof(magic)) == 0 &&
        fread(&fc, sizeof(int), 1, file) == 1 &&
        fread(&cc, sizeof(int), 1, file) == 1 &&
        fread(&rc, sizeof(int), 1, file) == 1 &&
        fread(&tc, sizeof(int), 1, file) == 1 &&
        fread(&sc, sizeof(int), 1, file) == 1;

    if (!valid ||
        fc < 0 || fc > MAX_FACULTY ||
        cc < 0 || cc > MAX_COURSES ||
        rc < 0 || rc > MAX_CLASSROOMS ||
        tc < 0 || tc > MAX_TIMESLOTS ||
        sc < 0 || sc > MAX_SCHEDULE) {

        printf("Invalid data file. Starting fresh.\n");
        fclose(file);
        return;
    }

    valid =
        fread(facultyList, sizeof(Faculty), fc, file) == (size_t)fc &&
        fread(courseList, sizeof(Course), cc, file) == (size_t)cc &&
        fread(classroomList, sizeof(Classroom), rc, file) == (size_t)rc &&
        fread(timeSlotList, sizeof(TimeSlot), tc, file) == (size_t)tc &&
        fread(scheduleList, sizeof(ScheduleEntry), sc, file) == (size_t)sc;

    fclose(file);

    if (!valid) {
        printf("Could not load complete data. Starting fresh.\n");
        return;
    }

    facultyCount = fc;
    courseCount = cc;
    classroomCount = rc;
    timeSlotCount = tc;
    scheduleCount = sc;

    printf("Previous data loaded successfully.\n");
}
void resetAllData(void)
{
    facultyCount = 0;
    courseCount = 0;
    classroomCount = 0;
    timeSlotCount = 0;
    scheduleCount = 0;

    memset(facultyList, 0, sizeof(facultyList));
    memset(courseList, 0, sizeof(courseList));
    memset(classroomList, 0, sizeof(classroomList));
    memset(timeSlotList, 0, sizeof(timeSlotList));
    memset(scheduleList, 0, sizeof(scheduleList));

    if (remove(DATA_FILE) == 0)
    {
        printf("\nAll data has been reset successfully!\n");
    }
    else
    {
        printf("\nData cleared from memory, but saved file could not be deleted.\n");
    }
}