// 有 n 对字母，不分先后，分大小写，没有重复的。写一个 n + 1 个字母的字符串，让每一对都在里面挨着出现。
// 写得出来的，打印最小的一种（大写字母比小写的小）；写不出来，打印 No Solution
// 对应原库：class188/Code05_LetterPairs1.java、class188/Code05_LetterPairs2.java
// 测试链接：https://www.luogu.com.cn/problem/P1341
//
// 输入：第一行 n；后面 n 行，每行两个字母
// 输出：那个字符串，或者 No Solution
// 样例输入：
// 4
// aZ
// tZ
// Xt
// aX
// 样例输出：
// XaZtX

#include <bits/stdc++.h>
using namespace std;

const int N = 128;

int n;
bool g[N][N];  // 直接拿字母的编码当下标。大写的编码比小写的小，正好是题目要的先后
int deg[N];
string path;

// 从哪个字母开始。一定写不出来的，返回 0
int findStart() {
    int odd = 0, start = 0, any = 0;
    for (int u = N - 1; u > 0; u--) {
        if (deg[u] % 2) odd++, start = u;
        if (deg[u]) any = u;
    }
    if (odd > 2) return 0;
    return odd ? start : any;
}

void walk(int s) {
    vector<int> st = {s};
    while (!st.empty()) {
        int u = st.back(), v = 0;
        while (v < N && !g[u][v]) v++;  // 点很少，每次从头找最小的，不用记找到哪里了
        if (v < N) {
            g[u][v] = g[v][u] = false;  // 走过就擦掉，两边一起擦
            st.push_back(v);
        } else {
            path += u;
            st.pop_back();
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) {
        char a, b;
        cin >> a >> b;
        g[(int)a][(int)b] = g[(int)b][(int)a] = true;
        deg[(int)a]++, deg[(int)b]++;
    }
    int s = findStart();
    if (s) walk(s);
    reverse(path.begin(), path.end());
    cout << ((int)path.size() == n + 1 ? path : "No Solution") << "\n";
    return 0;
}
