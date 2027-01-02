// 把 a 重复几次接起来，里面就能找到 b？求最少几次，不可能就返回 -1
// 对应原库：class105/Code04_RepeatedStringMatch.java
// 测试链接：https://leetcode.cn/problems/repeated-string-match/
//
// 输入：两行，a 和 b，最长都是 10000
// 输出：最少几次
// 样例输入：
// xyz
// zxyzxy
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
typedef unsigned long long ull;  // 到 get 为止都是模板，讲解在 03_substring_hash.cpp
static const ull P = (1ULL << 61) - 1;
ull B = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (P - 1000) + 500;
vector<ull> pw = {1};

ull mul(ull a, ull b) {
    __int128 x = (__int128)a * b;
    ull r = (ull)(x >> 61) + (ull)(x & P);
    return r >= P ? r - P : r;
}

vector<ull> build(const string& s) {
    vector<ull> h(1);
    for (char c : s) h.push_back((mul(h.back(), B) + c) % P);
    while (pw.size() < h.size()) pw.push_back(mul(pw.back(), B));
    return h;
}

ull get(const vector<ull>& h, int l, int r) {
    return (h[r] + P - mul(h[l], pw[r - l])) % P;
}

int repeatedStringMatch(string a, string b) {
    int n = a.size(), m = b.size();
    string s;
    while ((int)s.size() < m) s += a;  // 至少要和 b 一样长
    s += a;                            // b 不一定从 a 的开头开始，再多接一次就够了
    vector<ull> h = build(s);
    ull want = build(b)[m];
    // b 的开头只要试第一个 a 里面的。如果在后面的 a 里，把前面的 a 整个去掉，还是能找到，次数更少
    for (int i = 0; i < n; i++)
        if (get(h, i, i + m) == want) return (i + m + n - 1) / n;  // 用到了前 i + m 个字符，除以 n 往上取整
    return -1;
}
// ===== 提交区结束 =====

int main() {
    string a, b;
    cin >> a >> b;
    cout << repeatedStringMatch(a, b) << "\n";
    return 0;
}
