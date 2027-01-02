// 设计位集：支持 O(1) 的整体翻转
// 对应原库：class032/Code02_DesignBitsetTest.java
// 测试链接：https://leetcode.cn/problems/design-bitset/
//
// 输入：第一行 n q，接下来 q 行：
//   fix i / unfix i / flip / all / one / count / toString
// 输出：all、one、count、toString 的结果各占一行（true/false 用 1/0 表示）
// 样例输入：
// 5 11
// fix 3
// fix 1
// flip
// all
// unfix 0
// flip
// one
// unfix 0
// count
// toString
// flip
// 样例输出：
// 0
// 1
// 2
// 01010

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct Bitset {
    vector<unsigned> a;
    int n, ones;  // ones：当前真实状态下 1 的个数，随时维护，查询时就不用数了
    bool rev;     // 有没有被整体翻转过（翻转两次等于没翻）

    Bitset(int size) : a((size + 31) / 32), n(size), ones(0), rev(false) {}

    // flip 为什么不能真的去翻每一位？那样每次 O(n)，操作次数多了就超时。
    // 换个思路：不改数据，只改"怎么解读数据"。
    // rev 为 false：存的是 1 就表示 1；rev 为 true：存的是 1 表示 0。
    // 所以真实状态 = 存的位 ^ rev。这就是"懒"的思想，以后线段树的懒标记也是这个道理
    int get(int i) { return ((a[i / 32] >> (i % 32)) & 1) ^ rev; }

    void fix(int i) {
        // 真实状态不是 1，才需要改。不管 rev 是什么，"改变状态"都是把存的那一位取反，
        // 所以不用像原库那样分 rev 的两种情况写两遍
        if (!get(i)) a[i / 32] ^= 1u << (i % 32), ones++;
    }

    void unfix(int i) {
        if (get(i)) a[i / 32] ^= 1u << (i % 32), ones--;
    }

    void flip() {
        rev = !rev;
        ones = n - ones;  // 0 和 1 互换，1 的个数就变成了原来 0 的个数
    }

    bool all() { return ones == n; }
    bool one() { return ones > 0; }
    int count() { return ones; }

    string toString() {
        string s(n, '0');
        for (int i = 0; i < n; i++) s[i] += get(i);  // '0' + 1 就是 '1'
        return s;
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Bitset b(n);
    while (q--) {
        string op;
        int i;
        cin >> op;
        if (op == "fix") cin >> i, b.fix(i);
        else if (op == "unfix") cin >> i, b.unfix(i);
        else if (op == "flip") b.flip();
        else if (op == "all") cout << b.all() << "\n";
        else if (op == "one") cout << b.one() << "\n";
        else if (op == "count") cout << b.count() << "\n";
        else cout << b.toString() << "\n";
    }
    return 0;
}
