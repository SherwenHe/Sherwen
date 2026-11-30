/*
题目描述
为了丰富大家的娱乐活动，班导师让小南设计了一个小游戏。这个小游戏的规则是：给定n个正整数，
将其从小到大排序后选出最中间的整数x（如果n为偶数，则取中间两个整数中较小的那一个），请大家来猜测x是否是素数。
请你帮小南编写程序快速判定猜数的正确性。

说明：素数是指除了1和本身之外不能被别的数整除的数，最小的素数为2。

输入描述
多组测试数据，文件以（EOF）结束。每组数据输入包含两行：

第一行是一个正整数n(1≤n≤1000)，表示整数个数。

第二行是n个满足int数据类型范围的正整数。

输出描述
对于每组测试数据，如果排序后最中间的整数是素数，则输出Yes，否则输出No。

输入样例
5
1 2 3 4 5
6
11 4 9 23 18 2
7
98 18 23 45 67 120 235

输出样例
Yes
No
Yes

提示
数据说明：

（1）5个样例文件中的n≤500；

（2）所有样例文件中的n≤1000。
*/
#include <stdio.h>
int is_prime(int num) {
    if (num <= 1) return 0; 
    if (num == 2) return 1;
    if (num % 2 == 0) return 0;
    // Check for factors from 3 to sqrt(num), skipping even numbers
    for (int i = 3; i <= num / i; i += 2) { 
        if (num % i == 0) {
            return 0; 
        }
    }
    return 1; // Prime if no divisors found
}

int main() {
    int n;
    while (scanf("%d", &n) != EOF) { // Read the number of integers
        int arr[1000]; // Array to hold the integers
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]); // Read each integer
        }
        
        // Sort the array using Bubble Sort (O(n^2)), acceptable for n <= 1000
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }       
       
        int mid_index = (n - 1) / 2; // For odd n, this gives the middle index; for even n, it gives the lower middle index
        int mid_value = arr[mid_index];

        // Check if the middle value is prime
        if (is_prime(mid_value)) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    return 0;
}

/* //The following code may be timeout.
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int is_prime(int num) { // Check if a number is prime, which needs to be optimized for large numbers
    if (num <= 1) return 0; 
    for (int i = 2; i * i <= num; i++) { 
        if (num % i == 0) {
            return 0; 
        }
    }
    return 1; 
}

int main() {
    int n;
    while (scanf("%d", &n) != EOF) {
        int arr[1000]; 
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]); 
        }

        qsort(arr, n, sizeof(int), compare);
        
      
        int mid_index = (n - 1) / 2; 
        int mid_value = arr[mid_index];

       
        if (is_prime(mid_value)) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    return 0;
}
*/

/*
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The maximum limit for the sieve is the square root of the maximum int value (approx 46341)
#define SIEVE_LIMIT 46350

bool is_comp[SIEVE_LIMIT + 1]; // Array to mark composite numbers
int primes[5000];              // Array to store the generated prime numbers (there are 4792 primes below 46350)
int prime_count = 0;           // Counter for the number of primes found

// Euler Sieve (Linear Sieve) to generate all primes up to SIEVE_LIMIT
void euler_sieve(int n) {
    for (int i = 2; i <= n; i++) {
        if (!is_comp[i]) {
            primes[prime_count++] = i; // Store the newly found prime
        }
        // Use the found primes to mark composite numbers
        for (int j = 0; j < prime_count && (long long)i * primes[j] <= n; j++) {
            is_comp[i * primes[j]] = true; // Mark the composite number
            
            // Core logic of Euler Sieve: 
            // Ensure every composite number is marked exactly once by its SMALLEST prime factor.
            if (i % primes[j] == 0) {
                break; 
            }
        }
    }
}

// Function to check if a number is prime using the precomputed primes
bool is_prime(int num) {
    if (num <= 1) return false; // 0, 1, and negative numbers are not prime
    
    // Check divisibility only against the precomputed primes
    for (int i = 0; i < prime_count; i++) {
        int p = primes[i];
        
        // If p*p > num, we don't need to check further
        if ((long long)p * p > num) {
            break;
        }
        
        // If num is divisible by any prime, it is not prime
        if (num % p == 0) {
            return false;
        }
    }
    return true; // If no divisors are found, it is prime
}

// Comparison function for qsort
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    // Precompute the primes using Euler Sieve at program startup
    euler_sieve(SIEVE_LIMIT);
    
    int n;
    // Process multiple test cases until EOF
    while (scanf("%d", &n) != EOF) {
        int arr[1005]; // Array to store the input numbers
        
        // Read n integers
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]);
        }
        
        // Sort the array in ascending order using Quick Sort
        qsort(arr, n, sizeof(int), compare);
        
        // Find the middle index
        // For odd n, (n-1)/2 is the exact middle.
        // For even n, (n-1)/2 is the smaller of the two middle numbers.
        int mid_index = (n - 1) / 2;
        int mid_value = arr[mid_index];
        
        // Check if the middle value is prime and output the result
        if (is_prime(mid_value)) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    
    return 0;
}
*/

