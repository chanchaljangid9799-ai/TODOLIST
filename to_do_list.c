#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*
 * TO-DO LIST & TASK MANAGER
 * -------------------------
 * A menu-driven task manager implemented in C using a singly linked list.
 *
 * Features:
 * 1. Add, update, and delete tasks
 * 2. Sort tasks by priority, deadline, or title
 * 3. Display all, pending, and completed tasks
 * 4. Search tasks by title keyword
 *
 * Compile (GCC):
 *     gcc to_do_list.c -o to_do_list
 *
 * Run:
 *     ./to_do_list
 * On Windows:
 *     to_do_list.exe
 */

struct Task {
    int id;
    char title[100];
    char priority[20];
    char deadline[20];
    int completed;
    struct Task *next;
};

static struct Task *head = NULL;
static int nextId = 1;

/* Compare two strings without considering letter case (portable C). */
int compareIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        int charA = tolower((unsigned char)*a);
        int charB = tolower((unsigned char)*b);

        if (charA != charB) {
            return charA - charB;
        }

        a++;
        b++;
    }

    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* Read a line of text and remove its trailing newline. */
void readString(char str[], int size) {
    if (fgets(str, size, stdin) != NULL) {
        str[strcspn(str, "\n")] = '\0';
    } else {
        str[0] = '\0';
    }
}

/* Find a task using its unique ID. */
struct Task *findTask(int id) {
    struct Task *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}

/* Display the details of one task. */
void displayTask(const struct Task *temp) {
    printf("\nID: %d", temp->id);
    printf("\nTitle: %s", temp->title);
    printf("\nPriority: %s", temp->priority);
    printf("\nDeadline: %s", temp->deadline);
    printf("\nStatus: %s\n",
           temp->completed ? "Completed" : "Pending");
    printf("--------------------------\n");
}

