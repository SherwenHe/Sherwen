/*
题目描述
小南准备将两个正整数集合A（元素个数为m，满足1≤m≤100）和B（元素个数为n，满足1≤n≤100）中的数据整理后显示在方形数据屏上。两个集合的交集为C（元素个数为k，满足1≤k≤40），C集合中所有元素的最大公约数为g，如果交集C只有一个数时，g就是这个数；若交集C为空，规定k=1、g=1。A-C表示集合A中去掉集合C中的元素，B-C表示集合B中去掉集合C中的元素，然后构造以下4类数据序列。每类先按规则取数和排序；只有整类为空时，才按指定方法补数：

（1）I类：集合A-C中所有与g互质的数，按照从小到大排序；若为空，则补充前k个素数，依次为2,3,5,7,11,13,17,19,…。（素数是指除了1和本身不能被别的数整除的数，两个数互质是指它们的最大公约数为1）

（2）II类：集合A-C中所有与g不互质的数，按照从大到小排序；若为空，则补充前k个由小到大排序的三角数，依次为1,3,6,10,15,…。（第i个三角数为i(i+1)/2）

（3）III类：集合B-C中的所有素数，按照从小到大排序；若为空，则补充前k个不小于10的十进制回文数，依次为11,22,33,44,55…。（回文数是指从左向右和从右向左读相同的整数）

（4）IV类：集合B-C中所有的非素数（包括1），按照从大到小排序；若为空，则补充前k个能写成两个不同奇素数乘积的正整数，依次为15,21,33,35,39,…。

说明：II类和IV类数据如果是补充序列，则按照升序排列。同时，不同类别之间数值相同的项要分别保留。

接着交错合并四类序列：按Ⅰ、Ⅱ、Ⅲ、Ⅳ的顺序，每次从尚有数据的序列中取出下一个数；重复这一过程，直到所有序列都被取完。已经取完的序列直接跳过，不循环使用。

设合并后的序列有s个数，选择满足h²≥s的最小正整数h，建立h×h方阵。不足h²个的数据在序列末尾补0。

接下来有两种填入方阵的方式：

方式1：将序列按照二维数组的方式从左至右从上到下填入方阵。

方式2：按斜线往返方式填入方阵。行i和列j的下标从0开始，按i+j=0、1、2…、2h-2的顺序访问各条斜线。i+j为偶数时，沿该斜线按行号从大到小填数；为奇数时，按行号从小到大填数。下面给出h=3时各位置被填入的先后次序：

ai_image_1795525904.png

【例1】如果集合A的元素为{2 4 7}，B的元素为{2 3 4 5 9}时，则C的元素为{2 4}，C的元素个数k=2，最大公约数g=2，A-C的元素为{7}，B-C的元素为{3 5 9}，I类={7}，II类={1 3}，III类={3 5}，IV类={9}，最终形成的整数序列为{7 1 3 9 3 5}，方式2填入方阵的结果如图1所示。

【例2】如果集合A和B的元素都为{3 4 5}时，则形成4类序列均为补充序列，I类={2 3 5}，II类={1 3 6}，III类={11 22 33}，IV类={15 21 33}，最终形成的整数序列为{2 1 11 15 3 3 22 21 5 6 33 33}，方式2填入方阵的结果如图2所示。

ai_image_1795420356.png

完成初始填充后，分别处理每一行：先求该行所有非零数的最大公约数d（0可以被任何数整除，因此0和x的最大公约数为x），再将整行数据循环右移d格。若该行全为0，规定d=0，不移动。每行使用该行移动前的数据计算d，各行独立处理。例1和例2最终的方阵显示结果如图3和图4所示。

ai_image_1795420370.png

最后，对移动后的方阵计算各列元素之和，找出列和最大的列；若并列，选择最靠左的列。列号从1开始。请输出移动后的方阵及列和最大的列号和列和。

现有给定的两个正整数集合A和B，集合元素的个数不超过100，元素值的范围为1~1000，请你帮助小南编程完成以上的方阵输出和计算任务。

输入描述
多组测试数据，文件以（EOF）结束。每组数据输入包含3行：

第一行输入三个正整数p、m(1≤m≤100)和n(1≤n≤100)。p的值为1或者2，分别表示初始填充采用方式1或者方式2；m和n分别表示集合A和集合B的元素个数；

第二行输入m个正整数x(1≤x≤1000)，表示集合A的元素。

第三行输入n个正整数y(1≤y≤1000)，表示集合B的元素。

每个集合内元素无重复，输入顺序任意，两集合的公共元素不超过40个。

输出描述
对于每组测试数据，先输出最终的h行方阵：每个整数占5位，右对齐，不额外插入分隔空格，行末无多余空格。接着输出一行两个整数，分别为最大列和所在列的列号、该列的列和，用一个空格分隔。两组测试数据的完整输出结果之间空一行。

输入样例
2 3 5
2 4 7
2 3 4 5 9
1 3 3
1 2 5
2 3 4
2 2 2
2 3
3 2

输出样例
    5    7    1
    3    3    0
    9    0    0
1 17

    3    1    1
    0    4    5
    0    0    0
3 6

    3    2    1
   22   11    3
   15   21    0
1 40

提示
数据说明：

（1）2个样例文件的样例全部满足：方式1且A交B为空；

（2）2个样例文件的样例全部满足：方式1且A等于B；

（3）2个样例文件的样例全部满足：方式1且A是B的子集；

（4）4个样例文件的样例全部满足：既有方式1也有方式2，覆盖全部测试范围。
*/