/*
#include <stdio.h>
#include <string.h>

// Define the maximum limit for the sieve
#define MAX_LIMIT 100000 

int is_prime_sieve[MAX_LIMIT + 1]; // Array to store the prime sieve table

// Initialize the prime sieve table using the Sieve of Eratosthenes
void init_sieve() {
    is_prime_sieve[0] = is_prime_sieve[1] = 0;
    for (int i = 2; i <= MAX_LIMIT; i++) {
        is_prime_sieve[i] = 1;
    }
    for (int p = 2; p * p <= MAX_LIMIT; p++) {
        if (is_prime_sieve[p] == 1) {
            for (int i = p * p; i <= MAX_LIMIT; i += p) {
                is_prime_sieve[i] = 0;
            }
        }
    }
}

// Wrapper function to check primality, handling edge cases outside the sieve range
int is_prime(int num) {
    if (num <= 1) return 0; // 0, 1, and negative numbers are not prime
    
    // If the number is within the sieve range, look it up directly (O(1))
    if (num <= MAX_LIMIT) {
        return is_prime_sieve[num];
    }
    
    // THE MISSING LOGIC: Fallback to trial division for numbers > MAX_LIMIT
    // We only need to check divisibility up to the square root of num
    for (int i = 2; (long long)i * i <= num; i++) {
        if (num % i == 0) {
            return 0; // Found a divisor, so it's not prime
        }
    }
    return 1; // No divisors found, so it is prime
}

// Comparison function for sorting
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    init_sieve(); // Pre-compute the prime sieve table at program startup
    
    int n;
    while (scanf("%d", &n) != EOF) {
        int arr[1005]; 
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]); 
        }
        
        // Use qsort for O(n log n) sorting to avoid TLE
        qsort(arr, n, sizeof(int), compare);
       
        int mid_index = (n - 1) / 2; 
        int mid_value = arr[mid_index];

        if (is_prime(mid_value)) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    return 0;
}
*/


/*
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int is_prime(int num) {
    if (num <= 1) return 0; 
    if (num == 2) return 1;
    if (num % 2 == 0) return 0;
    // Check for factors from 3 to sqrt(num), skipping even numbers
    for (int i = 3; i <= num / i; i += 2) { 
        if (num % i == 0) {
            return 0; 
        }
    }
    return 1; // Prime if no divisors found
}

int main() {
    int n;
    while (scanf("%d", &n) != EOF) { // Read the number of integers
        int arr[1000]; // Array to hold the integers
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]); // Read each integer
        }

        qsort(arr, n, sizeof(int), compare);  

        // Find the middle element
        int mid_index = (n - 1) / 2; // For odd n, this gives the middle index; for even n, it gives the lower middle index
        int mid_value = arr[mid_index];

        // Check if the middle value is prime
        if (is_prime(mid_value)) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    return 0;
}
*/



/*
#include <stdio.h>

// Function to check if a number is prime
int is_prime(int num) {
    if (num <= 1) return 0; // 0, 1 and negative numbers are not prime
    if (num == 2) return 1; // 2 is the only even prime
    if (num % 2 == 0) return 0; // Exclude other even numbers
    
    // Check odd factors up to sqrt(num) safely without math.h
    for (int i = 3; i <= num / i; i += 2) { 
        if (num % i == 0) return 0; 
    }
    return 1; 
}

int main() {
    int n;
    // Loop to process multiple test cases until EOF
    while (scanf("%d", &n) != EOF) { 
        
        if (n <= 0) continue; // Safety check

        int arr[1005]; // Array to store the numbers
        
        // Read n integers
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]); 
        }

        // The target position of the median (1-indexed)
        // For even n, (n+1)/2 correctly gives the smaller of the two middle positions
        int mid_pos = (n + 1) / 2; 
        int median = 0;

        // Find the median without sorting the entire array
        for (int i = 0; i < n; i++) {
            int smaller = 0;
            int equal = 0;
            
            // Count how many numbers are smaller than or equal to arr[i]
            for (int j = 0; j < n; j++) {
                if (arr[j] < arr[i]) {
                    smaller++;
                } else if (arr[j] == arr[i]) {
                    equal++;
                }
            }
            
            // The sorted position range for arr[i] is [smaller + 1, smaller + equal]
            // If the target median position falls in this range, we found it!
            if (mid_pos >= smaller + 1 && mid_pos <= smaller + equal) {
                median = arr[i];
                break; // Found the median, no need to check other numbers
            }
        }

        // Check if the median is a prime number
        if (is_prime(median)) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    return 0;
}
*/

/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100000  // Sieve limit: precompute primes up to 100,000 (uses ~100KB memory)

int primes[10000];        // Array to store found prime numbers (there are 9592 primes < 100,000)
int prime_cnt = 0;        // Counter for the number of primes found
int is_composite[MAXN + 1]; // Flag array: 0 means prime, 1 means composite

