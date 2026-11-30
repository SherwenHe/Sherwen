#include <stdio.h>

/**
 * Checks whether the given integer is a palindrome.
 * This solution reverses only the second half of the number.
 * 
 * @param x The integer to check.
 * @return 1 if x is a palindrome, 0 otherwise.
 */
int isPalindrome(int x) {
    // Negative numbers and numbers ending with 0 (except 0 itself) are not palindromes.
    if (x < 0 || (x % 10 == 0 && x != 0)) {
        return 0;
    }

    // Single digit numbers (0-9) are always palindromes.
    if (x < 10) {
        return 1;
    }

    int reversedHalf = 0;

    // Revert the second half of the number.
    // Stop when reversedHalf is greater than or equal to the remaining first half (x).
    while (x > reversedHalf) {
        reversedHalf = reversedHalf * 10 + x % 10;
        x /= 10;
    }

    // When the length is an odd number, we can get the middle digit by reversedHalf / 10.
    // For example, when the input is 12321, at the end of the loop x = 12, reversedHalf = 123.
    // So we remove the middle digit 3 by dividing reversedHalf by 10.
    return x == reversedHalf || x == reversedHalf / 10;
}

int main() {
    int testNums[] = {121, -121, 10, 12321, 1221, 0, 101};
    int size = sizeof(testNums) / sizeof(testNums[0]);

    printf("--- Palindrome Number Check (Optimized) ---\n");
    for (int i = 0; i < size; i++) {
        if (isPalindrome(testNums[i])) {
            printf("%-6d is a Palindrome.\n", testNums[i]);
        } else {
            printf("%-6d is NOT a Palindrome.\n", testNums[i]);
        }
    }

    return 0;
}
