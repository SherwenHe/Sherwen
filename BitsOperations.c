#include <stdio.h>
int main()
{
	int n = 0X8FA6002D;
	printf("Bitwise AND operation (&):\n"); 
    printf("%d, %d, %X\n", 9 & 5, -9 & 5, n & 0XFFFF);
    
    system("pause");
    printf("\nBitwise OR operation (|):\n"); 
    printf("%d, %d, %X\n", 9 | 5, -9 | 5, n | 0XFFFF0000);
    
    system("pause");
    printf("\nBitwise XOR operation (^):\n"); 
    printf("%d, %d, %X\n", 9 ^ 5, -9 ^ 5, n ^ 0XFFFF0000);
    
    system("pause");
    printf("\nBitwise NOT operation (~):\n"); 
    printf("%d, %d\n", ~9, ~-9 );
    
    system("pause");
    printf("\nLeft shift operation (<<):\n"); 
    printf("%d, %d\n", 9<<3, (-9)<<3 );
    
    system("pause");
    printf("\nRight shift operation (>>):\n"); 
    printf("%d, %d\n", 9>>3, (-9)>>3 );
    
    system("pause");
    printf("\nEncrypting a character using the XOR operation:\n"); 
    char plaintext = 'a';  // Plain text
    char secretkey = '!';  // Secret key
    char ciphertext = plaintext ^ secretkey;  // Cipher text
    char decodetext = ciphertext ^ secretkey;  // Character after decryption
    char buffer[9];
    printf("            char    ASCII\n");
    // itoa() converts a number to a string using the specified radix
    // Convert the character's ASCII code to binary here
    printf(" plaintext   %c     %7s\n", plaintext, itoa(plaintext, buffer, 2));
    printf(" secretkey   %c     %7s\n", secretkey, itoa(secretkey, buffer, 2));
    printf("ciphertext   %c     %7s\n", ciphertext, itoa(ciphertext, buffer, 2));
    printf("decodetext   %c     %7s\n", decodetext, itoa(decodetext, buffer, 2));
    
    return 0;
}
