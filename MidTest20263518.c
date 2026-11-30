/*
题目描述
小南和室友玩十三张扑克牌游戏，该游戏中最厉害的牌型是“一条龙”（13张点数不重复的完整牌型）。现在有一批这样的牌型，
请你编写程序帮小南判断是否是“一条龙”牌型。说明：扑克牌的点数包括2、3、4、5、6、7、8、9、T、J、Q、K、A。

输入描述
多组测试数据，文件以（EOF）结束。每组数据输入一行字符串（13个字符，只包含表示扑克牌点数的字符），表示13张扑克牌的点数。

输出描述
对于每组测试数据，如果满足“一条龙”则输出Yes，否则输出No。每组测试输出结果占一行。

输入样例
A24359876JQKT
2345678923456
JJTTKKQQAA234

输出样例
Yes
No
No

提示
无
*/
#include <stdio.h>
int main() {
    char cards[14]; // Array to hold 13 cards + null terminator
    while (scanf("%s", cards) != EOF) {
        int count[13] = {0}; // Array to count occurrences of each card rank
        for (int i = 0; i < 13; i++) {
            char card = cards[i];
            if (card >= '2' && card <= '9') {
                count[card - '2']++; // Count cards 2-9
            } else if (card == 'T') {
                count[8]++; // Count T
            } else if (card == 'J') {
                count[9]++; // Count J
            } else if (card == 'Q') {
                count[10]++; // Count Q
            } else if (card == 'K') {
                count[11]++; // Count K
            } else if (card == 'A') {
                count[12]++; // Count A
            }
        }

        int isStraight = 1; // Flag to check if it's a straight
        for (int i = 0; i < 13; i++) {
            if (count[i] > 1) { // If any card appears more than once, it's not a straight
                isStraight = 0;
                break;
            }
        }

        if (isStraight) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
    return 0;
}   
