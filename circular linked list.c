#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* last = NULL;


void createList() {
    int n, data;
    printf("Enter number of nodes to create: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("Invalid number of nodes!\n");
        return;
    }
    
 
    while (last != NULL) {
        struct Node* temp = last->next;
        if (temp == last) {
            free(last);
            last = NULL;
        } else {
            last->next = temp->next;
            free(temp);
        }
    }
    
    printf("Enter %d elements:\n", n);
    
    for (int i = 0; i < n; i++) {
        scanf("%d", &data);
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->data = data;
        
        if (last == NULL) {
            last = newNode;
            newNode->next = newNode;
        } else {
            newNode->next = last->next;
            last->next = newNode;
        }
    }
    printf("Circular linked list created with %d nodes.\n", n);
}

void display() {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = last->next;
    printf("Circular Linked List: ");
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != last->next);
    printf("\n");
}

void insertAtBeginning(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;

    if (last == NULL) {
        last = newNode;
        newNode->next = newNode;
    } else {
        newNode->next = last->next;
        last->next = newNode;
    }
    printf("Inserted %d at the beginning.\n", data);
}

void insertAtPosition(int data, int position) {
    if (position <= 0) {
        printf("Position should be >= 1\n");
        return;
    }
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;

    if (last == NULL) {
        if (position != 1) {
            printf("List is empty. Can only insert at position 1.\n");
            free(newNode);
            return;
        }
        last = newNode;
        newNode->next = newNode;
        printf("Inserted %d at position %d.\n", data, position);
        return;
    }
    if (position == 1) {
        newNode->next = last->next;
        last->next = newNode;
        printf("Inserted %d at position %d.\n", data, position);
        return;
    }

    struct Node* temp = last->next;
    int count = 1;
    while (count < position - 1 && temp != last) {
        temp = temp->next;
        count++;
    }
    if (count != position - 1) {
        printf("Position out of range.\n");
        free(newNode);
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    if (temp == last) {
        last = newNode;
    }
    printf("Inserted %d at position %d.\n", data, position);
}


void deleteAtBeginning() {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = last->next;
    if (last->next == last) {
        free(temp);
        last = NULL;
    } else {
        last->next = temp->next;
        free(temp);
    }
    printf("Deleted node at beginning.\n");
}


void deleteAtPosition(int position) {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    if (position <= 0) {
        printf("Position should be >= 1\n");
        return;
    }

    struct Node* current = last->next;
    struct Node* prev = last;
    int count = 1;

    if (position == 1) {
        if (last->next == last) {
            free(last);
            last = NULL;
        } else {
            prev->next = current->next;
            free(current);
        }
        printf("Deleted node at position %d.\n", position);
        return;
    }

    while (count < position && current != last) {
        prev = current;
        current = current->next;
        count++;
    }
    if (count != position) {
        printf("Position out of range.\n");
        return;
    }
    prev->next = current->next;
    if (current == last) {
        last = prev;
    }
    free(current);
    printf("Deleted node at position %d.\n", position);
}

int searchNode(int key) {
    if (last == NULL) {
        printf("List is empty.\n");
        return -1;
    }
    
    struct Node* temp = last->next;
    int position = 1;
    
    do {
        if (temp->data == key) {
            printf("Element %d found at position %d.\n", key, position);
            return position;
        }
        temp = temp->next;
        position++;
    } while (temp != last->next);
    
    printf("Element %d not found in the list.\n", key);
    return -1;
}

int main() {
    int choice, data, position, key;
    while (1) {
        printf("\nCircular Linked List Operations:\n");
        printf("1. Create list\n");      
        printf("2. Insert at beginning\n");
        printf("3. Insert at position\n");
        printf("4. Delete at beginning\n");
        printf("5. Delete at position\n");
        printf("6. Display list\n");
        printf("7. Search element\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: 
                createList();
                break;
            case 2:
                printf("Enter data to insert at beginning: ");
                scanf("%d", &data);
                insertAtBeginning(data);
                break;
            case 3:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                printf("Enter position to insert at: ");
                scanf("%d", &position);
                insertAtPosition(data, position);
                break;
            case 4:
                deleteAtBeginning();
                break;
            case 5:
                printf("Enter position to delete from: ");
                scanf("%d", &position);
                deleteAtPosition(position);
                break;
            case 6:
                display();
                break;
            case 7:
                printf("Enter element to search: ");
                scanf("%d", &key);
                searchNode(key);
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
