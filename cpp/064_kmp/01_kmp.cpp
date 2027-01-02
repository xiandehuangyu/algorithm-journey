// 在 s 里找 t，返回第一次出现的位置，没有就返回 -1
// 对应原库：class100/Code01_KMP.java
// 测试链接：https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/
//
// 输入：两行，s 和 t
// 输出：位置，从 0 开始数
// 样例输入：
// abababaab
// ababaa
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// border：一段字符，既在开头，又在结尾，不能是全部。比如 ababa 有两个，aba 和 a
// nxt[i]：t 的前 i 个字符，最长的 border 有多长
// 不叫 next，因为 std 里已经有一个 next，全局变量重名会编译错误
vector<int> build(const string& t) {
    int m = t.size();
    vector<int> nxt(m + 1);  // nxt[0] 和 nxt[1] 都是 0
    // j：前 i 个字符，最长的 border 有 j 个。现在加上 t[i]，求前 i + 1 个的
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && t[i] != t[j]) j = nxt[j];  // 接不上，换成短一点的再试
        if (t[i] == t[j]) j++;                     // 接上了，长了 1 个
        nxt[i + 1] = j;
    }
    return nxt;
}

int strStr(string s, string t) {
    vector<int> nxt = build(t);
    int n = s.size(), m = t.size();
    // j：现在对上了 t 的前 j 个。i 只往前走，从来不退，所以很快
    for (int i = 0, j = 0; i < n; i++) {
        while (j > 0 && s[i] != t[j]) j = nxt[j];  // 对不上，t 往右挪，开头的 nxt[j] 个不用再比
        if (s[i] == t[j]) j++;
        if (j == m) return i - m + 1;  // 全部对上了，最后一个对上的是 s[i]
    }
    return -1;
}
// ===== 提交区结束 =====

// 找出全部的位置（洛谷 P3375 要用）。只多了一句：找到以后 j = nxt[j]，接着找
vector<int> findAll(const string& s, const string& t) {
    vector<int> nxt = build(t), ans;
    int n = s.size(), m = t.size();
    for (int i = 0, j = 0; i < n; i++) {
        while (j > 0 && s[i] != t[j]) j = nxt[j];
        if (s[i] == t[j]) j++;
        if (j == m) {
            ans.push_back(i - m + 1);
            j = nxt[j];  // 不能直接变成 0，不然会漏掉重叠的，比如在 aaa 里找 aa
        }
    }
    return ans;
}

int main() {
    string s, t;
    cin >> s >> t;
    int p = strStr(s, t);
    cout << p << "\n";
    // 自己检查一下：全部的位置，应该和一个一个试的结果一样
    vector<int> ans;
    if (s.size() <= 1000)
        for (int i = 0; i + t.size() <= s.size(); i++)
            if (s.compare(i, t.size(), t) == 0) ans.push_back(i);
    assert(s.size() > 1000 || findAll(s, t) == ans);
    return 0;
}
