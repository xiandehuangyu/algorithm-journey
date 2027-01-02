// 数组不会变。每次问：第 l 个到第 r 个里（从 0 开始数），有没有一个数，至少出现了 t 次？有就返回它，没有就返回 -1。
// 保证 t 超过这一段长度的一半
// 对应原库：class116/Code06_FindSeaKing.java
// 测试链接：https://leetcode.cn/problems/online-majority-element-in-subarray/
//
// 输入：第一行 n（最大 20000）；第二行 n 个数（1 到 20000）；第三行 m（最大 10000）；下面 m 行，每行 l r t
// 输出：每次问，输出一行
// 样例输入：
// 6
// 1 1 2 2 1 1
// 3
// 0 5 4
// 0 3 3
// 2 3 2
// 样例输出：
// 1
// -1
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
class MajorityChecker {
    struct Vote {
        int x, hp;  // 不一样的都成对扔掉以后，手里还剩 hp 个 x
    };
    int n;
    vector<Vote> t;           // 线段树，每一格放这一段投票的结果。数组不会变，不用欠账
    vector<vector<int>> pos;  // pos[v]：v 都出现在哪些位置，从小到大

    static Vote merge(Vote p, Vote q) {
        if (p.x == q.x) return {p.x, p.hp + q.hp};
        if (p.hp >= q.hp) return {p.x, p.hp - q.hp};
        return {q.x, q.hp - p.hp};
    }

    void build(vector<int>& a, int i, int l, int r) {
        if (l == r) {
            t[i] = {a[l], 1};
            return;
        }
        int mid = (l + r) >> 1;
        build(a, i << 1, l, mid);
        build(a, i << 1 | 1, mid + 1, r);
        t[i] = merge(t[i << 1], t[i << 1 | 1]);
    }

    Vote ask(int i, int l, int r, int x, int y) {
        if (x <= l && r <= y) return t[i];
        int mid = (l + r) >> 1;
        if (y <= mid) return ask(i << 1, l, mid, x, y);
        if (x > mid) return ask(i << 1 | 1, mid + 1, r, x, y);
        return merge(ask(i << 1, l, mid, x, y), ask(i << 1 | 1, mid + 1, r, x, y));
    }

public:
    MajorityChecker(vector<int>& a) : n(a.size()), t(n * 4), pos(20001) {
        for (int i = 0; i < n; i++) pos[a[i]].push_back(i);
        build(a, 1, 0, n - 1);
    }

    int query(int l, int r, int threshold) {
        int v = ask(1, 0, n - 1, l, r).x;  // 超过一半的，只可能是它
        // 真的数一遍：不超过 r 的位置有几个，减去比 l 小的有几个
        auto& p = pos[v];
        int cnt = upper_bound(p.begin(), p.end(), r) - lower_bound(p.begin(), p.end(), l);
        return cnt >= threshold ? v : -1;
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    MajorityChecker c(a);
    cin >> m;
    while (m--) {
        int l, r, t;
        cin >> l >> r >> t;
        cout << c.query(l, r, t) << "\n";
    }
    return 0;
}
