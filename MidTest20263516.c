/*题目描述
小南使用校园寄存柜，计费规则如下：寄存不超过30分钟免费；超过30分钟的部分，每30分钟收费2元，不足30分钟按30分钟计算；每次寄存最多收费20元。

给定一次寄存的总时长t分钟，请你帮忙计算应付费用。例如，寄存31分钟收费2元，寄存61分钟收费4元。

输入描述
多组测试数据，文件以（EOF）结束。每组数据输入一个正整数t，满足1≤t≤105。

输出描述
对于每组测试数据，输出一个整数表示应付费用。每组测试输出结果占一行。

输入样例
30
31
61
331

输出样例
0
2
4
20

提示
数据说明：

（1）1个样例文件中的t≤10^2；

（2）5个样例文件中的t≤10^3；

（3）所有样例文件中的t≤10^5。
*/
#include <stdio.h>
/*
int main() {
    int t;
    while (scanf("%d", &t) != EOF) {
        if (t <= 30) {
            printf("0\n");
        } else {
            int charge = ((t - 1) / 30) * 2; // Calculate the charge for time exceeding 30 minutes
            if (charge > 20) {
                charge = 20; // Cap the charge at 20
            }
            printf("%d\n", charge);
        }
    }
    return 0;
}
*/

int main() {
    int t;
    while (scanf("%d", &t) != EOF) { // Read input until EOF, ctrl+D (Linux) or ctrl+Z (Windows) to signal EOF
        int charge = ((t - 1) / 30) * 2; // Calculate the charge for time exceeding 30 minutes
        if (charge > 20) {
            charge = 20; // Cap the charge at 20
        }
        printf("%d\n", charge);
    }
    return 0;
}
