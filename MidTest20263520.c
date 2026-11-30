/*
题目描述
新学期的学籍号发下来了，小南发现同学们手里的号码并不都规范，有的错了一位，有的包含字母。学院要求把不规范的号码挑出来，
再统计一次。

一个学籍号是9个字符的串，从左至右编号为1~9。前4位是年份y，第5位是学期t，第6到8位是序号n，最后一位是校验位c。
年份满足1990≤y≤2030；学期t等于1或2；序号n满足001≤n≤999，允许前导零，但不能是000。

校验位的算法：把学籍号的前8位数字从左到右第1位乘1、第2位乘 2，依此类推，一直到第8位乘 8，把这些乘积相加，相加的和
除以10的余数就是校验位。例如202310013，计算2*1+0*2+2*3+3*4+1*5+0*6+0*7+1*8=33，除以10的余数是3，所以它的校验位是3。

为了提高趣味性，小南增加了一个学籍号的卢恩算法校验检测，即将学籍号中所有的偶数位的数字乘以2，如果得到的是两位数则减去9。
然后将所有的没有乘 2 的奇数位数字和处理后的偶数位数字全部相加，得到一个总和。总和能被10整除则通过校验，否则不通过。
例如202610911，偶数位处理后为202310921，相加得到的总和为20，能被10整除，则通过检验。

一个学籍号是否规范，需要检查以下6种情况：

（1）9个字符全是数字；

（2）年份在1990到2030之间；

（3）学期是1或2；

（4）序号在001到999之间；

（5）校验位正确；

（6）通过卢恩算法校验检测。

如果第（1）条没有通过，输出No，不需要进行后续步骤的检测。否则对剩下的5条进行检测，然后根据检测结果给出结论：

情况1：剩下的5条检测全部通过，给出结论Yes和3位序号；

情况2：剩下的5条检测通过了一部分，则给出结论No，并给出检测通过率的百分比。例如只通过2条，则输出No 40%。请你帮小南编
写程序实现学籍号的规范性检查。

输入描述
多组测试数据，文件以（EOF）结束。每组数据输入包含两行：

第一行是一个整数m(1≤m≤50)，表示本组学籍号的个数。

接下来m行，每行一个9字符的串，行内不含空格，可能含非数字字符。

输出描述
对于每组测试数据，按照输入顺序逐个检查，每个学籍号的结果输出一行：满足规范时输出Yes、1个空格，再输出3位序号，
不足 3 位时在前面补 0；第（1）条不满足时输出No；第（1）条满足但是其他不满足时输出No、1个空格，再输出通过百分比。

本组检查完后，再输出一行两个整数，用一个空格分隔：满足规范的号码个数和不满足规范的号码个数。

注意每行末尾都要换行，行末不要有多余的空格。

输入样例
6
199821232
202310014
199010001
199010002
2023X0013
199020129
2
199821208
202310306

输出样例
Yes 123
No 60%
No 60%
No 40%
No 
No 80%
1 5
Yes 120
Yes 030
2 0

提示
数据说明：

（1）3个样例文件由含非数字字符的学籍号和满足规范的学籍号组成；

（2）7个样例文件的数据包含完整测试范围。
*/

#include <stdio.h>
int is_valid_student_id(const char *id, char *seq) {
    // Check if the ID is 9 characters long and all digits
    for (int i = 0; i < 9; i++) {
        if (id[i] < '0' || id[i] > '9') {
            return -1; // Not all digits
        }
    }

    // Extract year, term, sequence, and check digit
    int year = (id[0] - '0') * 1000 + (id[1] - '0') * 100 + (id[2] - '0') * 10 + (id[3] - '0');
    int term = id[4] - '0';
    int sequence = (id[5] - '0') * 100 + (id[6] - '0') * 10 + (id[7] - '0');
    int check_digit = id[8] - '0';

    // Check year, term, and sequence
    int checks_passed = 0;
    if (year >= 1990 && year <= 2030) checks_passed++;//{checks_passed++; printf("Year check passed\n");}
    if (term == 1 || term == 2) checks_passed++;//{checks_passed++; printf("Term check passed\n");}
    if (sequence >= 1 && sequence <= 999) checks_passed++;//{checks_passed++; printf("Sequence check passed\n");}

    // Calculate check digit
    int sum = 0;
    for (int i = 0; i < 8; i++) {
        sum += (id[i] - '0') * (i + 1);
    }
    if (sum % 10 == check_digit) checks_passed++;//{checks_passed++; printf("Check digit check passed\n");}

    // Luhn algorithm check
    sum = 0;
    for (int i = 0; i < 9; i++) {
        int digit = id[i] - '0';
        if ((i + 1) % 2 == 0) { // Even position
            digit *= 2;
            if (digit > 9) digit -= 9;
        }
        sum += digit;
    }
    if (sum % 10 == 0) checks_passed++;//{checks_passed++; printf("Luhn algorithm check passed\n");}

    // If all checks passed, copy the sequence to output
    sprintf(seq, "%03d", sequence);
    return checks_passed; // Valid ID
}

int main() {
    int m;//=1;
    while (scanf("%d", &m) != EOF) {
        int valid_count = 0, invalid_count = 0;
        for (int i = 0; i < m; i++) {
            char id[10], seq[4];
            scanf("%s", id);
            int result = is_valid_student_id(id, seq);// Number of checks passed
            if (result == -1) {
                printf("No\n");
                invalid_count++;
            } else if (result == 5) {
                printf("Yes %s\n", seq);
                valid_count++;
            } else {
                int percentage = (result * 100) / 5;
                printf("No %d%%\n", percentage);
                invalid_count++;
            }
        }
        printf("%d %d\n", valid_count, invalid_count);
    }
    return 0;
}
