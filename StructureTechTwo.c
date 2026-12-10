#include <stdio.h>
#include <string.h>

/****************************************************************/
struct Age
{
    int year;
    int month;
    int day;
};


/****************************************************************/

struct Student
{
    char name[20]; // Name
    struct Age birthday; // Birthday
};

/****************************************************************/
struct stu{
    char *name; // Name
    int num; // Student ID
    int age; // Age
    char group; // Group
    float score; // Score
}stus[] = {
    {"Zhou ping", 5, 18, 'C', 145.0},
    {"Zhang ping", 4, 19, 'A', 130.5},
    {"Liu fang", 1, 18, 'A', 148.5},
    {"Cheng ling", 2, 17, 'F', 139.0},
    {"Wang ming", 3, 17, 'B', 144.5}
}, *ps;

void average(struct stu *ps, int len);

/****************************************************************/
struct Test
{
   int age;
   char name[16];
   double score;
}std1;


/****************************************************************/
// Structure function
struct Test struct_fun(int age,char *name,double score)
{
   struct Test Student;
   Student.age=age;
   // Student->name=name; Error: strings cannot be assigned directly; initialize instead
   //example :char NAME[16]="hello";
   strcpy(Student.name,name);
   Student.score=score;
   return Student;
}

/****************************************************************/
void output_fun1(int age,char *name,double score)
{
   std1.age=age;
   strcpy(std1.name,name);
   std1.score=score;
   printf("output_fun1 :\n");
   printf("age=%d,name=%s,score=%.2f\n",std1.age,std1.name,std1.score);
}

// Structure function output
void output_fun2(struct Test stu)
{
   printf("output_fun2 :\n");
   printf("age=%d,name=%s,score=%.2f",stu.age,stu.name,stu.score);
}

/****************************************************************/
// Structures and the structure copy mechanism
struct MyStruct
{
	int a[10];
	int length;
};

 void change(struct MyStruct s1)// Copy mechanism for structures (including arrays inside structures)
{
	printf("change = %p\n",s1.a);
	int i; 
	for (i = 0; i < s1.length; i++)
	{
		s1.a[i] = i*3;
		printf("%d ",s1.a[i]);
	}
	printf("\n");
}

/****************************************************************/

// Test whether structure return values also use the copy mechanism
struct MyStruct testreturn()
{
	struct MyStruct s1 = { { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }, 10 };
	printf("s1.a: %p, s1.a+1: %p", s1.a, s1.a + 1);//int *
	printf("\n&s1.a: %p,  &s1.a + 1: %p", &s1.a, &s1.a + 1);//int (*)[10]
	int i; 
	for (i = 0; i < s1.length; i++)
	{
		printf("%d ",s1.a[i]);
	}
	printf("\n");	
	return s1;
}

// The colon in a structure declares a bit field. Bit fields are used when stored information only needs a few bits instead of a complete byte, saving storage and simplifying processing.
struct bit_struct
{
	int  bit1:3;	
	int  bit2:5;	
	int  bit3:7;
}data;
/* bit_struct represents a bit-field structure; bit1, bit2, and bit3 are its bit fields, and data is a variable of this structure type. The whole structure occupies 2 bytes: bit1 uses 3 bits, bit2 uses 5 bits, bit1 and bit2 share one byte, and bit3 uses 7 bits in a separate byte. */

