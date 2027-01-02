// 输入输出风格 4：题目不告诉你每行有几个数，只能按行读，再自己切开
// 对应原库：class019/Code04_ReadByLine.java
// 测试链接：https://www.nowcoder.com/exam/test/70070648/detail?pid=27976983 （A+B(7)）
//
// 输入：若干行，每行若干个整数，个数不确定
// 输出：每行的和
// 样例输入：
// 1 2 3
// 4 5
// 0 0 0 0 0
// 样例输出：
// 6
// 9
// 0

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    // cin >> x 会把空格和换行一视同仁地跳过，所以分不清哪里换行了。
    // 需要知道"这一行到哪结束"时，就用 getline 先读一整行
    while (getline(cin, line)) {
        // stringstream：把这一行字符串当成一个小小的输入流，再用 >> 一个个读，自动按空格切开
        stringstream ss(line);
        long long sum = 0, x;
        while (ss >> x) sum += x;
        cout << sum << "\n";
    }
    return 0;
}
