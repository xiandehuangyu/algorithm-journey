// n 个人站成一排，m 次操作：第 l 个到第 r 个人，都长高 w；问第 l 个到第 r 个人里，有几个人的身高不小于 c
// 对应原库：class172/Code02_Magic1.java、class172/Code02_Magic2.java
// 测试链接：https://www.luogu.com.cn/problem/P2801
//
// 输入：第一行 n（最大 100 万）、m（最大 3000）；第二行 n 个身高，一开始都是 1 到 1000；后面 m 行，有两种：
//       M l r w：第 l 个到第 r 个人，都长高 w（1 到 1000）
//       A l r c：问第 l 个到第 r 个人里，有几个人的身高不小于 c（1 到 10^9）
// 输出：每问一行，有几个人
// 样例输入：
// 5 3
// 1 2 3 4 5
// A 1 5 4
// M 3 5 1
// A 1 5 4
// 样例输出：
// 2
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005, B = 1000;

int n, m;
int a[N], s[N];      // s：每一块自己从小到大排好
int tag[N / B + 1];  // tag[k]：第 k 块里的每个人，都还要再加几。a 和 s 里，都没有加进去

void build(int k) {
    int l = k * B, r = min(n, l + B);
    copy(a + l, a + r, s + l);
    sort(s + l, s + r);
}

void add(int l, int r, int w) {
    for (int i = l; i <= r;)
        if (i % B == 0 && i + B - 1 <= r) {
            tag[i / B] += w;  // 整块一起加，谁高谁矮不会变，不用重新排，记一笔就行
            i += B;
        } else {
            a[i] += w;
            i++;
        }
    build(l / B);  // 两头的块，有的加了，有的没加，先后会变，要重新排
    build(r / B);
}

int ask(int l, int r, int c) {
    int ans = 0;
    for (int i = l; i <= r;) {
        int x = c - tag[i / B];  // 每个人都欠着 tag，那就把 c 减掉 tag，和没加的数去比
        if (i % B == 0 && i + B - 1 <= r) {
            ans += s + i + B - lower_bound(s + i, s + i + B, x);
            i += B;
        } else {
            ans += a[i] >= x;
            i++;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int k = 0; k * B < n; k++) build(k);
    while (m--) {
        char op;
        int l, r, x;
        cin >> op >> l >> r >> x;
        l--, r--;
        if (op == 'M') add(l, r, x);
        else cout << ask(l, r, x) << "\n";
    }
    return 0;
}
