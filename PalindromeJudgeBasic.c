
/*
A palindrome number is an integer that reads exactly the same from left to right
and from right to left.
*/
#include <stdio.h>

int isPalindrome(int num) {
    // Negative numbers and nonzero numbers ending in 0 are not palindromes
    if (num < 0 || (num % 10 == 0 && num != 0)) {
        return 0; 
    }
    
    int original = num;
    int reversed = 0;
    
    // Reverse the number one digit at a time
    while (num > 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    
    // Check whether the reversed number equals the original number
    return original == reversed;
}

int main() {
    int testNum = 12321;
    if (isPalindrome(testNum)) {
        printf("%d is a palindrome\n", testNum);
    } else {
        printf("%d is not a palindrome\n", testNum);
    }
    return 0;
}
