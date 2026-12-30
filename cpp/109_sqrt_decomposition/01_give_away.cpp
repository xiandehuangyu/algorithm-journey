// n 个数，m 次操作：问第 a 个到第 b 个里面，有几个数不小于 c；或者把第 a 个数改成 b
// 对应原库：class172/Code01_GiveAway1.java、class172/Code01_GiveAway2.java
// 测试链接：https://www.luogu.com.cn/problem/SP18185
//
// 输入：第一行 n（最大 50 万）；第二行 n 个数，每个数在 1 到 10^9 之间；第三行 m（最大 10 万）；后面 m 行，有两种：
//       0 a b c：问第 a 个到第 b 个里面，有几个数不小于 c
//       1 a b：把第 a 个数改成 b
// 输出：每问一行，有几个
// 样例输入：
// 5
// 1 2 3 4 5
// 3
// 0 1 5 10
// 1 2 20
// 0 1 3 10
// 样例输出：
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, B = 700;  // B：一块有几个数

int n, m;
int a[N];  // 位置从 0 开始。第 i 个数，在第 i / B 块
int s[N];  // 也是这些数，可是每一块自己从小到大排好了

// 第 k 块重新排一遍。最后一块可能不满
void build(int k) {
    int l = k * B, r = min(n, l + B);
    copy(a + l, a + r, s + l);
    sort(s + l, s + r);
}

// 第 l 个到第 r 个里面，有几个数不小于 c
int ask(int l, int r, int c) {
    int ans = 0;
    for (int i = l; i <= r;)
        if (i % B == 0 && i + B - 1 <= r) {  // 站在一块的开头，而且整块都要，就一次走完
            ans += s + i + B - lower_bound(s + i, s + i + B, c);
            i += B;
        } else {  // 这一块只要一部分，排好的那份用不上，一个一个看
            ans += a[i] >= c;
            i++;
        }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int k = 0; k * B < n; k++) build(k);
    cin >> m;
    while (m--) {
        int op, x, y, c;
        cin >> op >> x >> y;
        x--;
        if (op == 0) {
            cin >> c;
            cout << ask(x, y - 1, c) << "\n";
        } else {
            a[x] = y;
            build(x / B);  // 只有这一块变了，别的块不用动
        }
    }
    return 0;
}
