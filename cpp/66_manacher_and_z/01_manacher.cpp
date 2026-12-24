// 求字符串里最长的回文子串有多长（回文：正着读、反着读都一样）
// 对应原库：class103/Code01_Manacher.java
// 测试链接：https://www.luogu.com.cn/problem/P3805
//
// 输入：一个小写字母组成的字符串，最长 1100 万
// 输出：最长的回文子串的长度
// 样例输入：
// abaaba
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// 每两个字符中间，还有两头，都塞一个 #。这样每个回文的正中间，都正好是一个字符，
// 不用分奇数长度和偶数长度。
// p[i]：塞了 # 以后，以 i 为中心，往一边最多能走几格（自己也算一格）
// 原来的回文长度就是 p[i] - 1
vector<int> manacher(const string& s) {
    string t = "#";
    t.reserve(s.size() * 2 + 1);
    for (char c : s) {
        t += c;
        t += '#';
    }
    int n = t.size();
    vector<int> p(n);
    // 已经找到的回文里，右边走得最远的那一个：中心是 c，右边第一个没有盖住的位置是 r
    for (int i = 0, c = 0, r = 0; i < n; i++) {
        // i 在大回文里面，就和左边的对称点 2 * c - i 一样，直接借它的答案。
        // 但是从 r 开始往后的，大回文里面没有，所以最多只能借到 r
        int len = i < r ? min(p[2 * c - i], r - i) : 1;
        // 三种情况不用分开写：不可能再变长的，这里比第一次就会停下来
        while (i - len >= 0 && i + len < n && t[i - len] == t[i + len]) len++;
        if (i + len > r) {  // 走得更远了，以后就借这一个
            r = i + len;
            c = i;
        }
        p[i] = len;
    }
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    vector<int> p = manacher(s);
    cout << *max_element(p.begin(), p.end()) - 1 << "\n";
    return 0;
}
