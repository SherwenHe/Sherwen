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
    return 1; 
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

        /*

        // Sort the array using a simple bubble sort (or any sorting algorithm) timeout
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
            */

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
