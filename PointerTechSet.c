#include <stdio.h>
#include <stdlib.h>
// Structure of a node in the linked list
typedef struct link {
    int  elem;
    struct link* next;
}Link;
Link* initLink() {
    int i;
    // 1. Create the head pointer
    Link* p = NULL;
    // 2. Create the head node
    Link* temp = (Link*)malloc(sizeof(Link));
    temp->elem = 0;
    temp->next = NULL;
    // Make the head pointer point to the head node
    p = temp;
    // 3. Make each node's predecessor point to the newly created node
    for (i = 1; i < 5; i++) {
        // Create a node
        Link* a = (Link*)malloc(sizeof(Link));
        a->elem = i;
        a->next = NULL;
        // temp points to the direct predecessor of a
        temp->next = a;
        // Move temp to the next node (a) to prepare for adding another node
        temp = temp->next;
    }
    return p;
}

/*
For a linked list with a head node, the insertion logic is the same in all three cases:
Make the new node's next pointer point to the node after the insertion position.
Make the next pointer of the node before the insertion position point to the new node.
For a linked list without a head node, insertion at the beginning is different and must be handled separately.
When the list has no head node, insert a new node at the beginning using these steps:
Make the new node point to the first data node.
Make the head pointer point to the new node.
*/
// p is the list, elem is the element to insert, and add is the insertion position
void insertElem(Link* p, int elem, int add) {
    int i;
    Link* c = NULL;
    Link* temp = p;// Create a temporary node
    // Find the node before the insertion position
    for (i = 1; i < add; i++) {
        temp = temp->next;
        if (temp == NULL) {
            printf("Invalid insertion position\n");
            return;
        }
    }
    // Create insertion node c
    c = (Link*)malloc(sizeof(Link));
    c->elem = elem;
    // 1. Make the new node's next pointer point to the node after the insertion position
    c->next = temp->next;
    // 2. Make the previous node's next pointer point to the inserted node
    temp->next = c;
}


/*
Deleting an element from a linked list
Deleting a specified data element from a linked list means removing the node that contains that element.

For a linked list with a head node, deleting a node at the beginning, middle, or end uses the same approach:
Find the direct predecessor of the node containing the target element.
Remove the target node from the linked list.
Manually release the memory occupied by the target node.
For a linked list without a head node, deleting the first data node must be handled separately.
*/
// p is the original list, and elem is the target element to delete
int delElem(Link* p, int elem) {
    Link* del = NULL, *temp = p;
    int find = 0;
    // 1. Find the direct predecessor of the target element
    while (temp->next) {
        if (temp->next->elem == elem) {
            find = 1;
            break;
        }
        temp = temp->next;
    }
    if (find == 0) {
        return -1;// Deletion failed
    }
    else
    {
        // Mark the node to delete
        del = temp->next;
        // 2. Remove the target node from the list
        temp->next = temp->next->next;
        // 3. Free the target node
        free(del);
        return 1;
    }
}
// p is the original list, and elem is the element to find
int selectElem(Link* p, int elem) {
    int i = 1;
    // With a head node, move p to the first data node
    p = p->next;
    while (p) {
        if (p->elem == elem) {
            return i;
        }
        p = p->next;
        i++;
    }
    return -1;// Return -1 to indicate that the element was not found
}
// p is a list with a head node, oldElem is the old value, and newElem is the new value
int amendElem(Link* p, int oldElem, int newElem) {
    p = p->next;
    while (p) {
        if (p->elem == oldElem) {
            p->elem = newElem;
            return 1;
        }
        p = p->next;
    }
    return -1;
}
// Output the elements of all nodes in the linked list
void display(Link* p) {
    p = p->next;
    while (p) {
        printf("%d ", p->elem);
        p = p->next;
    }
    printf("\n");
}
// Free the linked list
void Link_free(Link* p) {
    Link* fr = NULL;
    while (p->next)
    {
        fr = p->next;
        p->next = p->next->next;
        free(fr);
    }
    free(p);
}
int main() {
    Link* p = initLink();
    printf("Initialized linked list:\n");
    display(p);
    printf("Insert element 6 at position 3:\n");
    insertElem(p, 6, 3);
    display(p);
    printf("Delete element 4:\n");
    delElem(p, 4);
    display(p);
    printf("Search for element 2:\n");
    printf("The position of element 2 is: %d\n", selectElem(p, 2));
    printf("Change element 1 to 6:\n");
    amendElem(p, 1, 6);
    display(p);
    Link_free(p);
    return 0;
}
