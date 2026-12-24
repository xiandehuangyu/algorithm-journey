// 一排大楼，每幢从 l 到 r，高 h，可能前后挡着。从远处看，最上面的边线在哪些地方变高或者变低？
// 对应原库：class115/Code02_SkylineLuogu.java、class115/Code02_SkylineLeetcode1.java、class115/Code02_SkylineLeetcode2.java
// 测试链接：https://www.luogu.com.cn/problem/P1904 （整个文件交上去）
// 测试链接：https://leetcode.cn/problems/the-skyline-problem/ （只交提交区）
//
// 输入：每行一幢大楼：l h r，都是小于 10000 的正数，一直到输入结束，最多 5000 幢
// 输出：一行，从左到右，每次变化输出两个数：在哪里，变成多高
// 样例输入：
// 1 4 5
// 2 6 4
// 7 3 9
// 样例输出：
// 1 4 2 6 4 4 5 0 7 3 9 0

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<vector<int>> getSkyline(vector<vector<int>>& a) {  // 每幢是 {l, r, h}
    sort(a.begin(), a.end());                             // 按左边从小到大
    vector<int> xs;
    for (auto& b : a) {
        xs.push_back(b[0]);
        xs.push_back(b[1]);
    }
    sort(xs.begin(), xs.end());        // 高度只会在大楼的左边、右边变化，别的地方不用看
    priority_queue<pair<int, int>> h;  // (高度, 右边在哪里)，最高的在最上面
    vector<vector<int>> ans;
    size_t j = 0;
    for (int x : xs) {
        for (; j < a.size() && a[j][0] <= x; j++) h.push({a[j][2], a[j][1]});
        while (!h.empty() && h.top().second <= x) h.pop();  // 问的是 x 右边一点点有多高。正好到 x 结束的，已经不算了
        int now = h.empty() ? 0 : h.top().first;
        if (ans.empty() || ans.back()[1] != now) ans.push_back({x, now});  // 和刚才不一样高，才是变化
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    vector<vector<int>> a;
    int l, h, r;
    while (cin >> l >> h >> r) a.push_back({l, r, h});
    vector<vector<int>> ans = getSkyline(a);
    for (size_t i = 0; i < ans.size(); i++) cout << (i ? " " : "") << ans[i][0] << " " << ans[i][1];
    cout << "\n";
    return 0;
}
