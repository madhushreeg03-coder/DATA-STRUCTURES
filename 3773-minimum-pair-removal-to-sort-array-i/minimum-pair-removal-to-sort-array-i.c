
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

int minimumPairRemoval(int* nums, int numsSize) {
    if (numsSize <= 1)
        return 0;

    Node* head = NULL;
    Node* tail = NULL;

    
    for (int i = 0; i < numsSize; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));

        newNode->data = nums[i];
        newNode->prev = tail;
        newNode->next = NULL;

        if (head == NULL)
            head = newNode;
        else
            tail->next = newNode;

        tail = newNode;
    }

    int operations = 0;

    while (1) {
    
        int sorted = 1;

        Node* curr = head->next;

        while (curr != NULL) {
            if (curr->data < curr->prev->data) {
                sorted = 0;
                break;
            }
            curr = curr->next;
        }

        if (sorted)
            break;

        int minSum = head->data + head->next->data;
        Node* minNode = head;

        curr = head;

        while (curr->next != NULL) {
            int sum = curr->data + curr->next->data;

            if (sum < minSum) {
                minSum = sum;
                minNode = curr;
            }

            curr = curr->next;
        }

        
        Node* delNode = minNode->next;

        minNode->data = minSum;
        minNode->next = delNode->next;

        if (delNode->next != NULL)
            delNode->next->prev = minNode;
        else
            tail = minNode;

        free(delNode);

        operations++;
    }

    Node* curr = head;

    while (curr != NULL) {
        Node* temp = curr;
        curr = curr->next;
        free(temp);
    }

    return operations;
}
