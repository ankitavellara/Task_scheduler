#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"

static BSTNode* createNode(int taskId, int submissionTime, const char *details) {
    BSTNode *node = malloc(sizeof(BSTNode));
    node->data.taskId = taskId;
    node->data.submissionTime = submissionTime;
    strcpy(node->data.details, details);
    node->data.completed = 0;
    node->left = node->right = NULL;
    return node;
}

BSTNode* addTaskBST(BSTNode *root, int taskId, int submissionTime, const char *details) {
    if (root == NULL)
        return createNode(taskId, submissionTime, details);

    if (submissionTime < root->data.submissionTime)
        root->left = addTaskBST(root->left, taskId, submissionTime, details);
    else
        root->right = addTaskBST(root->right, taskId, submissionTime, details);

    return root;
}

static BSTNode* findMin(BSTNode *root) {
    while (root && root->left)
        root = root->left;
    return root;
}

static BSTNode* deleteByTime(BSTNode *root, int time) {
    if (!root) return NULL;

    if (time < root->data.submissionTime)
        root->left = deleteByTime(root->left, time);
    else if (time > root->data.submissionTime)
        root->right = deleteByTime(root->right, time);
    else {
        if (!root->left) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        }
        if (!root->right) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }
        BSTNode *temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteByTime(root->right, temp->data.submissionTime);
    }
    return root;
}

static BSTNode* cancelHelper(BSTNode *root, int taskId, int *found) {
    if (!root) return NULL;

    if (root->data.taskId == taskId) {
        *found = 1;
        printf("Task %d cancelled.\n", taskId);
        return deleteByTime(root, root->data.submissionTime);
    }

    root->left = cancelHelper(root->left, taskId, found);
    root->right = cancelHelper(root->right, taskId, found);
    return root;
}

BSTNode* cancelTaskBST(BSTNode *root, int taskId) {
    int found = 0;
    root = cancelHelper(root, taskId, &found);

    if (!found)
        printf("Task %d not found.\n", taskId);

    return root;
}

static BSTNode* findEarliestPending(BSTNode *root) {
    if (!root) return NULL;

    BSTNode *left = findEarliestPending(root->left);
    if (left) return left;

    if (!root->data.completed)
        return root;

    return findEarliestPending(root->right);
}

void serveTaskBST(BSTNode *root) {
    BSTNode *p = findEarliestPending(root);

    if (!p) {
        printf("No pending tasks to serve.\n");
        return;
    }

    p->data.completed = 1;
    
    printf("Served Task %d: %s\n",
           p->data.taskId,
           p->data.details);
}

static BSTNode* updateHelper(BSTNode *root, int taskId, int newTime, int *found) {
    if (!root) return NULL;

    if (root->data.taskId == taskId) {
        *found = 1;
        Task temp = root->data;

        root = deleteByTime(root, temp.submissionTime);
        printf("Updated Task %d submission time  %d\n", taskId, newTime);

        return addTaskBST(root, temp.taskId, newTime, temp.details);
    }

    root->left = updateHelper(root->left, taskId, newTime, found);
    root->right = updateHelper(root->right, taskId, newTime, found);
    return root;
}

BSTNode* updateSubmissionTimeBST(BSTNode *root, int taskId, int newTime) {
    int found = 0;
    root = updateHelper(root, taskId, newTime, &found);

    if (!found)
        printf("Task %d not found.\n", taskId);

    return root;
}

void displayBST(BSTNode *root) {
    if (!root) return;

    displayBST(root->left);
    printf("ID: %d | Time: %d | %s | %s\n",
           root->data.taskId,
           root->data.submissionTime,
           root->data.details,
           root->data.completed ? "(Completed)" : "(Pending)");
    displayBST(root->right);
}

void freeBST(BSTNode *root) {
    if (!root) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}
