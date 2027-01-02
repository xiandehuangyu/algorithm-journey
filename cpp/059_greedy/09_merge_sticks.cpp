// n 堆果子（n 根棍子），每次选两堆合并，花的力气是两堆的和。全部合成一堆，最少花多少力气
// 对应原库：class089/Code06_MinimumCostToConnectSticks1.java、class089/Code06_MinimumCostToConnectSticks2.java
// 测试链接：https://www.luogu.com.cn/problem/P1090 （整个文件直接提交）
//          https://leetcode.cn/problems/minimum-cost-to-connect-sticks/ （会员题，一样的题）
//
// 输入：第一行 n，第二行 n 个数
// 输出：最少花多少力气
// 样例输入：
// 4
// 1 8 3 5
// 样例输出：
// 30

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int connectSticks(vector<int>& sticks) {
    priority_queue<int, vector<int>, greater<int>> heap(sticks.begin(), sticks.end());  // 小的在上面
    int ans = 0;
    while (heap.size() > 1) {
        // 每次合并最小的两堆。越早合并的，后面被重复算的次数越多，所以要让小的先合并
        int a = heap.top();
        heap.pop();
        int b = heap.top();
        heap.pop();
        ans += a + b;
        heap.push(a + b);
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
    cout << connectSticks(a) << "\n";
    return 0;
}
