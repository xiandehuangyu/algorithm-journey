// 怪物往城市走，给出每个的距离和速度。武器一开始就能用，以后每分钟能用一次，一次消灭一个。
// 有怪物走到城市就输了（正好走到时才打也算输）。最多能消灭几个
// 对应原库：class094/Code01_EliminateMaximumMonsters.java
// 测试链接：https://leetcode.cn/problems/eliminate-maximum-number-of-monsters/
//
// 输入：第一行 n，第二行 n 个距离，第三行 n 个速度
// 输出：最多消灭几个
// 样例输入：
// 4
// 6 3 5 4
// 2 3 2 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int eliminateMaximum(vector<int>& dist, vector<int>& speed) {
    int n = dist.size();
    vector<int> t(n);  // 每个怪物，最晚要在第几分钟之前消灭
    // 向上取整：2.5 分钟走到，第 2 分钟打还来得及，第 3 分钟就晚了，所以算 3
    for (int i = 0; i < n; i++) t[i] = (dist[i] + speed[i] - 1) / speed[i];
    sort(t.begin(), t.end());  // 先打最快走到的
    for (int i = 0; i < n; i++)
        if (t[i] <= i) return i;  // 第 i 分钟才轮到它，已经晚了
    return n;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> d(n), s(n);
    for (int& x : d) cin >> x;
    for (int& x : s) cin >> x;
    cout << eliminateMaximum(d, s) << "\n";
    return 0;
}
