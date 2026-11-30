#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// ================== Prime Preprocessing Area ==================
#define MAX_LIMIT 100005  // Upper limit for the sieve, adjust based on the maximum possible prime needed
int primeList[MAX_LIMIT]; // Array to store the generated prime numbers
int primeCount = 0;       // Record the number of primes found
int isPrimeArr[MAX_LIMIT];// Marker array: 0 means prime, 1 means composite

// Sieve of Eratosthenes: Executed once at program startup
void initPrimes() {
    memset(isPrimeArr, 0, sizeof(isPrimeArr));
    isPrimeArr[0] = isPrimeArr[1] = 1; // 0 and 1 are not primes
    
    for (int i = 2; i < MAX_LIMIT; ++i) {
        if (!isPrimeArr[i]) { // If i is a prime
            primeList[primeCount++] = i; // Add to the prime list
            
            // Mark multiples of i as composite (start from i*i to prevent overflow and improve efficiency)
            if ((long long)i * i < MAX_LIMIT) {
                for (int j = i * i; j < MAX_LIMIT; j += i) {
                    isPrimeArr[j] = 1;
                }
            }
        }
    }
}

// Optimized function to get k primes: Direct lookup, O(1) complexity
void getPrimes(int k, int *res) {
    for (int i = 0; i < k; ++i) {
        res[i] = primeList[i]; // Read directly from the preprocessed table
    }
}
// =============================================================

// Check whether a number is prime (using the precomputed array for O(1) lookup)
int isPrime(int n) {
    if (n < 2 || n >= MAX_LIMIT) return 0; // Fallback for out-of-bounds
    return !isPrimeArr[n];
}

// Check whether a number is a palindrome
int isPalindrome(int n) {
    int original = n, reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return original == reversed;
}

