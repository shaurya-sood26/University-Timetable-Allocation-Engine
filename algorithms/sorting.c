#include <stdio.h>
#include <stdlib.h>
#include "scheduler.h"

/* Merge two sorted portions */

static void merge(Course arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Course *L = malloc(n1 * sizeof(Course));
    Course *R = malloc(n2 * sizeof(Course));

    if (L == NULL || R == NULL)
    {
        printf("Memory allocation failed.\n");
        free(L);
        free(R);
        return;
    }

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i].id <= R[j].id)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

/* Recursive Merge Sort */

static void mergeSort(Course arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

/* Public function */

void sortCoursesByID(void)
{
    printf("\n========== MERGE SORT ==========\n");

    if (courseCount == 0)
    {
        printf("No courses available to sort.\n");
        return;
    }

    printf("\nBefore Sorting:\n");

    for (int i = 0; i < courseCount; i++)
        printf("%d ", courseList[i].id);

    mergeSort(courseList, 0, courseCount - 1);

    printf("\n\nAfter Sorting:\n");

    for (int i = 0; i < courseCount; i++)
        printf("%d ", courseList[i].id);

    printf("\nCourses sorted successfully!\n");
}