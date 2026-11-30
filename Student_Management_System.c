#include <stdio.h>
#include <string.h>

struct Student
{
    int roll;
    char name[30];
    char branch[20];
    float marks;
};

void addStudent(struct Student s[], int *n);
void displayStudents(struct Student s[], int n);
void updateStudent(struct Student s[], int n);
void deleteStudent(struct Student s[], int *n);
void searchStudent(struct Student s[], int n);
void reports(struct Student s[], int n);
void sorting(struct Student s[], int n);
void rankList(struct Student s[], int n);
void topper(struct Student s[], int n);

int main()
{
    struct Student s[100];
    int n = 0, choice;

    do
    {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n2. Display Students\n3. Update Student\n");
        printf("4. Delete Student\n5. Search Student\n6. Reports\n");
        printf("7. Sorting\n8. Rank List\n9. Topper\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addStudent(s, &n);
            break;
        case 2:
            displayStudents(s, n);
            break;
        case 3:
            updateStudent(s, n);
            break;
        case 4:
            deleteStudent(s, &n);
            break;
        case 5:
            searchStudent(s, n);
            break;
        case 6:
            reports(s, n);
            break;
        case 7:
            sorting(s, n);
            break;
        case 8:
            rankList(s, n);
            break;
        case 9:
            topper(s, n);
            break;
        case 0:
            printf("Thank you!\n");
            break;
        default:
            printf("Wrong choice!\n");
        }
    } while (choice != 0);

    return 0;
}

