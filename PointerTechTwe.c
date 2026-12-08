#include <stdio.h>
#include <stdlib.h>

struct link *AppendNode(struct link *head);
void DisplayNode(struct link *head);
void DeleteMemory(struct link *head);

// Define the structure
struct link{
	int data; 				// Define the data field
	struct link *next; 			// Define the pointer field
}; 


int main()
{
	int i =0;         			// Record the number of nodes created
	char c;							
	struct link *head = NULL;		// Create the head pointer and initialize it to NULL
	printf("DO you want to append a new node(Y or N)?");
	scanf(" %c",&c);				
	while(c == 'Y' || c == 'y')
	{	// Continue adding nodes
		head = AppendNode(head);	// AppendNode returns the head pointer of the linked list
		                            // The data in the list can be accessed through the head pointer
		DisplayNode(head);			// Print the linked list using the head pointer
		
		printf("DO you want to append a new node(Y or N)?");
		scanf(" %c",&c);
		i++; 
	}
	printf("%d new nodes hava been appended!\n",i);
	DeleteMemory(head);			// Free the allocated memory
}

struct link *AppendNode(struct link *head)
{    // Declare the node creation function
	struct link *p = NULL,*pr = head;      // Create p and initialize it to NULL; use pr to assign the pointer field
	int data ;
	p = (struct link *)malloc(sizeof(struct link)) ; // Allocate memory for p because it is a newly created node
	if(p == NULL)
	{			// Exit if memory allocation fails
		printf("NO enough momery to allocate!\n");
		exit(0);
	}
	if(head == NULL)
	{ // If head is NULL, the linked list is empty
		head = p;								// Make head point to p
	}else
	{										// The list already has a head node
												// For example, this is the second call to AppendNode
	                                  // During the first call, pr = head
		while(pr->next!= NULL)
		{		// Continue until pr reaches the tail node
			pr = pr->next;	// Move pr to the next node
		}
		pr->next = p;	// Make pr point to the newly added node
	}
	printf("Input node data:");                   
	scanf("%d",&data);
	p->data = data; 			// Assign the value to p's data field
	p->next = NULL;			// The new node is at the tail, so its next pointer is NULL
	return head;			// Return the address of head
}


void DisplayNode(struct link *head)
{         	// Output function that prints the linked list
	struct link *p = head;			// Point p to the head node
	int j = 1;									// Record the position of each value
	while(p != NULL)
	{		// Continue until the tail node is reached
		printf("%5d%10d\n",j,p->data);			
		p = p->next;		// Move p to the next node
		j++;	
	}
}

void DeleteMemory(struct link *head)
{			// Memory release function
	struct link *p = head,*pr = NULL;	        // Make p point to the head node
	while(p != NULL)
	{				// Continue while p is not NULL
		pr = p;									// Save the address of the current node in pr
		p = p->next;			        // Move p to the next node
		free(pr);								// Free the memory pointed to by pr
	}
}
