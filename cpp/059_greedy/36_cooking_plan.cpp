// n 种食材，第 i 种要做 c 分钟，在第 t 分钟做完，得到 a - t * b 分。一次只能做一种，一共 T 分钟，不用全做，最多得多少分
// 对应原库：class094/Code06_CookingPlan.java
// 测试链接：https://www.luogu.com.cn/problem/P1417 （整个文件直接提交）
//
// 输入：第一行 T n，接下来三行，每行 n 个数，是每种食材的 a、b、c
// 输出：最多得多少分
// 样例输入：
// 5 3
// 15 30 20
// 4 2 1
// 1 2 3
// 样例输出：
// 41

#include <bits/stdc++.h>
using namespace std;

struct Food {
    long long a, b, c;
};

long long bestPlan(vector<Food>& f, int T) {
    // 选好做哪几种以后，按什么顺序做：只看相邻的两个 x、y。
    // 先做 x，y 就要晚 x.c 分钟，少 x.c * y.b 分；先做 y，x 就少 y.c * x.b 分。少得少的，就是更好的顺序
    sort(f.begin(), f.end(), [](const Food& x, const Food& y) { return x.c * y.b < y.c * x.b; });
    // dp[j]：最后一种在第 j 分钟做完，最多得多少分。全设成 0，表示可以先空等一会儿再开始，
    // 空等只会得分更少，所以不影响最大值
    vector<long long> dp(T + 1);
    for (auto& x : f)
        for (int j = T; j >= x.c; j--) dp[j] = max(dp[j], dp[j - x.c] + x.a - j * x.b);
    return *max_element(dp.begin(), dp.end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, n;
    cin >> T >> n;
    vector<Food> f(n);
    for (auto& x : f) cin >> x.a;
    for (auto& x : f) cin >> x.b;
    for (auto& x : f) cin >> x.c;
    cout << bestPlan(f, T) << "\n";
    return 0;
}
