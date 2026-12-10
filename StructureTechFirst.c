#include <stdio.h>
#include <string.h>

/****************************************************************/
// 1. Structure type definition and structure variable definition
struct STU
{
    char name[20];
    int age;
    char sex;
    char num[20];
};
/****************************************************************/

// 2. Global structure array initialization
struct {
    char *name;  // Name pointer
    int num;     // Student number
    int age;     // Age
    char group;  // Group identifier
    float score; // Score
} class[] = {
    {"Li ping", 5, 18, 'C', 145.0},
    {"Zhang ping", 4, 19, 'A', 130.5},
    {"He fang", 1, 18, 'A', 148.5},
    {"Cheng ling", 2, 17, 'F', 139.0},
    {"Wang ming", 3, 17, 'B', 144.5}
};

/****************************************************************/
// Function declaration: Find and output the student with the largest student number
void OutputSTU(struct STU stu[5]);
/****************************************************************/

int main(void)
{
    printf("\n--- Structure type definition and variable definition ---\n");
    
    // Define a local anonymous structure variable
    struct {
        char *name;
        int num;
        int age;
        char group;
        float score;
    } stu1;
    
    printf("\nPress any key to continue...\n");
    getchar();
    
    printf("\n--- Structure variable initialization ---\n");
    // Assign values to structure members one by one
    stu1.name = "Tom";
    stu1.num = 12;
    stu1.age = 18;
    stu1.group = 'A';
    stu1.score = 136.5;    
    
    printf("\nPress any key to continue...\n");
    getchar();
    
    printf("\n--- Structure variable usage (Accessing members) ---\n");
    // Read and print structure members
    printf("%s's student number is %d, age is %d, group is %c, and this year's score is %.1f!\n", 
           stu1.name, stu1.num, stu1.age, stu1.group, stu1.score);
    
    printf("\nPress any key to continue...\n");
    getchar();
    
    printf("\n--- Structure array traversal and statistics ---\n");
    int i, num_140 = 0;
    float sum = 0;
    
    // Iterate through the global structure array
    for(i = 0; i < 5; i++)
    {
        sum += class[i].score;
        if(class[i].score < 140) 
            num_140++;
    }
    printf("Total sum = %.2f\nAverage = %.2f\nNumber of students with score < 140 = %d\n", 
           sum, sum / 5, num_140);
    
    printf("\nPress any key to continue...\n");
    getchar();
    
    printf("\n--- Structure array formatted input/initialization ---\n");
    // Initialize an array of struct STU
    struct STU stu[5] = {
        {"Xiaohong", 22, 'F', "Z1207031"},
        {"Xiaoming", 21, 'M', "Z1207035"},
        {"Xiaoqi", 23, 'F', "Z1207022"},
        {"Xiaoxin", 20, 'F', "Z1207015"},
        {"Xiaotian", 19, 'M', "Z1207024"}
    };
    
    // Call function to find the student with the max student number
    OutputSTU(stu);
    
    return 0;
}

/****************************************************************/
// Function definition: Find the student with the lexicographically largest 'num'
void OutputSTU(struct STU stu[5])
{
    struct STU stumax = stu[0]; // Assume the first one is the max initially
    int j;
    
    for (j = 1; j < 5; ++j)
    {
        // Use strcmp to compare student numbers (strings)
        if (strcmp(stumax.num, stu[j].num) < 0)  
        {
            stumax = stu[j]; // Update stumax if a larger number is found
        }
    }
    
    printf("Student name: %s, student age: %d, student gender: %c, student number: %s\n", 
           stumax.name, stumax.age, stumax.sex, stumax.num);
}
