// 在 s 里找到第一个 t，删掉，剩下的拼起来，再找第一个 t，再删……直到没有 t。输出剩下的
// 对应原库：class101/Code02_DeleteAgainAndAgain.java
// 测试链接：https://www.luogu.com.cn/problem/P4824
//
// 输入：两行，s 和 t（长度不超过 10^6）
// 输出：最后剩下的字符串
// 样例输入：
// whatthemomooofun
// moo
// 样例输出：
// whatthefun

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    int m = t.size();
    vector<int> nxt(m + 1);  // next 数组，讲解在 01_kmp.cpp
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && t[i] != t[j]) j = nxt[j];
        if (t[i] == t[j]) j++;
        nxt[i + 1] = j;
    }
    string st;                      // 栈，里面是现在还留着的字符
    vector<int> cnt(s.size() + 1);  // cnt[k]：栈里有 k 个字符的时候，对上了 t 的前几个
    for (char c : s) {
        int j = cnt[st.size()];  // 从现在栈顶的样子，接着往下对
        while (j > 0 && c != t[j]) j = nxt[j];
        if (c == t[j]) j++;
        st.push_back(c);
        cnt[st.size()] = j;
        // 对上了整个 t，把这 m 个字符拿掉。
        // cnt 不用改：下一个字符会去看 cnt[变小以后的个数]，就像这 m 个字符从来没有来过
        if (j == m) st.resize(st.size() - m);
    }
    cout << st << "\n";
    return 0;
}
