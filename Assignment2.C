#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STUDENTS 100
#define MAX_NAME 50

typedef struct {
    int roll;
    char name[MAX_NAME];
    int marks;
} Student;

// Global variables for counting comparisons
long long comparisonCount = 0;

// ==================== UTILITY FUNCTIONS ====================
void displayStudents(Student arr[], int n, const char *title) {
    printf("\n---- %s ----\n", title);
    printf("Roll\tName\t\tMarks\n");
    printf("=====================================\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%-15s\t%d\n", arr[i].roll, arr[i].name, arr[i].marks);
    }
}

void copyArray(Student src[], Student dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

// ==================== SORTING ALGORITHMS ====================
void bubbleSort(Student arr[], int n, int ascending) {
    comparisonCount = 0;
    clock_t start = clock();
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisonCount++;
            int cond = ascending ? (arr[j].marks > arr[j + 1].marks) : 
                                   (arr[j].marks < arr[j + 1].marks);
            if (cond) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    clock_t end = clock();
    printf("Bubble Sort - Comparisons: %lld, Time: %.6f sec\n", 
           comparisonCount, (double)(end - start) / CLOCKS_PER_SEC);
}

void insertionSort(Student arr[], int n, int ascending) {
    comparisonCount = 0;
    clock_t start = clock();
    
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;
        
        while (j >= 0) {
            comparisonCount++;
            int cond = ascending ? (arr[j].marks > key.marks) : 
                                   (arr[j].marks < key.marks);
            if (cond) {
                arr[j + 1] = arr[j];
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    clock_t end = clock();
    printf("Insertion Sort - Comparisons: %lld, Time: %.6f sec\n", 
           comparisonCount, (double)(end - start) / CLOCKS_PER_SEC);
}

void selectionSort(Student arr[], int n, int ascending) {
    comparisonCount = 0;
    clock_t start = clock();
    
    for (int i = 0; i < n - 1; i++) {
        int extIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisonCount++;
            int cond = ascending ? (arr[j].marks < arr[extIdx].marks) : 
                                   (arr[j].marks > arr[extIdx].marks);
            if (cond) {
                extIdx = j;
            }
        }
        Student temp = arr[i];
        arr[i] = arr[extIdx];
        arr[extIdx] = temp;
    }
    clock_t end = clock();
    printf("Selection Sort - Comparisons: %lld, Time: %.6f sec\n", 
           comparisonCount, (double)(end - start) / CLOCKS_PER_SEC);
}

void merge(Student arr[], int left, int mid, int right, int ascending) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    Student L[n1], R[n2];
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        comparisonCount++;
        int cond = ascending ? (L[i].marks <= R[j].marks) : 
                               (L[i].marks >= R[j].marks);
        if (cond) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(Student arr[], int left, int right, int ascending) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, ascending);
        mergeSort(arr, mid + 1, right, ascending);
        merge(arr, left, mid, right, ascending);
    }
}

int partition(Student arr[], int low, int high, int ascending) {
    Student pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        comparisonCount++;
        int cond = ascending ? (arr[j].marks < pivot.marks) : 
                               (arr[j].marks > pivot.marks);
        if (cond) {
            i++;
            Student temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    Student temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void quickSort(Student arr[], int low, int high, int ascending) {
    if (low < high) {
        int pi = partition(arr, low, high, ascending);
        quickSort(arr, low, pi - 1, ascending);
        quickSort(arr, pi + 1, high, ascending);
    }
}

void quickSortWrapper(Student arr[], int n, int ascending) {
    comparisonCount = 0;
    clock_t start = clock();
    quickSort(arr, 0, n - 1, ascending);
    clock_t end = clock();
    printf("Quick Sort - Comparisons: %lld, Time: %.6f sec\n", 
           comparisonCount, (double)(end - start) / CLOCKS_PER_SEC);
}

void mergeSortWrapper(Student arr[], int n, int ascending) {
    comparisonCount = 0;
    clock_t start = clock();
    mergeSort(arr, 0, n - 1, ascending);
    clock_t end = clock();
    printf("Merge Sort - Comparisons: %lld, Time: %.6f sec\n", 
           comparisonCount, (double)(end - start) / CLOCKS_PER_SEC);
}

// ==================== SEARCHING ALGORITHMS ====================
int linearSearch(Student arr[], int n, int roll) {
    for (int i = 0; i < n; i++) {
        if (arr[i].roll == roll)
            return i;
    }
    return -1;
}

int binarySearch(Student arr[], int n, int roll) {
    int left = 0, right = n - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid].roll == roll)
            return mid;
        else if (arr[mid].roll < roll)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// ==================== REAL-WORLD SCENARIOS ====================
void findTop3(Student arr[], int n) {
    Student temp[MAX_STUDENTS];
    copyArray(arr, temp, n);
    
    printf("\n---- TOP 3 STUDENTS ----\n");
    printf("Roll\tName\t\tMarks\n");
    printf("=====================================\n");
    
    // Sort in descending order
    comparisonCount = 0;
    for (int i = 0; i < n - 1 && i < 3; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (temp[j].marks < temp[j + 1].marks) {
                Student t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
    
    for (int i = 0; i < 3 && i < n; i++) {
        printf("%d\t%-15s\t%d\n", temp[i].roll, temp[i].name, temp[i].marks);
    }
}

void findFailingStudents(Student arr[], int n) {
    printf("\n---- FAILING STUDENTS (Marks < 40) ----\n");
    printf("Roll\tName\t\tMarks\n");
    printf("=====================================\n");
    
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].marks < 40) {
            printf("%d\t%-15s\t%d\n", arr[i].roll, arr[i].name, arr[i].marks);
            found = 1;
        }
    }
    
    if (!found)
        printf("No failing students.\n");
}