/* MODULE 1: Add a new task. */
void addTask(void) {
    struct Task *newTask = malloc(sizeof(struct Task));

    if (newTask == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newTask->id = nextId++;

    printf("\nEnter Task Title: ");
    readString(newTask->title, sizeof(newTask->title));

    printf("Enter Priority (High/Medium/Low): ");
    readString(newTask->priority, sizeof(newTask->priority));

    printf("Enter Deadline (YYYY-MM-DD): ");
    readString(newTask->deadline, sizeof(newTask->deadline));

    newTask->completed = 0;
    newTask->next = NULL;

    if (head == NULL) {
        head = newTask;
    } else {
        struct Task *temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newTask;
    }

    printf("\nTask Added Successfully!\n");
}

/* MODULE 2: Update an existing task. */
void updateTask(void) {
    int id;
    int choice;

    printf("\nEnter Task ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid Task ID!\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return;
    }
    getchar();

    struct Task *temp = findTask(id);

    if (temp == NULL) {
        printf("Task Not Found!\n");
        return;
    }

    printf("\n1. Update Title");
    printf("\n2. Update Priority");
    printf("\n3. Update Deadline");
    printf("\n4. Mark Completed");
    printf("\nEnter Choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid Choice!\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return;
    }
    getchar();

    switch (choice) {
        case 1:
            printf("Enter New Title: ");
            readString(temp->title, sizeof(temp->title));
            break;

        case 2:
            printf("Enter New Priority: ");
            readString(temp->priority, sizeof(temp->priority));
            break;

        case 3:
            printf("Enter New Deadline: ");
            readString(temp->deadline, sizeof(temp->deadline));
            break;

        case 4:
            temp->completed = 1;
            printf("Task Completed!\n");
            return;

        default:
            printf("Invalid Choice!\n");
            return;
    }

    printf("Task Updated Successfully!\n");
}

/* MODULE 2: Delete a task using its ID. */
void deleteTask(void) {
    int id;

    printf("\nEnter Task ID to Delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid Task ID!\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return;
    }
    getchar();

    struct Task *temp = head;
    struct Task *prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Task Not Found!\n");
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    printf("Task Deleted Successfully!\n");
}

/* Return a numeric rank for each priority level. */
int priorityRank(const char priority[]) {
    if (compareIgnoreCase(priority, "High") == 0) {
        return 1;
    }

    if (compareIgnoreCase(priority, "Medium") == 0) {
        return 2;
    }

    if (compareIgnoreCase(priority, "Low") == 0) {
        return 3;
    }

    return 4;
}

/* MODULE 3: Sort tasks by priority, deadline, or title. */
void sortTasks(void) {
    int choice;
    int swapped;

    if (head == NULL || head->next == NULL) {
        printf("Not Enough Tasks to Sort!\n");
        return;
    }

    printf("\n1. Sort by Priority");
    printf("\n2. Sort by Deadline");
    printf("\n3. Sort by Title");
    printf("\nEnter Choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid Choice!\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return;
    }
    getchar();

    if (choice < 1 || choice > 3) {
        printf("Invalid Choice!\n");
        return;
    }

    do {
        swapped = 0;
        struct Task *temp = head;

        while (temp->next != NULL) {
            int condition = 0;

            if (choice == 1) {
                condition = priorityRank(temp->priority) >
                            priorityRank(temp->next->priority);
            } else if (choice == 2) {
                condition = strcmp(temp->deadline,
                                   temp->next->deadline) > 0;
            } else if (choice == 3) {
                condition = compareIgnoreCase(temp->title,
                                              temp->next->title) > 0;
            }

            if (condition) {
                /*
                 * Swap task data, not linked-list pointers.
                 * The node links remain unchanged.
                 */
                struct Task data = *temp;
                struct Task *next = temp->next;

                temp->id = next->id;
                strcpy(temp->title, next->title);
                strcpy(temp->priority, next->priority);
                strcpy(temp->deadline, next->deadline);
                temp->completed = next->completed;

                next->id = data.id;
                strcpy(next->title, data.title);
                strcpy(next->priority, data.priority);
                strcpy(next->deadline, data.deadline);
                next->completed = data.completed;

                swapped = 1;
            }

            temp = temp->next;
        }
    } while (swapped);

    printf("Tasks Sorted Successfully!\n");
}

/* MODULE 4: Display every task. */
void displayAll(void) {
    struct Task *temp = head;

    if (temp == NULL) {
        printf("\nNo Tasks Available!\n");
        return;
    }

    while (temp != NULL) {
        displayTask(temp);
        temp = temp->next;
    }
}

/* MODULE 4: Display tasks that are still pending. */
void displayPending(void) {
    struct Task *temp = head;
    int found = 0;

    while (temp != NULL) {
        if (temp->completed == 0) {
            displayTask(temp);
            found = 1;
        }

        temp = temp->next;
    }

    if (!found) {
        printf("No Pending Tasks!\n");
    }
}

/* MODULE 4: Display completed tasks. */
void displayCompleted(void) {
    struct Task *temp = head;
    int found = 0;

    while (temp != NULL) {
        if (temp->completed == 1) {
            displayTask(temp);
            found = 1;
        }

        temp = temp->next;
    }

    if (!found) {
        printf("No Completed Tasks!\n");
    }
}

/* MODULE 4: Search task titles using a keyword. */
void searchTask(void) {
    char keyword[100];
    int found = 0;

    printf("\nEnter Task Keyword: ");
    readString(keyword, sizeof(keyword));

    for (int i = 0; keyword[i] != '\0'; i++) {
        keyword[i] = (char)tolower((unsigned char)keyword[i]);
    }

    struct Task *temp = head;

    while (temp != NULL) {
        char title[100];

        strcpy(title, temp->title);

        for (int i = 0; title[i] != '\0'; i++) {
            title[i] = (char)tolower((unsigned char)title[i]);
        }

        if (strstr(title, keyword) != NULL) {
            displayTask(temp);
            found = 1;
        }

        temp = temp->next;
    }

    if (!found) {
        printf("No Matching Task Found!\n");
    }
}

/* Release all dynamically allocated task nodes. */
void freeMemory(void) {
    while (head != NULL) {
        struct Task *temp = head;
        head = head->next;
        free(temp);
    }
}

/* MAIN FUNCTION: Display the menu and handle user choices. */
int main(void) {
    int choice;

    do {
        printf("\n================================");
        printf("\n       TO-DO LIST & TASK MANAGER");
        printf("\n================================");

        printf("\n1. Add Task");
        printf("\n2. Update Task");
        printf("\n3. Delete Task");
        printf("\n4. Sort Tasks");
        printf("\n5. Display All Tasks");
        printf("\n6. Display Pending Tasks");
        printf("\n7. Display Completed Tasks");
        printf("\n8. Search Task");
        printf("\n9. Exit");

        printf("\n\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input!\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            continue;
        }

        getchar();

        switch (choice) {
            case 1:
                addTask();
                break;

            case 2:
                updateTask();
                break;

            case 3:
                deleteTask();
                break;

            case 4:
                sortTasks();
                break;

            case 5:
                displayAll();
                break;

            case 6:
                displayPending();
                break;

            case 7:
                displayCompleted();
                break;

            case 8:
                searchTask();
                break;

            case 9:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }
    } while (choice != 9);

    freeMemory();
    return 0;
}
