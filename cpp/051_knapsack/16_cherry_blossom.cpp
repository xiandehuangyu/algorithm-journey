// 从时间 1 到时间 2 去看樱花树，每棵看一遍要花一些时间，得到一些美学值，有的最多看几遍，有的可以看无数遍。最大美学值是多少
// 对应原库：class075/Code03_CherryBlossomViewing.java
// 测试链接：https://www.luogu.com.cn/problem/P1833 （整个文件直接提交）
//
// 输入：第一行两个时间和 n，时间的格式是 时:分。接下来 n 行，每行三个数：看一遍的时间、美学值、最多看几遍（0 表示无数遍）
// 输出：最大美学值
// 样例输入：
// 6:50 7:00 3
// 2 1 0
// 3 3 1
// 4 5 4
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int h1, m1, h2, m2, n;
    char colon;  // 用来读掉中间的冒号
    cin >> h1 >> colon >> m1 >> h2 >> colon >> m2 >> n;
    int t = (h2 * 60 + m2) - (h1 * 60 + m1);
    vector<int> dp(t + 1);
    auto once = [&](int w, int v) {  // 01 背包，放进去一个
        for (int j = t; j >= w; j--) dp[j] = max(dp[j], dp[j - w] + v);
    };
    for (int i = 0; i < n; i++) {
        int w, v, c;
        cin >> w >> v >> c;
        if (c == 0) c = t;  // 每遍至少 1 分钟，最多也只能看 t 遍，所以无数遍就是 t 遍
        for (int k = 1; k <= c; k *= 2) {
            once(k * w, k * v);
            c -= k;
        }
        if (c > 0) once(c * w, c * v);
    }
    cout << dp[t] << "\n";
    return 0;
}
