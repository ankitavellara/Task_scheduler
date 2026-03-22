#ifndef TASK_H
#define TASK_H

#define MAX_DETAILS 100

typedef struct Task {
    int taskId;
    int submissionTime;   
    char details[MAX_DETAILS];
    int completed;        
} Task;

typedef struct BSTNode {
    Task data;
    struct BSTNode *left, *right;
} BSTNode;

BSTNode* addTaskBST(BSTNode *root, int taskId, int submissionTime, const char *details);
BSTNode* cancelTaskBST(BSTNode *root, int taskId);
BSTNode* updateSubmissionTimeBST(BSTNode *root, int taskId, int newTime);
void serveTaskBST(BSTNode *root);
void displayBST(BSTNode *root);
void freeBST(BSTNode *root);

void getNextTask(BSTNode *root);
void serveHighestPriority(BSTNode *root);

#endif
