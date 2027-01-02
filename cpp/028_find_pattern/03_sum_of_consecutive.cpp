// 判断 n 能不能写成若干个（至少 2 个）连续正整数的和，比如 9 = 4 + 5 = 2 + 3 + 4
// 对应原库：class042/Code03_IsSumOfConsecutiveNumbers.java
//
// 输入：一个整数 n（1 <= n <= 1e9）
// 输出：能输出 1，不能输出 0
// 样例输入：
// 9
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// 枚举从几开始，然后一直往后加，加到够了为止
bool brute(int n) {
    for (int start = 1; start < n; start++) {
        int sum = start;
        for (int j = start + 1; sum < n; j++) sum += j;
        if (sum == n) return true;
    }
    return false;
}

// 打表发现，不行的只有 1、2、4、8、16……也就是 2 的幂
// n & (n - 1) 去掉最右边的 1（第 18 章），去掉之后不是 0，说明不止一个 1，不是 2 的幂
bool check(int n) { return (n & (n - 1)) != 0; }

int main() {
    int n;
    cin >> n;
    cout << check(n) << "\n";
    for (int i = 1; i <= 300; i++) assert(check(i) == brute(i));
    return 0;
}
