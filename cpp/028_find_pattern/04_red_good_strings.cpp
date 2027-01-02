// 只用 r、e、d 三种字符，长度为 n 的字符串里，有且只有 1 个长度 >= 2 的回文子串的，叫好串。
// 求好串有多少个，答案对 1e9 + 7 取余
// 对应原库：class042/Code04_RedPalindromeGoodStrings.java
//
// 输入：一个整数 n（1 <= n <= 1e9）
// 输出：好串的数量，对 1e9 + 7 取余
// 样例输入：
// 3
// 样例输出：
// 18

#include <bits/stdc++.h>
using namespace std;

string path;

bool isPal(int l, int r) {
    while (l < r) {
        if (path[l++] != path[r--]) return false;
    }
    return true;
}

// 暴力：生成所有 3^n 个字符串，一个一个数。只能跑到 n = 10 左右，但是找规律已经够了
int f(int i) {
    int n = path.size();
    if (i == n) {
        int cnt = 0;
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) cnt += isPal(l, r);
        return cnt == 1;
    }
    int ans = 0;
    for (char c : {'r', 'e', 'd'}) {
        path[i] = c;  // 直接覆盖，不用恢复现场
        ans += f(i + 1);
    }
    return ans;
}

int brute(int n) {
    path.assign(n, ' ');
    return f(0);
}

int good(int n) {
    if (n == 1) return 0;
    if (n == 2) return 3;
    if (n == 3) return 18;
    return 6LL * (n + 1) % 1000000007;  // 6LL：n 最大 1e9，乘 6 会超过 int，必须先变成 long long 再乘
}

int main() {
    int n;
    cin >> n;
    cout << good(n) << "\n";
    for (int i = 1; i <= 8; i++) assert(good(i) == brute(i));
    return 0;
}
