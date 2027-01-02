// 每个人有两种能力 a 和 b。选两个人，两种能力各算平均值，看比较小的那个，最大能是多少
// 对应原库：class092/Code04_Quiz.java
// 测试链接：https://www.nowcoder.com/practice/2a9089ea7e5b474fa8f688eae76bc050 （整个文件直接提交）
//
// 输入：第一行 n，接下来 n 行，每行一个人的 a 和 b
// 输出：最大是多少，保留一位小数
// 样例输入：
// 4
// 2 2
// 5 4
// 3 6
// 9 1
// 样例输出：
// 4.0

#include <bits/stdc++.h>
using namespace std;

// 返回两个人加起来的值，除以 2 才是平均值
int best(vector<pair<int, int>>& p) {
    // 两种能力差得少的排前面
    auto diff = [](const pair<int, int>& x) { return abs(x.first - x.second); };
    sort(p.begin(), p.end(), [&](const pair<int, int>& x, const pair<int, int>& y) { return diff(x) < diff(y); });
    int maxA = p[0].first, maxB = p[0].second;  // 前面的人里，a 最大是多少，b 最大是多少
    int ans = 0;
    for (int i = 1; i < (int)p.size(); i++) {
        auto [a, b] = p[i];
        // i 和前面的人一组，i 的两种能力差得更多，所以他哪种小，加起来就是哪种小。
        // 只要看小的那种，搭档就选这种能力最大的
        if (a <= b)
            ans = max(ans, a + maxA);
        else
            ans = max(ans, b + maxB);
        maxA = max(maxA, a);
        maxB = max(maxB, b);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        vector<pair<int, int>> p(n);
        for (auto& [a, b] : p) cin >> a >> b;
        cout << fixed << setprecision(1) << best(p) / 2.0 << "\n";
    }
    return 0;
}