// Calculate the greatest common divisor
int gcd(int a, int b) {
    while (b) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

// Comparison function: ascending order
int cmpAsc(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

// Comparison function: descending order
int cmpDesc(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

// Generate the first k triangular numbers
void getTriangleNumbers(int k, int *res) {
    for (int i = 0; i < k; ++i) {
        res[i] = (i + 1) * (i + 2) / 2;
    }
}

// Generate the first k decimal palindromes not less than 10
void getPalindromes(int k, int *res) {
    int count = 0, num = 10;
    while (count < k) {
        if (isPalindrome(num)) res[count++] = num;
        num++;
    }
}

// Generate the first k positive integers that are products of two distinct odd primes
void getOddPrimeProducts(int k, int *res) {
    int count = 0, num = 1;
    while (count < k) {
        num++;
        int found = 0;
        for (int p = 3; p * p < num && !found; p += 2) {
            if (isPrime(p) && num % p == 0) {
                int q = num / p;
                if (q > p && isPrime(q)) {
                    found = 1;
                }
            }
        }
        if (found) res[count++] = num;
    }
}

int main() {
    // [Key Modification] Execute prime preprocessing immediately at the start of main
    initPrimes(); 

    int p, m, n;
    int firstCase = 1; // Controls blank-line output between multiple test cases

    while (scanf("%d %d %d", &p, &m, &n) != EOF) {
        int A[105], B[105];
        for (int i = 0; i < m; ++i) scanf("%d", &A[i]);
        for (int i = 0; i < n; ++i) scanf("%d", &B[i]);

        // 1. Find intersection C
        int C[105], real_k = 0; // Introduce real_k to record the actual number of intersection elements
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (A[i] == B[j]) {
                    C[real_k++] = A[i];
                    break;
                }
            }
        }

        int k = real_k; // Keep k for subsequent logic
        int g = 1;
        
        if (k == 0) {
            k = 1; // Satisfy the needs of subsequent sequence construction
            g = 1;
        } else {
            qsort(C, k, sizeof(int), cmpAsc); // [Modification] Sort only when there are actual elements
            g = C[0];
            for (int i = 1; i < k; ++i) g = gcd(g, C[i]);
        }

        // 2. Find A-C and B-C
        int Ac[105], Ac_count = 0;
        int Bc[105], Bc_count = 0;
        
        // [Modification] Must use real_k here to avoid reading uninitialized C[0]
        for (int i = 0; i < m; ++i) {
            int found = 0;
            for (int j = 0; j < real_k; ++j) if (A[i] == C[j]) { found = 1; break; }
            if (!found) Ac[Ac_count++] = A[i];
        }
        for (int i = 0; i < n; ++i) {
            int found = 0;
            for (int j = 0; j < real_k; ++j) if (B[i] == C[j]) { found = 1; break; }
            if (!found) Bc[Bc_count++] = B[i];
        }

        // 3. Construct the four sequence classes
        int seq1[205], seq2[205], seq3[205], seq4[205];
        int s1 = 0, s2 = 0, s3 = 0, s4 = 0;

        // Class I
        for (int i = 0; i < Ac_count; ++i) if (gcd(Ac[i], g) == 1) seq1[s1++] = Ac[i];
        if (s1 == 0) {
            getPrimes(k, seq1);
            s1 = k;
        } else {
            qsort(seq1, s1, sizeof(int), cmpAsc);
        }

        // Class II
        for (int i = 0; i < Ac_count; ++i) if (gcd(Ac[i], g) != 1) seq2[s2++] = Ac[i];
        if (s2 == 0) {
            getTriangleNumbers(k, seq2);
            s2 = k;
        } else {
            qsort(seq2, s2, sizeof(int), cmpDesc);
        }

        // Class III
        for (int i = 0; i < Bc_count; ++i) if (isPrime(Bc[i])) seq3[s3++] = Bc[i];
        if (s3 == 0) {
            getPalindromes(k, seq3);
            s3 = k;
        } else {
            qsort(seq3, s3, sizeof(int), cmpAsc);
        }

        // Class IV
        for (int i = 0; i < Bc_count; ++i) if (!isPrime(Bc[i])) seq4[s4++] = Bc[i];
        if (s4 == 0) {
            getOddPrimeProducts(k, seq4);
            s4 = k;
        } else {
            qsort(seq4, s4, sizeof(int), cmpDesc);
        }

        // 4. Merge alternately
        int merged[1005];
        int s = 0;
        int i1 = 0, i2 = 0, i3 = 0, i4 = 0;
        while (i1 < s1 || i2 < s2 || i3 < s3 || i4 < s4) {
            if (i1 < s1) merged[s++] = seq1[i1++];
            if (i2 < s2) merged[s++] = seq2[i2++];
            if (i3 < s3) merged[s++] = seq3[i3++];
            if (i4 < s4) merged[s++] = seq4[i4++];
        }

        // 5. Determine h and the h x h matrix
        int h = (int)ceil(sqrt((double)s));
        int tempMerged[1005];
        memcpy(tempMerged, merged, s * sizeof(int));
        while (s < h * h) tempMerged[s++] = 0;

        // 6. Filling method
        int finalMatrix[105][105];
        memset(finalMatrix, 0, sizeof(finalMatrix));

        if (p == 1) {
            // Method 1: Fill directly in two-dimensional array order
            for (int i = 0; i < h; ++i) {
                for (int j = 0; j < h; ++j) {
                    finalMatrix[i][j] = tempMerged[i * h + j];
                }
            }
        } else {
            // Method 2: Fill diagonally in alternating directions
            int idx = 0;
            for (int sum = 0; sum <= 2 * h - 2; ++sum) {
                if (sum % 2 == 0) {
                    // Even diagonal: row index from largest to smallest
                    for (int i = (sum < h - 1) ? sum : h - 1; i >= ((sum - h + 1 > 0) ? sum - h + 1 : 0); --i) {
                        int j = sum - i;
                        finalMatrix[i][j] = tempMerged[idx++];
                    }
                } else {
                    // Odd diagonal: row index from smallest to largest
                    for (int i = (sum - h + 1 > 0) ? sum - h + 1 : 0; i <= ((sum < h - 1) ? sum : h - 1); ++i) {
                        int j = sum - i;
                        finalMatrix[i][j] = tempMerged[idx++];
                    }
                }
            }
        }

        // 7. Process rows: find the greatest common divisor and rotate right
        for (int i = 0; i < h; ++i) {
            int row[105];
            for (int j = 0; j < h; ++j) row[j] = finalMatrix[i][j];

            int d = 0;
            for (int j = 0; j < h; ++j) {
                if (row[j] != 0) d = gcd(d, row[j]);
            }

            // Rotate right by d positions
            int shift = d % h; // Calculate effective shift to avoid unnecessary full rotations
            if (shift != 0) {
                int temp[105];
                for (int j = 0; j < h; ++j) {
                    temp[(j + shift) % h] = row[j];
                }
                for (int j = 0; j < h; ++j) row[j] = temp[j];
            }

            for (int j = 0; j < h; ++j) finalMatrix[i][j] = row[j];
        }

        // 8. Output the results
        if (!firstCase) printf("\n");
        firstCase = 0;

        int colSums[105] = {0};
        for (int j = 0; j < h; ++j) {
            for (int i = 0; i < h; ++i) {
                colSums[j] += finalMatrix[i][j];
            }
        }

        int maxColSum = -1, maxColIdx = 0;
        for (int j = 0; j < h; ++j) {
            if (colSums[j] > maxColSum) {
                maxColSum = colSums[j];
                maxColIdx = j + 1; // Column numbers start at 1
            }
        }

        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < h; ++j) {
                printf("%5d", finalMatrix[i][j]);
            }
            printf("\n");
        }
        printf("%d %d\n", maxColIdx, maxColSum);
    }

    return 0;
}