// ==================== MAIN PROGRAM ====================
int main() {
    int n;
    Student students[MAX_STUDENTS];
    
    printf("========== STUDENT RECORD MANAGEMENT SYSTEM ==========\n\n");
    
    // TASK 1: DATA INPUT
    printf("TASK 1: DATA INPUT\n");
    printf("Enter number of students (max 10): ");
    scanf("%d", &n);
    
    if (n > 10) n = 10;
    if (n < 1) n = 1;
    
    for (int i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);
        printf("Roll No: ");
        scanf("%d", &students[i].roll);
        printf("Name: ");
        scanf("%s", students[i].name);
        printf("Marks: ");
        scanf("%d", &students[i].marks);
    }
    
    displayStudents(students, n, "ORIGINAL DATA");
    
    // TASK 2: SORTING
    printf("\n\n========== TASK 2: SORTING IMPLEMENTATION ==========\n");
    
    Student temp[MAX_STUDENTS];
    
    printf("\n--- ASCENDING ORDER ---\n");
    
    copyArray(students, temp, n);
    bubbleSort(temp, n, 1);
    displayStudents(temp, n, "SORTED BY MARKS (ASCENDING)");
    
    printf("\n--- DESCENDING ORDER ---\n");
    
    copyArray(students, temp, n);
    bubbleSort(temp, n, 0);
    displayStudents(temp, n, "SORTED BY MARKS (DESCENDING)");
    
    printf("\n--- PERFORMANCE COMPARISON ---\n");
    printf("\nAscending (Various Algorithms):\n");
    
    copyArray(students, temp, n);
    bubbleSort(temp, n, 1);
    
    copyArray(students, temp, n);
    insertionSort(temp, n, 1);
    
    copyArray(students, temp, n);
    selectionSort(temp, n, 1);
    
    copyArray(students, temp, n);
    mergeSortWrapper(temp, n, 1);
    
    copyArray(students, temp, n);
    quickSortWrapper(temp, n, 1);
    
    // TASK 3: SEARCHING
    printf("\n\n========== TASK 3: SEARCHING IMPLEMENTATION ==========\n");
    
    int searchRoll;
    printf("\nEnter roll number to search: ");
    scanf("%d", &searchRoll);
    
    // Linear Search
    printf("\n--- LINEAR SEARCH ---\n");
    int result = linearSearch(students, n, searchRoll);
    if (result != -1) {
        printf("Roll: %d → FOUND\n", searchRoll);
        printf("Name: %s, Marks: %d\n", students[result].name, students[result].marks);
    } else {
        printf("Roll: %d → NOT FOUND\n", searchRoll);
    }
    
    // Binary Search (after sorting by roll)
    printf("\n--- BINARY SEARCH ---\n");
    copyArray(students, temp, n);
    
    // Sort by roll number for binary search
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (temp[j].roll > temp[j + 1].roll) {
                Student t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
    
    result = binarySearch(temp, n, searchRoll);
    if (result != -1) {
        printf("Roll: %d → FOUND\n", searchRoll);
        printf("Name: %s, Marks: %d\n", temp[result].name, temp[result].marks);
    } else {
        printf("Roll: %d → NOT FOUND\n", searchRoll);
    }
    
    // TASK 4: REAL-WORLD SCENARIOS
    printf("\n\n========== TASK 4: REAL-WORLD SCENARIOS ==========\n");
    
    findTop3(students, n);
    findFailingStudents(students, n);
    
    printf("\n--- INSTANT SEARCH BY ROLL ID ---\n");
    copyArray(students, temp, n);
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (temp[j].roll > temp[j + 1].roll) {
                Student t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
    printf("Data sorted by Roll for instant search.\n");
    
    printf("\n========== END OF REPORT ==========\n");
    
    return 0;
}