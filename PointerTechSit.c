#include <stdio.h>
#include <stdlib.h>

typedef struct Link{
    int  elem;
    struct Link *next;
}link;
link * initLink();
// Function for inserting into the linked list: p is the list, elem is the node's data, and add is the insertion position
link * insertElem(link * p,int elem,int add);
// Function for deleting a node: p is the list, and add is the position of the node to delete
link * delElem(link * p,int add);
void display(link *p);
int main() {
    // Initialize the linked list with (1, 2, 3, 4)
    printf("Initialized linked list:\n");
    link *p=initLink();
    display(p);
   
    printf("Insert element 5 at position 4:\n");
    p=insertElem(p, 5, 4);
    display(p);
   
    printf("Delete element 3:\n");
    p=delElem(p, 3);
    display(p);
    return 0;
}
link * initLink(){
    link * p=(link*)malloc(sizeof(link));// Create a head node
    link * temp=p;// Declare a pointer to the head node for traversing the list
    // Generate the linked list
    int i;
    for (i=1; i<5; i++) {
        link *a=(link*)malloc(sizeof(link));
        a->elem=i;
        a->next=NULL;
        temp->next=a;
        temp=temp->next;
    }
    return p;
}
link * insertElem(link * p,int elem,int add){
    link * temp=p;// Create temporary node temp
    // First find the node before the insertion position
    int i;
    for (i=1; i<add; i++) {
        if (temp==NULL) {
            printf("Invalid insertion position\n");
            return p;
        }
        temp=temp->next;
    }
    // Create the node c to be inserted
    link * c=(link*)malloc(sizeof(link));
    c->elem=elem;
    // Insert the node into the linked list
    c->next=temp->next;
    temp->next=c;
    return  p;
}
link * delElem(link * p,int add){
    link * temp=p;
    // Traverse to the node before the node to be deleted
    int i;
    for (i=1; i<add; i++) {
        temp=temp->next;
    }
    link * del=temp->next;// Save a pointer to the node being deleted
    temp->next=temp->next->next;// Delete a node by changing the pointer field of the previous node
    free(del);// Manually free the node to prevent memory leaks
    return p;
}
void display(link *p){
    link* temp=p;// Reset temp to point to the head node
    // Continue printing while temp->next is not NULL
    while (temp->next) {
        temp=temp->next;
        printf("%d",temp->elem);
    }
    printf("\n");
}
