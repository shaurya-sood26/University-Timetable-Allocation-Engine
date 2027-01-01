#include <stdio.h>
#include "scheduler.h"

/* Binary Search */

void searchCourseByID(void)
{
    printf("\n========== BINARY SEARCH ==========\n");

    if (courseCount == 0)
    {
        printf("No courses available to search.\n");
        return;
    }

    /* Sort courses before searching */

    sortCoursesByID();

    int target;

    printf("\nEnter Course ID to search: ");

    if (scanf("%d", &target) != 1)
    {
        printf("Invalid input.\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        return;
    }

    int left = 0;
    int right = courseCount - 1;
    int found = -1;

    /* Binary Search Logic */

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (courseList[mid].id == target)
        {
            found = mid;
            break;
        }
        else if (courseList[mid].id < target)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    /* Display Result */

    if (found != -1)
    {
        Course c = courseList[found];

        printf("\nCourse Found!\n");
        printf("Course ID: %d\n", c.id);
        printf("Course Code: %s\n", c.course_code);
        printf("Course Name: %s\n", c.course_name);
        printf("Faculty ID: %d\n", c.faculty_id);
        printf("Student Count: %d\n", c.student_count);
        printf("Sessions Per Week: %d\n", c.sessions_per_week);
    }
    else
    {
        printf("\nCourse with ID %d not found.\n", target);
    }
}