/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// ================== Prime Preprocessing Area ==================
#define MAX_LIMIT 100005  // Upper limit for the sieve, adjust based on the maximum possible prime needed
int primeList[MAX_LIMIT]; // Array to store the generated prime numbers
int primeCount = 0;       // Record the number of primes found
int isPrimeArr[MAX_LIMIT];// Marker array: 0 means prime, 1 means composite

// Sieve of Eratosthenes: Executed once at program startup
void initPrimes() {
    memset(isPrimeArr, 0, sizeof(isPrimeArr));
    isPrimeArr[0] = isPrimeArr[1] = 1; // 0 and 1 are not primes
    
    for (int i = 2; i < MAX_LIMIT; ++i) {
        if (!isPrimeArr[i]) { // If i is a prime
            primeList[primeCount++] = i; // Add to the prime list
            
            // Mark multiples of i as composite (start from i*i to prevent overflow and improve efficiency)
            if ((long long)i * i < MAX_LIMIT) {
                for (int j = i * i; j < MAX_LIMIT; j += i) {
                    isPrimeArr[j] = 1;
                }
            }
        }
    }
}

// Optimized function to get k primes: Direct lookup, O(1) complexity
void getPrimes(int k, int *res) {
    for (int i = 0; i < k; ++i) {
        res[i] = primeList[i]; // Read directly from the preprocessed table
    }
}
// =============================================================

// ================== Triangular Numbers Preprocessing Area ==================
#define MAX_TRI 1005       // Maximum number of triangular numbers needed (adjust if k can be larger)
int triangleList[MAX_TRI]; // Array to store the generated triangular numbers

// Precompute triangular numbers: Executed once at program startup
void initTriangleNumbers() {
    for (int i = 0; i < MAX_TRI; ++i) {
        // Formula for the (i+1)-th triangular number: (n * (n + 1)) / 2
        triangleList[i] = (i + 1) * (i + 2) / 2; 
    }
}

// Optimized function to get k triangular numbers: Direct lookup, O(1) complexity
void getTriangleNumbers(int k, int *res) {
    for (int i = 0; i < k; ++i) {
        res[i] = triangleList[i]; // Read directly from the preprocessed table
    }
}
// ===========================================================================

