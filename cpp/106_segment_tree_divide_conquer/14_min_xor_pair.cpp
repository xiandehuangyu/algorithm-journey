// 黑板上一开始什么都没有。一共 q 次操作，有三种：
// 1 x：写上一个 x，可以有好几个一样的
// 2 x：擦掉一个 x，保证黑板上有
// 3：黑板上挑两个数，异或起来最小是多少？保证黑板上至少有两个数
// 对应原库：class167/Code07_MinimumXor1.java、class167/Code07_MinimumXor2.java
// 测试链接：https://www.luogu.com.cn/problem/AT_abc308_g
//
// 输入：第一行 q（最大 30 万）；下面 q 行，每行一个操作，0 <= x < 2^30
// 输出：每个操作 3，打印一行
// 样例输入：
// 9
// 1 2
// 1 10
// 3
// 1 3
// 3
// 2 2
// 3
// 1 10
// 3
// 样例输出：
// 8
// 1
// 9
// 0

#include <bits/stdc++.h>
using namespace std;

multiset<int> s;  // 黑板上的数，从小到大排着
multiset<int> d;  // 每两个挨着的数，异或起来是多少。最小的那个，就是答案

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    while (q--) {
        int op, x;
        cin >> op;
        if (op == 3) {
            cout << *d.begin() << "\n";
            continue;
        }
        cin >> x;
        auto it = op == 1 ? s.insert(x) : s.find(x);
        bool L = it != s.begin(), R = next(it) != s.end();  // 左边、右边，有没有挨着的数
        int l = L ? *prev(it) : 0, r = R ? *next(it) : 0;
        if (op == 1) {
            if (L && R) d.erase(d.find(l ^ r));  // 左边和右边，本来是挨着的，现在被 x 隔开了
            if (L) d.insert(l ^ x);
            if (R) d.insert(x ^ r);
        } else {
            if (L) d.erase(d.find(l ^ x));
            if (R) d.erase(d.find(x ^ r));
            if (L && R) d.insert(l ^ r);  // x 没有了，左边和右边又挨着了
            s.erase(it);
        }
    }
    return 0;
}