int main()
{	
	printf("\nStructure pointer variable usage:\n\n");
    struct{
        char *name; // Name
        int num; // Student ID
        int age; // Age
        char group; // Group
        float score; // Score
    } stu1 = { "Tom", 12, 18, 'A', 136.5 }, *pstu = &stu1;
    // Read the structure member values
    printf("%s has student ID %d, age %d, belongs to group %c, and score %.1f!\n", (*pstu).name, (*pstu).num, (*pstu).age, (*pstu).group, (*pstu).score);
    printf("%s has student ID %d, age %d, belongs to group %c, and score %.1f!\n", pstu->name, pstu->num, pstu->age, pstu->group, pstu->score);
    
       
    printf("\nPress any key to continue...\n");
    getchar();

    printf("\nStructure pointer variable usage:\n\n");
    int len = sizeof(stus) / sizeof(struct stu);
    printf("Name\t\tNum\tAge\tGroup\tScore\t\n");
    for(ps=stus; ps<stus+len; ps++)
	{
        printf("%s\t%d\t%d\t%c\t%.1f\n", ps->name, ps->num, ps->age, ps->group, ps->score);
    }
       
    
    printf("\nPress any key to continue...\n");
    getchar();

    printf("\nNested structures and pointer variable usage:\n\n");
    struct Student student1; // Define structure variable student1
    struct Student *point  = NULL; // Define a pointer to a Student structure
    point = &student1; // point points to the address of student1, the address of its first member
    strcpy((*point ).name, "Zhang San"); // (*point).name is equivalent to student1.name
    (*point ).birthday.year = 1989;
    (*point ).birthday.month = 4;
    (*point ).birthday.day = 29;
    printf("Name: %s\n", (*point ).name); // (*point).name cannot be written as point
    printf("Birthday: %d-%d-%d\n", (*point).birthday.year, (*point).birthday.month, (*point).birthday.day);
    
    printf("Name: %s\n", point->name); // (*point).name cannot be written as point
    printf("Birthday: %d-%d-%d\n", point->birthday.year, point->birthday.month, point->birthday.day);
	
	
	
	printf("\nPress any key to continue...\n");
    getchar();

    printf("\nStructure variable function call usage:\n\n");
	//int len = sizeof(stus) / sizeof(struct stu);
    average(stus, len);
    
    
    printf("\nPress any key to continue...\n");
    getchar();

    printf("\nStructure variable function call usage:\n\n");
    output_fun1(15,"xiaoming",89);
	struct Test p=struct_fun(17,"xiaohong",80);
	output_fun2(p);
	
	
	printf("\nPress any key to continue...\n");
    getchar();

    printf("\nStructure variable function call usage:\n\n");
	    
    struct MyStruct s1 = { { 1, 2, 3, 4, 5, 6, 7, 8, 9,10 },10 };
    
	change(s1);
	printf("\n");
	printf("main = %p\n",s1.a);
	printf("\n");
	int i;
	for (i = 0; i < s1.length; i++)
	{
		printf("%d ",s1.a[i]);
	}
	printf("\n");
	
	
	printf("\nPress any key to continue...\n");
    getchar();

    printf("\nStructure variable function call usage:\n\n");
	struct MyStruct s2 = testreturn();
	printf("\n");
	printf("s2.a: %p, s2.a+1: %p", s2.a, s2.a + 1);//int *
	printf("\n&s2.a: %p,  &s2.a + 1: %p", &s2.a, &s2.a + 1);//int (*)[10]
	printf("\n");
	for (i = 0; i < s2.length; i++)
	{
		printf("%d ",s2.a[i]);
	}
	printf("\n");
	
	
    
	/****************************************************************/
	printf("\nPress any key to continue...\n");
    getchar();

    printf("\nBit-field structure size usage:\n\n");
    struct bs{
        unsigned a:1;
        unsigned b:3;
        unsigned c:4;
    } bit,*pbit;
    
    bit.a=1;    /* Assign a value to the bit field (must not exceed its allowed range) */
    bit.b=7;    /* Assign a value to the bit field (must not exceed its allowed range) */
    bit.c=15;   /* Assign a value to the bit field (must not exceed its allowed range) */
    printf("%d,%d,%d\n",bit.a,bit.b,bit.c);    /* Print the values of the three fields as integers */
    
    pbit=&bit;    /* Assign the address of bit to pointer pbit */
    pbit->a=0;    /* Use a pointer to reset bit field a to 0 */
    pbit->b&=3;    /* Compound bitwise operator "&=" is equivalent to pbit->b=pbit->b&3. The original value 7 AND 3 yields 3 (111&011=011, decimal 3) */
    pbit->c|=1;    /* Compound operator "|=" is equivalent to pbit->c=pbit->c|1, producing 15 */
    printf("%d,%d,%d\n",pbit->a,pbit->b,pbit->c);    /* Print the three field values through the pointer */
    
    // Assignment beyond the specified range will overflow
//	data.bit1 = 0xAA; // Compilation reveals overflow: overflow in implicit constant conversion
//	data.bit2 = 0xAA; // Compilation reveals overflow: overflow in implicit constant conversion
//	data.bit3 = 0xAA; // Compilation reveals overflow: overflow in implicit constant conversion
//	printf("sizeof(data) = %x \n data.bit1 = %x \n data.bit2 = %x \n data.bit3 = %x \n",sizeof(struct bit_struct),data.bit1,data.bit2,data.bit3); 

	printf("\nPress any key to continue...\n");
    getchar();
    printf("\nUnnamed bit-field introduction:\n\n");
//	/* Bit fields may be unnamed. They only add padding or adjust alignment and cannot be used because they have no name. */
//	struct Bitstruct{
//	    int a:1;
//	    int  :2;    /* These 2 bits cannot be used */
//	    int b:3;
//	    int c:2;
//	};
   /* An unnamed bit field with length 0 makes the next variable start at the next storage boundary (the exact boundary depends on structure alignment rules). */
	struct Bitstruct {
	    char a : 2;
	    char : 0;
	    char b : 2;
	    char c : 2;
	};
	struct Bitstruct test;
	char* ptr = (char *)&test;
    test.a = 1; // Bit field a occupies its own byte
    test.b = 1; // b and c share a byte. b starts at the next byte boundary.
    test.c = 1;
    printf("siezof(test)=%d\n",sizeof(test));
    printf("*ptr=%x ptr=%p\n", *ptr,ptr);
    printf("*ptr=%x ptr=%p\n", *(ptr+1), ptr + 1);
    
    return 0;
}

void average(struct stu *ps, int len)
{
    int i, num_140 = 0;
    float average, sum = 0;
    for(i=0; i<len; i++)
	{
        sum += (ps + i) -> score;
        
        if((ps + i)->score < 140) 
			num_140++;
    }
    printf("sum=%.2f\naverage=%.2f\nnum_140=%d\n", sum, sum/5, num_140);
}