// Check whether a number is prime (using the precomputed array for O(1) lookup)
int isPrime(int n) {
    if (n < 2 || n >= MAX_LIMIT) return 0; // Fallback for out-of-bounds
    return !isPrimeArr[n];
}

// Check whether a number is a palindrome
int isPalindrome(int n) {
    int original = n, reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return original == reversed;
}

// Calculate the greatest common divisor
int gcd(int a, int b) {
    while (b) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

// Comparison function: ascending order
int cmpAsc(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

// Comparison function: descending order
int cmpDesc(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

// Generate the first k decimal palindromes not less than 10
void getPalindromes(int k, int *res) {
    int count = 0, num = 10;
    while (count < k) {
        if (isPalindrome(num)) res[count++] = num;
        num++;
    }
}

// Generate the first k positive integers that are products of two distinct odd primes
void getOddPrimeProducts(int k, int *res) {
    int count = 0, num = 1;
    while (count < k) {
        num++;
        int found = 0;
        for (int p = 3; p * p < num && !found; p += 2) {
            if (isPrime(p) && num % p == 0) {
                int q = num / p;
                if (q > p && isPrime(q)) {
                    found = 1;
                }
            }
        }
        if (found) res[count++] = num;
    }
}

int main() {
    // [Key Modification] Execute preprocessing immediately at the start of main
    initPrimes(); 
    initTriangleNumbers();

    int p, m, n;
    int firstCase = 1; // Controls blank-line output between multiple test cases

    while (scanf("%d %d %d", &p, &m, &n) != EOF) {
        int A[105], B[105];
        for (int i = 0; i < m; ++i) scanf("%d", &A[i]);
        for (int i = 0; i < n; ++i) scanf("%d", &B[i]);

        // 1. Find intersection C
        int C[105], real_k = 0; // Introduce real_k to record the actual number of intersection elements
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (A[i] == B[j]) {
                    C[real_k++] = A[i];
                    break;
                }
            }
        }

        int k = real_k; // Keep k for subsequent logic
        int g = 1;
        
        if (k == 0) {
            k = 1; // Satisfy the needs of subsequent sequence construction
            g = 1;
        } else {
            qsort(C, k, sizeof(int), cmpAsc); // Sort only when there are actual elements
            g = C[0];
            for (int i = 1; i < k; ++i) g = gcd(g, C[i]);
        }

        // 2. Find A-C and B-C
        int Ac[105], Ac_count = 0;
        int Bc[105], Bc_count = 0;
        
        // Must use real_k here to avoid reading uninitialized C[0]
        for (int i = 0; i < m; ++i) {
            int found = 0;
            for (int j = 0; j < real_k; ++j) if (A[i] == C[j]) { found = 1; break; }
            if (!found) Ac[Ac_count++] = A[i];
        }
        for (int i = 0; i < n; ++i) {
            int found = 0;
            for (int j = 0; j < real_k; ++j) if (B[i] == C[j]) { found = 1; break; }
            if (!found) Bc[Bc_count++] = B[i];
        }

        // 3. Construct the four sequence classes
        int seq1[205], seq2[205], seq3[205], seq4[205];
        int s1 = 0, s2 = 0, s3 = 0, s4 = 0;

        // Class I
        for (int i = 0; i < Ac_count; ++i) if (gcd(Ac[i], g) == 1) seq1[s1++] = Ac[i];
        if (s1 == 0) {
            getPrimes(k, seq1);
            s1 = k;
        } else {
            qsort(seq1, s1, sizeof(int), cmpAsc);
        }

        // Class II
        for (int i = 0; i < Ac_count; ++i) if (gcd(Ac[i], g) != 1) seq2[s2++] = Ac[i];
        if (s2 == 0) {
            getTriangleNumbers(k, seq2);
            s2 = k;
        } else {
            qsort(seq2, s2, sizeof(int), cmpDesc);
        }

        // Class III
        for (int i = 0; i < Bc_count; ++i) if (isPrime(Bc[i])) seq3[s3++] = Bc[i];
        if (s3 == 0) {
            getPalindromes(k, seq3);
            s3 = k;
        } else {
            qsort(seq3, s3, sizeof(int), cmpAsc);
        }

        // Class IV
        for (int i = 0; i < Bc_count; ++i) if (!isPrime(Bc[i])) seq4[s4++] = Bc[i];
        if (s4 == 0) {
            getOddPrimeProducts(k, seq4);
            s4 = k;
        } else {
            qsort(seq4, s4, sizeof(int), cmpDesc);
        }

        // 4. Merge alternately
        int merged[1005];
        int s = 0;
        int i1 = 0, i2 = 0, i3 = 0, i4 = 0;
        while (i1 < s1 || i2 < s2 || i3 < s3 || i4 < s4) {
            if (i1 < s1) merged[s++] = seq1[i1++];
            if (i2 < s2) merged[s++] = seq2[i2++];
            if (i3 < s3) merged[s++] = seq3[i3++];
            if (i4 < s4) merged[s++] = seq4[i4++];
        }

        // 5. Determine h and the h x h matrix
        int h = (int)ceil(sqrt((double)s));
        int tempMerged[1005];
        memcpy(tempMerged, merged, s * sizeof(int));
        while (s < h * h) tempMerged[s++] = 0;

        // 6. Filling method
        int finalMatrix[105][105];
        memset(finalMatrix, 0, sizeof(finalMatrix));

        if (p == 1) {
            // Method 1: Fill directly in two-dimensional array order
            for (int i = 0; i < h; ++i) {
                for (int j = 0; j < h; ++j) {
                    finalMatrix[i][j] = tempMerged[i * h + j];
                }
            }
        } else {
            // Method 2: Fill diagonally in alternating directions
            int idx = 0;
            for (int sum = 0; sum <= 2 * h - 2; ++sum) {
                if (sum % 2 == 0) {
                    // Even diagonal: row index from largest to smallest
                    for (int i = (sum < h - 1) ? sum : h - 1; i >= ((sum - h + 1 > 0) ? sum - h + 1 : 0); --i) {
                        int j = sum - i;
                        finalMatrix[i][j] = tempMerged[idx++];
                    }
                } else {
                    // Odd diagonal: row index from smallest to largest
                    for (int i = (sum - h + 1 > 0) ? sum - h + 1 : 0; i <= ((sum < h - 1) ? sum : h - 1); ++i) {
                        int j = sum - i;
                        finalMatrix[i][j] = tempMerged[idx++];
                    }
                }
            }
        }

        // 7. Process rows: find the greatest common divisor and rotate right
        for (int i = 0; i < h; ++i) {
            int row[105];
            for (int j = 0; j < h; ++j) row[j] = finalMatrix[i][j];

            int d = 0;
            for (int j = 0; j < h; ++j) {
                if (row[j] != 0) d = gcd(d, row[j]);
            }

            // Rotate right by d positions
            int shift = d % h;
            if (shift != 0) {
                int temp[105];
                for (int j = 0; j < h; ++j) {
                    temp[(j + shift) % h] = row[j];
                }
                for (int j = 0; j < h; ++j) row[j] = temp[j];
            }

            for (int j = 0; j < h; ++j) finalMatrix[i][j] = row[j];
        }

        // 8. Output the results
        if (!firstCase) printf("\n");
        firstCase = 0;

        int colSums[105] = {0};
        for (int j = 0; j < h; ++j) {
            for (int i = 0; i < h; ++i) {
                colSums[j] += finalMatrix[i][j];
            }
        }

        int maxColSum = -1, maxColIdx = 0;
        for (int j = 0; j < h; ++j) {
            if (colSums[j] > maxColSum) {
                maxColSum = colSums[j];
                maxColIdx = j + 1; // Column numbers start at 1
            }
        }

        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < h; ++j) {
                printf("%5d", finalMatrix[i][j]);
            }
            printf("\n");
        }
        printf("%d %d\n", maxColIdx, maxColSum);
    }

    return 0;
}

*/
