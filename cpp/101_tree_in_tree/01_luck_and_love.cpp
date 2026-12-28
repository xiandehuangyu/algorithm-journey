// 不断有人来报名，每个人有身高、活泼度、缘分。随时问：身高在一段里、活泼度也在一段里的人，缘分最大是多少？
// 对应原库：class160/Code01_SegmentWithSegment1.java、class160/Code01_SegmentWithSegment2.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=1823
//
// 输入：有很多组。每组第一行 m，是 0 就结束；后面 m 行，有两种：
//       I h a v：来了一个人，身高 h 是 100 到 200 的整数，活泼度 a、缘分 v 在 0.0 到 100.0 之间，只有一位小数
//       Q h1 h2 a1 a2：问身高在 h1 到 h2、活泼度在 a1 到 a2 的人。h1、h2 不一定谁大，a1、a2 也是
// 输出：每次问，打印一行，保留一位小数；一个人都没有，打印 -1
// 样例输入：
// 8
// I 160 50.5 60.0
// I 165 30.0 80.5
// I 166 10.0 50.0
// I 170 80.5 77.5
// Q 150 166 10.0 60.0
// Q 166 177 10.0 50.0
// I 166 40.0 99.9
// Q 166 177 10.0 50.0
// 0
// 样例输出：
// 80.5
// 50.0
// 99.9

#include <bits/stdc++.h>
using namespace std;

const int H = 101, A = 1001;  // 身高减掉 100，是 0 到 100；活泼度乘 10，是 0 到 1000

// 外面一棵线段树，管身高。它的每一格，都有自己的一棵线段树，管活泼度
int mx[H * 4][A * 4];  // mx[i][j]：外面第 i 格的那棵树，它的第 j 格里，缘分最大是多少。-1 表示没有人

// 外面第 i 格的那棵树里，活泼度 a 这里，来了一个缘分 v
void innerAdd(int i, int j, int l, int r, int a, int v) {
    mx[i][j] = max(mx[i][j], v);  // 人只会来，不会走，最大的只会变大。路过的时候，直接比一下就行
    if (l == r) return;
    int mid = (l + r) / 2;
    if (a <= mid) innerAdd(i, j * 2, l, mid, a, v);
    else innerAdd(i, j * 2 + 1, mid + 1, r, a, v);
}

int innerAsk(int i, int j, int l, int r, int a1, int a2) {
    if (a1 <= l && r <= a2) return mx[i][j];
    int mid = (l + r) / 2, ans = -1;
    if (a1 <= mid) ans = max(ans, innerAsk(i, j * 2, l, mid, a1, a2));
    if (a2 > mid) ans = max(ans, innerAsk(i, j * 2 + 1, mid + 1, r, a1, a2));
    return ans;
}

// 外面管着身高 h 的格子，有七八个，每一个的树里都要放一份
void outerAdd(int i, int l, int r, int h, int a, int v) {
    innerAdd(i, 1, 0, A - 1, a, v);
    if (l == r) return;
    int mid = (l + r) / 2;
    if (h <= mid) outerAdd(i * 2, l, mid, h, a, v);
    else outerAdd(i * 2 + 1, mid + 1, r, h, a, v);
}

int outerAsk(int i, int l, int r, int h1, int h2, int a1, int a2) {
    if (h1 <= l && r <= h2) return innerAsk(i, 1, 0, A - 1, a1, a2);  // 这一格的身高都行，去它的树里问活泼度
    int mid = (l + r) / 2, ans = -1;
    if (h1 <= mid) ans = max(ans, outerAsk(i * 2, l, mid, h1, h2, a1, a2));
    if (h2 > mid) ans = max(ans, outerAsk(i * 2 + 1, mid + 1, r, h1, h2, a1, a2));
    return ans;
}

// 读一个数，乘 10 变成整数。小数在电脑里可能差一点点，加上 0.5 再去掉零头，就不会少 1
int readTen() {
    double x;
    cin >> x;
    return int(x * 10 + 0.5);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    while (cin >> m && m) {
        memset(mx, -1, sizeof(mx));  // 每一组都要从头开始
        while (m--) {
            char op;
            cin >> op;
            if (op == 'I') {
                int h = readTen() / 10 - 100, a = readTen(), v = readTen();
                outerAdd(1, 0, H - 1, h, a, v);
            } else {
                int h1 = readTen() / 10 - 100, h2 = readTen() / 10 - 100;
                int a1 = readTen(), a2 = readTen();
                if (h1 > h2) swap(h1, h2);
                if (a1 > a2) swap(a1, a2);
                int ans = outerAsk(1, 0, H - 1, h1, h2, a1, a2);
                if (ans < 0) cout << "-1\n";
                else cout << ans / 10 << "." << ans % 10 << "\n";
            }
        }
    }
    return 0;
}
