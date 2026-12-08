#include <stdio.h> 
#include <stdlib.h>

struct Stu{
	int id;
	char name[50];
	struct Stu *next;
};

struct Stu *create(int n);
void print(struct Stu *head);
void deleteNode(struct Stu *head,int n);
void insertNode(struct Stu *head,int n);
void change(struct Stu *head,int n);

int main()
{
	int n,j,in,cn;
	char c;
	struct Stu *head = NULL;   // Create the head pointer
	printf("Enter the number of nodes to create:\n");
	scanf("%d",&n);
	head = create(n);
	print(head);
	
	while(1)
	{
		printf("Select an operation:\n");
		printf("1. Insert node\n2. Delete node\n3. Modify node\n4. Exit program\n");
		scanf(" %c",&c);
		if(c =='1')
		{
			printf("Enter the position to insert the node:\n");
			scanf("%d",&in);
			insertNode(head,in);
			print(head); 
		}else if(c == '2')
		{
			printf("Enter the node to delete:\n");
			scanf("%d",&j);
			deleteNode(head,j);
			print(head);
		}else if(c =='3')
		{
			printf("Enter the node to modify:\n");
			scanf("%d",&cn);
			change(head,cn);
			print(head); 
		}else if(c =='4')
		{
			exit(0);
		} 		
 	} 
}

struct Stu *create(int n)
{
	struct Stu *head,*node,*end;   						// Define the head, regular, and tail nodes
	head = (struct Stu *)malloc(sizeof(struct Stu)); 	// Allocate memory for the head node
	//head->id = n;										// Store the linked-list length in the head node's data field
	end = head;        									// For an empty list, the head and tail have the same address
	int i;
	for(i=0;i<n;i++)
	{								// Use a for loop to add data to the linked list
		node = (struct Stu *)malloc(sizeof(struct Stu));// Allocate memory for a regular node
		scanf("%d %s",&node->id,node->name);			// Assign values to the data fields
		end->next = node;								// Make the previous node point to the current node
		end = node;     								// end points to the current node and finally to the tail node
	}
	end->next = NULL;                                   // Set the pointer field of the tail node to NULL
	return head;                                        // Return the address of the head node
}


void print(struct Stu *head)
{
	struct Stu *p = head;
	int j =1;
	p = p->next;  // Skip the head node's data
	while(p != NULL)
	{
		printf("%d\t%d\t%s\n",j,p->id,p->name);
		p = p->next;
		j++;
	}
}


void deleteNode(struct Stu *head,int n)
{         // Delete the node at position n
	struct  Stu *p = head,*pr = head;
	int i =0;
	while(i<n&&p!=NULL)
	{       // Reach the specified node: p points to it and pr points to the previous node
		pr = p;
		p = p->next;
		i++;
	}
	if(p!=NULL)
	{
		pr->next = p->next;
		free(p);
	} else
	{
		printf("Node does not exist!\n"); 
	}
} 


void insertNode(struct Stu *head,int n)
{    // Insert a node
	struct Stu *p = head,*pr;
	pr = (struct Stu*)malloc(sizeof(struct Stu));  // Make pr point to memory allocated for a new node
	printf("Input data:\n");
	scanf("%d %s",&pr->id,pr->name);
	int i = 0;
    // For insertion after the tail node, add a new node and set the tail's pointer to the new node
    while(i<n&&p!=NULL)
	{  // Move p to the position where the node should be inserted
    	p = p->next;
		i++;
	}
	if(p!=NULL)
	{ // If p has not passed the end
		pr->next = p->next; // Point the new node to the node after the insertion position
		p->next = pr;       // Make the inserted position point to the new node
	}else
	{
		printf("Node does not exist!\n");
	}
}


void change(struct Stu *head,int n)
{
	struct Stu *p = head;
	int i = 0;
	while(i<n && p!=NULL)
	{      // Move p to the node that needs modification
		p = p->next;
		i++;
	}
	if(p != NULL)
	{             
		printf("Enter the modified value:\n");
		scanf("%d %s",&p->id,p->name);	
	}
	else
	{
		printf("Node does not exist!\n");
	} 	 
} 