// Euler's Sieve (Linear Sieve): 
// Each composite number is marked exactly once by its smallest prime factor. Time Complexity: O(n)
void euler_sieve() {
    memset(is_composite, 0, sizeof(is_composite));
    is_composite[0] = is_composite[1] = 1; // 0 and 1 are not prime numbers
    
    for (int i = 2; i <= MAXN; i++) {
        if (!is_composite[i]) {
            primes[prime_cnt++] = i; // i is a prime, add it to the primes list
        }
        // Mark multiples of i using the primes found so far
        for (int j = 0; j < prime_cnt && (long long)i * primes[j] <= MAXN; j++) {
            is_composite[i * primes[j]] = 1;
            
            // Core logic of Euler's Sieve:
            // If i is divisible by primes[j], then primes[j] is the smallest prime factor of i.
            // We must break here to ensure each composite number is only marked by its 
            // smallest prime factor exactly once, preventing redundant operations.
            if (i % primes[j] == 0) break; 
        }
    }
}

// Hybrid prime checking function
int is_prime(int num) {
    if (num <= MAXN) {
        return !is_composite[num]; // O(1) lookup for numbers within the sieve limit
    }
    
    // Fallback to trial division for numbers exceeding the sieve limit
    if (num % 2 == 0) return 0; // Handle even numbers
    for (int i = 3; (long long)i * i <= num; i += 2) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Comparison function for qsort (ascending order)
int compare(const void *a, const void *b) {
    int x = *(int *)a, y = *(int *)b;
    // Safe subtraction to prevent integer overflow
    return (x > y) - (x < y);
}

int main() {
    // Precompute the prime table once at the very beginning
    euler_sieve(); 

    int n;
    // Process multiple test cases until End Of File (EOF)
    while (scanf("%d", &n) != EOF) {
        if (n <= 0) continue; // Defensive programming: skip invalid inputs

        int arr[1000];
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]);
        }

        // Sort the array using Quick Sort: O(n log n)
        qsort(arr, n, sizeof(int), compare);

        // Find the middle value:
        // If n is odd, it's the exact middle. If n is even, it's the smaller of the two middle values.
        int mid_value = arr[(n - 1) / 2];

        // Check if the middle value is prime and print the result
        printf("%s\n", is_prime(mid_value) ? "Yes" : "No");
    }
    
    return 0;
}
*/

/*
#include <stdio.h>

// Merge function for Merge Sort (uses pure array syntax, no pointers)
void merge(int arr[], int temp[], int left, int mid, int right) {
    int i = left;      // Pointer for the left subarray
    int j = mid + 1;   // Pointer for the right subarray
    int k = left;      // Pointer for the temporary array

    // Compare elements from both halves and put the smaller one into temp array
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    
    // Copy the remaining elements of the left half, if any
    while (i <= mid) temp[k++] = arr[i++];
    
    // Copy the remaining elements of the right half, if any
    while (j <= right) temp[k++] = arr[j++];

    // Copy the sorted elements back to the original array
    for (int i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

// Main Merge Sort function (recursive)
void mergeSort(int arr[], int temp[], int left, int right) {
    if (left < right) {
        // Find the middle point to divide the array into two halves
        int mid = left + (right - left) / 2;
        
        // Sort first and second halves recursively
        mergeSort(arr, temp, left, mid);
        mergeSort(arr, temp, mid + 1, right);
        
        // Merge the sorted halves
        merge(arr, temp, left, mid, right);
    }
}

// Function to check if a number is prime
int is_prime(int num) {
    if (num <= 1) return 0; // Handles 0, 1, and negative numbers
    if (num == 2) return 1; // 2 is the only even prime number
    if (num % 2 == 0) return 0; // Exclude other even numbers
    
    // Check for factors from 3 to sqrt(num), skipping even numbers
    for (int i = 3; i <= num / i; i += 2) { 
        if (num % i == 0) return 0; 
    }
    return 1; 
}

int main() {
    int n;
    
    // Loop to process multiple test cases until EOF (End of File)
    while (scanf("%d", &n) != EOF) { 
        
        // [Anti-pitfall 1]: Handle extreme cases where n <= 0 to prevent array out-of-bounds
        if (n <= 0) {
            printf("No\n"); // Output 'No' for empty arrays (adjust based on specific problem requirements)
            continue; 
        }

        // [Anti-pitfall 2]: Array size slightly larger than 1000 for safety
        int arr[1005]; 
        int temp[1005]; // Pre-allocate temporary array to avoid repeated creation inside functions
        
        // Read n integers into the array
        for (int i = 0; i < n; i++) {
            scanf("%d", &arr[i]); 
        }

        // Perform Merge Sort by passing the array names directly
        mergeSort(arr, temp, 0, n - 1);

        // [Anti-pitfall 3]: Find the middle index (lower middle for even n)
        // Make sure this matches the problem's definition of "middle element"
        int mid_index = (n - 1) / 2; 
        int mid_value = arr[mid_index];

        // [Anti-pitfall 4]: Check if the middle value is a prime number and print the result
        // Ensure the capitalization matches the problem's expected output exactly
        if (is_prime(mid_value)) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    return 0;
}
*/
