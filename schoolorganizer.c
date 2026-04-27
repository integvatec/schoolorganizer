#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ----------- STACK (Undo Grade) -----------

typedef struct StackNode {
    int studentId;
    int courseId;
    float oldGrade;
    struct StackNode* next;
} StackNode;

StackNode* top = NULL;

void push(int sid, int cid, float grade) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    newNode->studentId = sid;
    newNode->courseId = cid;
    newNode->oldGrade = grade;
    newNode->next = top;
    top = newNode;
}

StackNode* pop() {
    if (!top) return NULL;
    StackNode* temp = top;
    top = top->next;
    return temp;
}

// ----------- COURSE LIST -----------

typedef struct CourseNode {
    int courseId;
    char courseName[50];
    float grade;
    struct CourseNode* next;
} CourseNode;

// ----------- STUDENT TREE -----------

typedef struct StudentNode {
    int id;
    char name[50];
    int year;

    CourseNode* courses;

    struct StudentNode* left;
    struct StudentNode* right;
} StudentNode;

// ----------- BST FUNCTIONS -----------

StudentNode* createStudent(int id, char* name, int year) {
    StudentNode* s = (StudentNode*)malloc(sizeof(StudentNode));
    s->id = id;
    strcpy(s->name, name);
    s->year = year;
    s->courses = NULL;
    s->left = s->right = NULL;
    return s;
}

StudentNode* insertStudent(StudentNode* root, StudentNode* newStudent) {
    if (!root) return newStudent;

    if (newStudent->id < root->id)
        root->left = insertStudent(root->left, newStudent);
    else
        root->right = insertStudent(root->right, newStudent);

    return root;
}

StudentNode* findStudent(StudentNode* root, int id) {
    if (!root) return NULL;

    if (id == root->id) return root;
    if (id < root->id) return findStudent(root->left, id);
    return findStudent(root->right, id);
}

// ----------- COURSE FUNCTIONS -----------

void addCourseToStudent(StudentNode* student, int cid, char* cname) {
    CourseNode* c = (CourseNode*)malloc(sizeof(CourseNode));
    c->courseId = cid;
    strcpy(c->courseName, cname);
    c->grade = -1;
    c->next = student->courses;
    student->courses = c;
}

void assignGrade(StudentNode* student, int cid, float grade) {
    CourseNode* temp = student->courses;

    while (temp) {
        if (temp->courseId == cid) {
            push(student->id, cid, temp->grade); // save old grade
            temp->grade = grade;
            printf("Grade assigned.\n");
            return;
        }
        temp = temp->next;
    }

    printf("Course not found.\n");
}

// ----------- UNDO FEATURE -----------

void undo(StudentNode* root) {
    StackNode* last = pop();

    if (!last) {
        printf("Nothing to undo.\n");
        return;
    }

    StudentNode* s = findStudent(root, last->studentId);
    if (!s) return;

    CourseNode* c = s->courses;
    while (c) {
        if (c->courseId == last->courseId) {
            c->grade = last->oldGrade;
            printf("Undo successful.\n");
            return;
        }
        c = c->next;
    }
}

// ----------- DISPLAY -----------

void printStudent(StudentNode* s) {
    printf("\nID: %d\nName: %s\nYear: %d\n", s->id, s->name, s->year);

    CourseNode* c = s->courses;
    float total = 0;
    int count = 0;

    while (c) {
        printf("Course: %s | Grade: ", c->courseName);
        if (c->grade < 0)
            printf("N/A\n");
        else {
            printf("%.2f\n", c->grade);
            total += c->grade;
            count++;
        }
        c = c->next;
    }

    if (count > 0)
        printf("Average: %.2f\n", total / count);
}

// ----------- MENU -----------

void menu() {
    printf("\n=== School System (Advanced) ===\n");
    printf("1. Add Student\n");
    printf("2. Add Course to Student\n");
    printf("3. Assign Grade\n");
    printf("4. View Student Profile\n");
    printf("5. Undo Last Grade\n");
    printf("6. Exit\n");
    printf("Choice: ");
}

// ----------- MAIN -----------

int main() {
    StudentNode* root = NULL;
    int choice;

    while (1) {
        menu();
        scanf("%d", &choice);

        if (choice == 1) {
            int id, year;
            char name[50];

            printf("ID: ");
            scanf("%d", &id);
            printf("Name: ");
            scanf(" %[^\n]", name);
            printf("Year: ");
            scanf("%d", &year);

            root = insertStudent(root, createStudent(id, name, year));

        } else if (choice == 2) {
            int id, cid;
            char cname[50];

            printf("Student ID: ");
            scanf("%d", &id);

            StudentNode* s = findStudent(root, id);
            if (!s) {
                printf("Student not found.\n");
                continue;
            }

            printf("Course ID: ");
            scanf("%d", &cid);
            printf("Course Name: ");
            scanf(" %[^\n]", cname);

            addCourseToStudent(s, cid, cname);

        } else if (choice == 3) {
            int id, cid;
            float grade;

            printf("Student ID: ");
            scanf("%d", &id);
            StudentNode* s = findStudent(root, id);
            if (!s) {
                printf("Student not found.\n");
                continue;
            }

            printf("Course ID: ");
            scanf("%d", &cid);
            printf("Grade: ");
            scanf("%f", &grade);

            assignGrade(s, cid, grade);

        } else if (choice == 4) {
            int id;
            printf("Student ID: ");
            scanf("%d", &id);

            StudentNode* s = findStudent(root, id);
            if (!s)
                printf("Not found.\n");
            else
                printStudent(s);

        } else if (choice == 5) {
            undo(root);

        } else if (choice == 6) {
            break;
        }
    }

    return 0;
}