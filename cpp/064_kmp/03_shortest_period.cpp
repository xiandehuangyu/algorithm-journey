// 一段信息不停地重复，截取其中一段，得到字符串 s。原来的信息最短有多长？
// 对应原库：class101/Code01_RepeatMinimumLength.java
// 测试链接：https://www.luogu.com.cn/problem/P4391
//
// 输入：第一行 n；第二行长度是 n 的字符串 s（n 最大 10^6）
// 输出：最短的长度
// 样例输入：
// 8
// cabcabca
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    cin >> n >> s;
    vector<int> nxt(n + 1);  // next 数组，讲解在 01_kmp.cpp
    for (int i = 1, j = 0; i < n; i++) {
        while (j > 0 && s[i] != s[j]) j = nxt[j];
        if (s[i] == s[j]) j++;
        nxt[i + 1] = j;
    }
    // 开头的 nxt[n] 个，和结尾的 nxt[n] 个一样，就是说 s 往右挪 n - nxt[n] 格，重叠的地方全部对得上。
    // 所以每隔 n - nxt[n] 个，字符就一样，这就是在重复
    cout << n - nxt[n] << "\n";
    return 0;
}
