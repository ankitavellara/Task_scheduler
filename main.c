#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"

int main() {
    BSTNode *root = NULL;
    int choice, id, time;
    char details[MAX_DETAILS];

    do {
        printf("\n--- Task Scheduler ---\n");
        printf("1. Add Task\n");
        printf("2. Serve Task\n");
        printf("3. Cancel Task\n");
        printf("4. Update Submission Time\n");
        printf("5. Display Tasks\n");
        printf("6. Exit\n");
        printf("6. Get Next Task\n");
        printf("7. Serve Highest Priority Task\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Task ID: ");
                scanf("%d", &id);

                printf("Enter Submission Time in minutes: ");
                scanf("%d", &time);

                getchar();
                printf("Enter Details: ");
                fgets(details, MAX_DETAILS, stdin);
                details[strcspn(details, "\n")] = '\0';

                root = addTaskBST(root, id, time, details);
                break;

            case 2:
                serveTaskBST(root);
                break;

            case 3:
                printf("Enter Task ID to cancel: ");
                scanf("%d", &id);
                root = cancelTaskBST(root, id);
                break;

            case 4:
                printf("Enter Task ID to update: ");
                scanf("%d", &id);
                printf("Enter new submission time: ");
                scanf("%d", &time);
                root = updateSubmissionTimeBST(root, id, time);
                break;

            case 5:
                printf("\n--- All Tasks ---\n");
                displayBST(root);
                break;

            case 6:
                getNextTask(root);
                break;

            case 7:
                serveHighestPriority(root);
                break;
            
            case 8:
                printf("Exiting...\n");
                freeBST(root);
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 6);

    return 0;
}
