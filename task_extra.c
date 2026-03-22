#include <stdio.h>
#include "task.h"

static BSTNode* findEarliestPending(BSTNode *root) {
    if (!root) return NULL;

    BSTNode *left = findEarliestPending(root->left);
    if (left) return left;

    if (!root->data.completed)
        return root;

    return findEarliestPending(root->right);
}

void getNextTask(BSTNode *root) {
    BSTNode *p = findEarliestPending(root);

    if (!p) {
        printf("No pending tasks found.\n");
        return;
    }

    printf("Next Task To Be Completed -> ID: %d | Time: %d | %s\n",
           p->data.taskId,
           p->data.submissionTime,
           p->data.details);
}


static BSTNode* findHighestPending(BSTNode *root) {
    if (!root) return NULL;

    BSTNode *right = findHighestPending(root->right);
    if (right) return right;

    if (!root->data.completed)
        return root;

    return findHighestPending(root->left);
}

void serveHighestPriority(BSTNode *root) {
    BSTNode *p = findHighestPending(root);

    if (!p) {
        printf("No pending tasks to serve.\n");
        return;
    }

    p->data.completed = 1;

    printf("Highest Priority Task Served -> ID: %d | Time: %d | %s\n",
           p->data.taskId,
           p->data.submissionTime,
           p->data.details);
}