/* MODULE 1: Add a new student */
void addStudent(struct Student s[], int *n)
{
    int i, roll;

    if (*n >= 100)
    {
        printf("Student list is full!\n");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    for (i = 0; i < *n; i++)
    {
        if (s[i].roll == roll)
        {
            printf("Roll number already exists!\n");
            return;
        }
    }

    s[*n].roll = roll;
    printf("Enter name: ");
    scanf(" %29[^\n]", s[*n].name);
    printf("Enter branch: ");
    scanf(" %19[^\n]", s[*n].branch);

    do
    {
        printf("Enter marks (0-100): ");
        scanf("%f", &s[*n].marks);
        if (s[*n].marks < 0 || s[*n].marks > 100)
            printf("Enter marks between 0 and 100.\n");
    } while (s[*n].marks < 0 || s[*n].marks > 100);

    (*n)++;
    printf("Student added successfully!\n");
}

/* MODULE 2: Display all records */
void displayStudents(struct Student s[], int n)
{
    int i;

    if (n == 0)
    {
        printf("No student records found!\n");
        return;
    }

    printf("\nRoll\tName\t\tBranch\t\tMarks\n");
    for (i = 0; i < n; i++)
        printf("%d\t%-15s\t%-12s\t%.2f\n",
               s[i].roll, s[i].name, s[i].branch, s[i].marks);

    printf("Total students: %d\n", n);
}

void updateStudent(struct Student s[], int n)
{
    int roll, i, found = 0;

    printf("Enter roll number to update: ");
    scanf("%d", &roll);

    for (i = 0; i < n; i++)
    {
        if (s[i].roll == roll)
        {
            printf("Enter new name: ");
            scanf(" %29[^\n]", s[i].name);
            printf("Enter new branch: ");
            scanf(" %19[^\n]", s[i].branch);
            do
            {
                printf("Enter new marks (0-100): ");
                scanf("%f", &s[i].marks);
            } while (s[i].marks < 0 || s[i].marks > 100);
            printf("Record updated!\n");
            found = 1;
            break;
        }
    }
    if (found == 0)
        printf("Student not found!\n");
}

void deleteStudent(struct Student s[], int *n)
{
    int roll, i, j, found = 0;

    printf("Enter roll number to delete: ");
    scanf("%d", &roll);

    for (i = 0; i < *n; i++)
    {
        if (s[i].roll == roll)
        {
            for (j = i; j < *n - 1; j++)
                s[j] = s[j + 1];
            (*n)--;
            printf("Record deleted!\n");
            found = 1;
            break;
        }
    }
    if (found == 0)
        printf("Student not found!\n");
}

/* MODULE 3: Linear search by roll number or search by name */
void searchStudent(struct Student s[], int n)
{
    int choice, roll, i, found = 0;
    char name[30];

    printf("1. Search by roll number\n2. Search by name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter roll number: ");
        scanf("%d", &roll);
        for (i = 0; i < n; i++)
        {
            if (s[i].roll == roll)
            {
                printf("Found: %d %s %s %.2f\n",
                       s[i].roll, s[i].name, s[i].branch, s[i].marks);
                found = 1;
                break;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter name: ");
        scanf(" %29[^\n]", name);
        for (i = 0; i < n; i++)
        {
            if (strcmp(s[i].name, name) == 0)
            {
                printf("Found: %d %s %s %.2f\n",
                       s[i].roll, s[i].name, s[i].branch, s[i].marks);
                found = 1;
                break;
            }
        }
    }
    else
    {
        printf("Wrong choice!\n");
        return;
    }

    if (found == 0)
        printf("Student record not found!\n");
}

/* MODULE 2: Reports */
void reports(struct Student s[], int n)
{
    int choice, i, j, count, used[100] = {0};

    printf("1. Student-wise report\n2. Branch-wise report\n3. Total students\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        displayStudents(s, n);
    }
    else if (choice == 2)
    {
        if (n == 0)
        {
            printf("No records found!\n");
            return;
        }
        for (i = 0; i < n; i++)
        {
            if (used[i] == 0)
            {
                count = 0;
                printf("\nBranch: %s\n", s[i].branch);
                printf("Roll\tName\t\tMarks\n");
                for (j = i; j < n; j++)
                {
                    if (strcmp(s[i].branch, s[j].branch) == 0)
                    {
                        printf("%d\t%-15s\t%.2f\n",
                               s[j].roll, s[j].name, s[j].marks);
                        used[j] = 1;
                        count++;
                    }
                }
                printf("Students in this branch: %d\n", count);
            }
        }
    }
    else if (choice == 3)
    {
        printf("Total students: %d\n", n);
    }
    else
    {
        printf("Wrong choice!\n");
    }
}

/* MODULE 4: Bubble, Selection and Insertion Sort */
void sorting(struct Student s[], int n)
{
    int method, type, i, j, min, change;
    struct Student temp, key;

    if (n < 2)
    {
        printf("Add at least two students first.\n");
        return;
    }

    printf("1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\n");
    printf("Choose method: ");
    scanf("%d", &method);
    printf("Sort by: 1.Roll  2.Name  3.Marks (high to low): ");
    scanf("%d", &type);

    if (type < 1 || type > 3)
    {
        printf("Wrong sorting choice!\n");
        return;
    }

    if (method == 1)
    {
        for (i = 0; i < n - 1; i++)
        {
            for (j = 0; j < n - i - 1; j++)
            {
                change = 0;
                if (type == 1 && s[j].roll > s[j + 1].roll)
                    change = 1;
                if (type == 2 && strcmp(s[j].name, s[j + 1].name) > 0)
                    change = 1;
                if (type == 3 && s[j].marks < s[j + 1].marks)
                    change = 1;
                if (change)
                {
                    temp = s[j];
                    s[j] = s[j + 1];
                    s[j + 1] = temp;
                }
            }
        }
    }
    else if (method == 2)
    {
        for (i = 0; i < n - 1; i++)
        {
            min = i;
            for (j = i + 1; j < n; j++)
            {
                if (type == 1 && s[j].roll < s[min].roll)
                    min = j;
                if (type == 2 && strcmp(s[j].name, s[min].name) < 0)
                    min = j;
                if (type == 3 && s[j].marks > s[min].marks)
                    min = j;
            }
            temp = s[i];
            s[i] = s[min];
            s[min] = temp;
        }
    }
    else if (method == 3)
    {
        for (i = 1; i < n; i++)
        {
            key = s[i];
            j = i - 1;
            while (j >= 0)
            {
                change = 0;
                if (type == 1 && s[j].roll > key.roll)
                    change = 1;
                if (type == 2 && strcmp(s[j].name, key.name) > 0)
                    change = 1;
                if (type == 3 && s[j].marks < key.marks)
                    change = 1;
                if (change)
                {
                    s[j + 1] = s[j];
                    j--;
                }
                else
                    break;
            }
            s[j + 1] = key;
        }
    }
    else
    {
        printf("Wrong sorting method!\n");
        return;
    }

    printf("Records sorted successfully!\n");
    displayStudents(s, n);
}

/* Rank list using a separate copied array */
void rankList(struct Student s[], int n)
{
    struct Student copy[100], temp;
    int i, j;

    if (n == 0)
    {
        printf("No records found!\n");
        return;
    }

    for (i = 0; i < n; i++)
        copy[i] = s[i];

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (copy[j].marks < copy[j + 1].marks)
            {
                temp = copy[j];
                copy[j] = copy[j + 1];
                copy[j + 1] = temp;
            }
        }
    }

    printf("\nRank\tRoll\tName\t\tMarks\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%-15s\t%.2f\n",
               i + 1, copy[i].roll, copy[i].name, copy[i].marks);
}

/* Find the student with highest marks */
void topper(struct Student s[], int n)
{
    int i;
    float highest;

    if (n == 0)
    {
        printf("No records found!\n");
        return;
    }

    highest = s[0].marks;
    for (i = 1; i < n; i++)
        if (s[i].marks > highest)
            highest = s[i].marks;

    printf("\nTopper details:\n");
    for (i = 0; i < n; i++)
    {
        if (s[i].marks == highest)
            printf("Roll: %d  Name: %s  Branch: %s  Marks: %.2f\n",
                   s[i].roll, s[i].name, s[i].branch, s[i].marks);
    }
}
