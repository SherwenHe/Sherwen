// Understanding the FILE structure and the buffer
 
#include<stdio.h>
#include<stdlib.h>
 
// Key point: file structure
//struct _iobuf {
//    char *_ptr;  ------ Pointer to the current buffer content
//    int   _cnt;  ------ Number of characters remaining in the buffer
//    char *_base; ------ Starting address of the buffer
//    int   _flag;  ------ State of the file stream: error or end
//    int   _file; ----- File descriptor
//    int   _charbuf;  ----- Double-byte buffer, holding 2 bytes
//    int   _bufsiz;  ----- Buffer size
//    char *_tmpfname;  ----- Temporary filename
//};
//typedef struct _iobuf FILE;
 
void main(){
    // stdin is the file pointer for the keyboard
    char ch;
    printf("Valid data in the buffer: %d\n", stdin->_cnt);
    printf("Pointer to the buffer: %x\n", stdin->_ptr);
    printf("Starting address of the buffer: %x\n", stdin->_base);
    printf("Buffer size: %d\n", stdin->_bufsiz);
    printf("File descriptor: %d\n", stdin->_file);
    printf("------------\n");
    ch = getchar();
    printf("Character currently read: %c\n", ch);
    printf("Valid data in the buffer: %d\n", stdin->_cnt);
    printf("Pointer to the buffer: %x\n", stdin->_ptr);
    printf("Starting address of the buffer: %x\n", stdin->_base);
    printf("Buffer size: %d\n", stdin->_bufsiz);
    printf("File descriptor: %d\n", stdin->_file);
    // Enter 123456 on the keyboard
    // Output:
    // Character currently read: 1
    // Note: getchar() reads only one character and moves the buffer content pointer forward by one byte (because ch is a char; for int, it would move 4 bytes).
    // Valid data in the buffer: 6
    // Note: The buffer actually contains 7 characters (1, 2, 3, 4, 5, 6, and the newline).
    // After the buffer content pointer moves forward one byte, 6 valid characters remain.
    // Pointer to the buffer: f56c701
    // Note: Because ch is a char, the buffer content pointer moves forward by one byte.
    // Starting address of the buffer: f56c700
    // Buffer size: 4096
    // File descriptor: 0
    printf("------------\n");
    ch = getchar();
    printf("Character currently read: %c\n", ch);
    printf("Valid data in the buffer: %d\n", stdin->_cnt);
    printf("Pointer to the buffer: %x\n", stdin->_ptr);
    printf("Starting address of the buffer: %x\n", stdin->_base);
    printf("Buffer size: %d\n", stdin->_bufsiz);
    printf("File descriptor: %d\n", stdin->_file);
 
    printf("------------\n");
    fflush(stdin);
    // The fflush() function clears the valid data and resets the pointer to the starting address.
    // Additional information:
    // Function name: fflush
    // Purpose: Clear the read/write buffer and immediately physically write data from the output buffer.
    // Header: stdio.h
    // Prototype: int fflush(FILE *stream)
// fflush() is equivalent to stdin->_cnt = 0; stdin->_ptr = stdin->_base;
    /*stdin->_cnt = 0;
    stdin->_ptr = stdin->_base;*/
 
    //rewind(stdin);
    // Function name: rewind()
    // Purpose: Reset a stream's internal position pointer to the beginning of a stream (data stream or file).
    // Note: This resets the internal position pointer, not the file pointer. The position pointer moves as the file is read or written. The file pointer points to the entire file and does not change unless reassigned.
    // rewind is equivalent to (void)fseek(stream, 0L, SEEK_SET); [1]
    // Usage: void rewind(FILE *stream);
    // Header: stdio.h
 
    // rewind() is more complex than fflush(). rewind() operates on the file pointer and internal position pointer, while fflush() mainly operates on the internal position pointer.
 
    printf("Character currently read: %c\n", ch);
    printf("Valid data in the buffer: %d\n", stdin->_cnt);
    printf("Pointer to the buffer: %x\n", stdin->_ptr);
    printf("Starting address of the buffer: %x\n", stdin->_base);
    printf("Buffer size: %d\n", stdin->_bufsiz);
    printf("File descriptor: %d\n", stdin->_file);
    // Output:
    // Character currently read: 2
    // Note: ch is a variable with an actual memory address. Only stdin's buffer is cleared, so ch remains unchanged.
    // Valid data in the buffer: 0
    // Pointer to the buffer: f56c700
    // Starting address of the buffer: f56c700
    // Buffer size: 4096
    // File descriptor: 0
 
    system("pause");
}
