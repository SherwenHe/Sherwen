#include <stdio.h> 
#include <stdlib.h>

struct Stu *create(int n);
void print(struct Stu *head);
struct Stu{
	int id;
	char name[50];
	struct Stu *next;
};

int main()
{
	int n;
	struct Stu *head = NULL;   // Create the head pointer
	printf("Enter the number of nodes to create:\n");
	scanf("%d",&n);
	head = create(n);
	print(head);
}

struct Stu *create(int n)
{
	struct Stu *head,*node,*end;   						// Define the head, regular, and tail nodes
	head = (struct Stu *)malloc(sizeof(struct Stu)); 	// Allocate memory for the head node
	end = head;     									// For an empty list, the head and tail have the same address
	int i;
	for(i=0;i<n;i++)
	{								// Use a for loop to add data to the linked list
		node = (struct Stu *)malloc(sizeof(struct Stu));// Allocate memory for a regular node
		scanf("%d %s",&node->id,node->name);	// Assign values to the data fields
		end->next = node;					// Make the previous node point to the current node
		end = node;     						// Move end to the current node; it will finally point to the tail node
	}
	end->next = NULL;                                   // Set the pointer field of the tail node to NULL
	return head;                                        // Return the address of the head node
}

void print(struct Stu *head)
{
	struct Stu *p = head;
	int j =1;
	p = p->next;  // Skip the head node's data field
	while(p != NULL)
	{
		printf("%d\t%d\t%s\n",j,p->id,p->name);
		p = p->next;
		j++;
	}
}
