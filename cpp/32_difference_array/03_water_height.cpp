// 宽度为 m 的湖，一开始水位都是 0。体积为 v 的人在 x 处落水，水位的变化是一条折线：
// 从 x - 3v 的 0 开始，每走一格加 1，到 x - 2v 是 v；再每格减 1，到 x 是 -v；
// 右边和左边对称，到 x + 2v 是 v，到 x + 3v 是 0。n 个人都落水后，输出 1 到 m 每个位置的水位
// 对应原库：class047/Code03_WaterHeight.java
// 测试链接：https://www.luogu.com.cn/problem/P5026
//
// 输入：第一行 n m；接下来 n 行，每行 v x（n, m <= 1e6，1 <= v <= 1e4，1 <= x <= m）
// 输出：一行 m 个数
// 样例输入：
// 2 10
// 2 6
// 3 1
// 样例输出：
// -2 0 0 0 0 0 2 2 2 2

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int M = 1000005;
// 一个人最远影响到 x - 3v 和 x + 3v，超出 1..m 最多 3 万。
// 如果每次都判断有没有越界，四段都要分情况，非常麻烦。
// 所以两边各多开 3 万多，所有下标统一加上 OFF，就永远不会越界了
const int OFF = 30005;
// 原库用的是 int。但是 1e6 个体积 1e4 的人都在同一个位置落水，水位是 -1e10，所以这里用 long long
ll d2[OFF + M + OFF];
int n, m;

// 给 l..r 加上首项 s、末项 e、公差 d 的等差数列
// l = r + 1（一个数都没有）时，四句正好互相抵消，什么也没有改变，所以 v = 1 时不用特判
void add(int l, int r, int s, int e, int d) {
    d2[l + OFF] += s;
    d2[l + 1 + OFF] += d - s;
    d2[r + 1 + OFF] -= d + e;
    d2[r + 2 + OFF] += e;
}

void fall(int v, int x) {
    add(x - 3 * v + 1, x - 2 * v, 1, v, 1);
    add(x - 2 * v + 1, x, v - 1, -v, -1);
    add(x + 1, x + 2 * v, -v + 1, v, 1);
    add(x + 2 * v + 1, x + 3 * v - 1, v - 1, 1, -1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (n--) {
        int v, x;
        cin >> v >> x;
        fall(v, x);
    }
    // 必须从最左边的 0 开始累加，不能从 1 + OFF 开始：左边多出来的那部分，也会影响后面的数
    ll a = 0, b = 0;
    for (int i = 0; i <= m + OFF; i++) {
        a += d2[i];
        b += a;
        if (i > OFF) cout << b << " ";
    }
    cout << "\n";
    return 0;
}
