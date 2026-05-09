#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

// Insert at end
void append(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    struct Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;
}

// Insert at beginning
void prepend(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    struct Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    newNode->next = head;
    temp->next = newNode;
    head = newNode;
}

// Delete a node
void deleteNode(int key) {
    if (head == NULL) return;

    struct Node *curr = head, *prev = NULL;

    // If head node is to be deleted
    if (curr->data == key) {
        if (curr->next == head) {
            free(curr);
            head = NULL;
            return;
        }

        struct Node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }

        temp->next = curr->next;
        head = curr->next;
        free(curr);
        return;
    }

    prev = curr;
    curr = curr->next;

    while (curr != head) {
        if (curr->data == key) {
            prev->next = curr->next;
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

// Display the list
void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node* temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("(back to head)\n");
}

// Main function
int main() {
    append(10);
    append(20);
    append(30);

    prepend(5);

    display();   // 5 -> 10 -> 20 -> 30 -> (back to head)

    deleteNode(20);
    display();   // 5 -> 10 -> 30 -> (back to head)

    return 0;
}