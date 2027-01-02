// 从字符串里选一些字母，顺序不变。挨着的两个，在字母表里最多差 k。最多选几个
// 对应原库：class131/Code04_LongestIdealString.java
// 测试链接：https://leetcode.cn/problems/longest-ideal-subsequence/
//
// 输入：一行，字符串和 k。长度最大 10 万，只有小写字母，k 是 0 到 25
// 输出：最多选几个
// 样例输入：
// acfgbd 2
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int longestIdealString(string s, int k) {
    int f[26] = {}, ans = 0;  // f[c]：最后一个是字母 c，最多选几个
    for (char ch : s) {
        int c = ch - 'a', b = 0;
        for (int i = max(0, c - k); i <= min(25, c + k); i++) b = max(b, f[i]);
        f[c] = b + 1;  // f[c] 自己也比过了，所以一定比原来的大
        ans = max(ans, f[c]);
    }
    return ans;
}
// ===== 提交区结束 =====

// 第二种写法：线段树。只有 26 个字母，用不着。数有几十万种的时候，才要这样写
int mx[26 << 2];

void change(int i, int l, int r, int x, int v) {
    if (l == r) {
        mx[i] = v;
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x, v);
    else change(i << 1 | 1, mid + 1, r, x, v);
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mx[i];
    int mid = (l + r) >> 1, v = 0;
    if (x <= mid) v = max(v, query(i << 1, l, mid, x, y));
    if (y > mid) v = max(v, query(i << 1 | 1, mid + 1, r, x, y));
    return v;
}

int longestIdealString2(string s, int k) {
    for (char ch : s) {
        int c = ch - 'a';
        change(1, 0, 25, c, query(1, 0, 25, max(0, c - k), min(25, c + k)) + 1);
    }
    return mx[1];  // 第 1 格管着所有的字母
}

int main() {
    string s;
    int k;
    cin >> s >> k;
    int ans = longestIdealString(s, k);
    assert(ans == longestIdealString2(s, k));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
