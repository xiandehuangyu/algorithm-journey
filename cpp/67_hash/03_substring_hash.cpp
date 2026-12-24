// 在 s 里找 t，返回第一次出现的位置，没有就返回 -1（第 64 章用 KMP 做过，这里用哈希）
// 对应原库：class105/Code03_SubstringHash.java
// 测试链接：https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/
//
// 输入：两行，s 和 t
// 输出：位置，从 0 开始数
// 样例输入：
// abacabab
// abab
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 前四样是固定的：P、B、mul，讲解在 02_equal_frequency.cpp；pw 是 B 的次方
typedef unsigned long long ull;
static const ull P = (1ULL << 61) - 1;
ull B = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (P - 1000) + 500;
vector<ull> pw = {1};  // pw[i]：B 的 i 次方

ull mul(ull a, ull b) {
    __int128 x = (__int128)a * b;
    ull r = (ull)(x >> 61) + (ull)(x & P);
    return r >= P ? r - P : r;
}

// 返回 h。h[i]：前 i 个字符的哈希值，h[0] = 0
vector<ull> build(const string& s) {
    vector<ull> h(1);
    for (char c : s) h.push_back((mul(h.back(), B) + c) % P);
    while (pw.size() < h.size()) pw.push_back(mul(pw.back(), B));
    return h;
}

// 第 l 个到第 r - 1 个字符，这一段的哈希值（左闭右开）
ull get(const vector<ull>& h, int l, int r) {
    // 前 r 个，去掉前 l 个。前 l 个在前 r 个里面，后面还跟着 r - l 个，所以要先乘 B 的 r - l 次方。
    // 取余以后再相减，可能是负数，所以加一个 P
    return (h[r] + P - mul(h[l], pw[r - l])) % P;
}

int strStr(string s, string t) {
    int n = s.size(), m = t.size();
    vector<ull> h = build(s);
    ull want = build(t)[m];
    for (int i = 0; i + m <= n; i++)
        if (get(h, i, i + m) == want) return i;  // 比两个字符串，变成了比两个数
    return -1;
}
// ===== 提交区结束 =====

int main() {
    string s, t;
    cin >> s >> t;
    cout << strStr(s, t) << "\n";
    return 0;
}
