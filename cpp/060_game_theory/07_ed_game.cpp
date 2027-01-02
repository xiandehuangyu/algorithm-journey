// 石子两堆两堆地分成组。每次选一组，扔掉其中一堆，把另一堆分成两堆（每堆至少 1 颗）
// 每堆都只有 1 颗时，轮到的人输。先手能不能赢
// 对应原库：class096/Code05_EDGame1.java、class096/Code05_EDGame2.java
// 测试链接：https://www.luogu.com.cn/problem/P2148 （整个文件直接提交）
//
// 输入：第一行 t，表示有几组数据；每组第一行 n（偶数），第二行 n 个数，是每堆有几颗，相邻两堆是一组
// 输出：每组数据一行，能赢输出 YES，不能输出 NO
// 样例输入：
// 2
// 4
// 1 2 3 1
// 6
// 1 1 1 1 1 1
// 样例输出：
// YES
// NO

#include <bits/stdc++.h>
using namespace std;

// s 的第 k 位是 1，表示 k 出现过。没出现过的最小的自然数，就是最右边的 0 在第几位
int mex(int s) {
    int k = 0;
    while (s >> k & 1) k++;
    return k;
}

// 笨办法，用来打表：把 x 颗分成两堆，能得到哪些 SG 值。用一个二进制数来记
vector<int> splitTable(int n) {
    vector<int> t(n + 1);
    for (int x = 2; x <= n; x++)
        for (int l = 1; l < x; l++) t[x] |= 1 << mex(t[l] | t[x - l]);
    return t;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 打表看出来的规律：t[x] 就是 x - 1
    vector<int> t = splitTable(100);
    for (int x = 1; x <= 100; x++) assert(t[x] == x - 1);

    int T;
    cin >> T;
    while (T--) {
        int n, sum = 0;
        cin >> n;
        for (int i = 0; i < n; i += 2) {
            int a, b;
            cin >> a >> b;
            // 可以分 a，也可以分 b，所以把两边能得到的 SG 值合在一起
            sum ^= mex((a - 1) | (b - 1));
        }
        cout << (sum ? "YES" : "NO") << "\n";
    }
    return 0;
}
