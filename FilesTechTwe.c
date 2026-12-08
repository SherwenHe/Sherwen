#include <stdio.h>

int main() {
    // 1. Open the file and check immediately
    FILE *fp = fopen("code.txt", "r");
    if (fp == NULL) {
        printf("Fail to open file!\n");
        return 1; // Exit immediately if opening fails
    }

    // 2. First read: use the return value to avoid reading extra data
    printf("--- First read ---\n");
    int c; // fgetc's return value must be stored in an int
    while ((c = fgetc(fp)) != EOF) {
        putchar(c);
    }

    // 3. Check why reading ended (normal end or error)
    if (ferror(fp)) {
        printf("\nAn error occurred while reading.\n");
    }

    // 4. To read again, move the file pointer back to the beginning
    rewind(fp); 

    printf("\n--- Second read ---\n");
    // 5. Second read
    while ((c = fgetc(fp)) != EOF) {
        putchar(c);
    }

    // 6. Close the file once
    fclose(fp);
    printf("\n");
    return 0;
}