/*
一、 核心数学原理：为什么用 sum = i + j？
在二维矩阵中，如果我们把行号设为 i ，列号设为 j ，那么所有满足 i+j=sum （常数）的坐标点，在几何上正好构成了一条右上-左下
走向的反对角线。
当sum=0 时，只有 (0,0) 一个点。
当sum=1 时，有 (0,1) 和 (1,0) 两个点。
当 sum=2 时，有 (0,2),(1,1),(2,0) 三个点。
因此，外层循环 for (int sum = 0; sum <= 2 * h - 2; sum++) 的本质，就是按顺序一条条地扫描矩阵中的对角线。
二、 边界控制：如何确定每条斜线的起点和终点？
由于矩阵是 h×h 的，行号 i 和列号 j 都必须满足0≤i<h 且0≤j<h 。
因为 j=sum−i ，所以列号的限制 0≤sum−i<h 可以转化为对行号 i 的限制：
由 sum−i<h 推导出： i>sum−h ，即 i≥sum−h+1 。
由 sum−i≥0 推导出： i≤sum 。
结合矩阵本身的边界 0≤i<h ，我们可以得出每条斜线上行号 i 的合法取值范围：
下界（最小行号）：max(0, sum - h + 1)
上界（最大行号）：min(sum, h - 1)
三、 往返逻辑：奇偶性如何控制方向？
题目要求：i+j 为偶数时，行号从大到小（从下往上走）； 
i+j 为奇数时，行号从小到大（从上往下走）。
结合上面求出的边界，我们就能得出内层循环的精确控制：
1. 当 sum 为偶数时（从下往上）
起点：取最大合法行号，即 i = min(sum, h - 1)。
终点：一直减小到最小合法行号，即 i >= max(0, sum - h + 1)。
2. 当 sum 为奇数时（从上往下）
起点：取最小合法行号，即 i = max(0, sum - h + 1)。
终点：一直增加到最大合法行号，即 i <= min(sum, h - 1)。
四、 推演建议（以 h=3 为例）
画一个 3×3 的网格，sum 从0 遍历到 4 （即 2h−2 ），推演坐标变化：
| sum值 | 奇偶性 | 遍历方向 | 合法行号 i 的范围 | 实际访问坐标 (i, j) |
| :--- | :--- | :--- | :--- | :--- |
| **0** | 偶 | 下  $ \to $  上 |  $ i \in [0, 0] $  | (0,0) |
| **1** | 奇 | 上  $ \to $  下 |  $ i \in [0, 1] $  | (0,1)  $ \to $  (1,0) |
| **2** | 偶 | 下  $ \to $  上 |  $ i \in [0, 2] $  | (2,0)  $ \to $  (1,1)  $ \to $  (0,2) |
| **3** | 奇 | 上  $ \to $  下 |  $ i \in [1, 2] $  | (1,2)  $ \to $  (2,1) |
| **4** | 偶 | 下  $ \to $  上 |  $ i \in [2, 2] $  | (2,2) |


*/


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
