// 问一些兔子：还有几只兔子和你颜色一样？给出它们的回答，森林里最少有几只兔子
// 对应原库：class092/Code02_RabbitsInForest.java
// 测试链接：https://leetcode.cn/problems/rabbits-in-forest/
//
// 输入：第一行 n，第二行 n 个回答
// 输出：最少几只
// 样例输入：
// 5
// 2 2 2 2 1
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int numRabbits(vector<int>& answers) {
    unordered_map<int, int> cnt;  // 每种回答，有几只兔子这么说
    for (int x : answers) cnt[x]++;
    int ans = 0;
    for (auto [x, c] : cnt) {
        int size = x + 1;                   // 回答 x 的，它这种颜色一共 x + 1 只（加上自己）
        int group = (c + size - 1) / size;  // 尽量让它们同一种颜色，c 只要几种颜色，向上取整
        ans += group * size;                // 每种颜色都要凑满
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << numRabbits(a) << "\n";
    return 0;
}
