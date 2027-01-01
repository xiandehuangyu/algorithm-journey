// 给一个多边形的 n 个顶点，绕着边给，可能是顺时针，也可能是逆时针，边不会交叉。里面有几个格点，边上有几个格点
// 对应原库：class140/Code04_Area.java
// 测试链接：https://cses.fi/problemset/task/2193
//
// 输入：第一行 n（3 到 100000），接着 n 行，每行一个顶点 x y，绝对值不超过 10^9
// 输出：里面几个，边上几个
// 样例输入：
// 4
// 1 1
// 5 3
// 3 5
// 1 4
// 样例输出：
// 6 8

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll x[100005], y[100005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    ll edge = 0;     // 边上有几个格点
    __int128 s = 0;  // 面积的 2 倍。最后 long long 放得下，可是加到一半的时候，可能放不下
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;  // 下一个顶点。最后一个的下一个，是第一个
        // 这条边有 gcd + 1 个点，两头的点，会和前后两条边重复，所以每条边只算 gcd 个
        edge += gcd(abs(x[i] - x[j]), abs(y[i] - y[j]));
        s += x[i] * y[j] - x[j] * y[i];  // 原点和这条边，围成的三角形，面积的 2 倍
    }
    if (s < 0) s = -s;  // 顺时针给的，加起来是负数
    // 面积 = 里面的点 + 边上的点 / 2 - 1，两边都乘 2，就没有小数了
    ll in = (s - edge + 2) / 2;
    cout << in << " " << edge << "\n";
    return 0;
}
