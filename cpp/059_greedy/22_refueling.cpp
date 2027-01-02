// 开车去 target，走 1 用 1 升油。路上有一些加油站，可以把那里的油全部加上。最少加几次油能到，到不了输出 -1
// 对应原库：class092/Code06_MinimumNumberRefuelingStops.java
// 测试链接：https://leetcode.cn/problems/minimum-number-of-refueling-stops/
//
// 输入：第一行 target、一开始的油、加油站的个数 n，接下来 n 行，每行是位置和油量，位置从小到大
// 输出：最少几次
// 样例输入：
// 100 10 4
// 10 60
// 20 30
// 30 30
// 60 40
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) {
    stations.push_back({target, 0});  // 终点也当成一个加油站，就不用另外处理
    priority_queue<int> heap;         // 已经路过、还没加的加油站，油多的在上面
    long long reach = startFuel;      // 现在的油，最远能开到哪
    int ans = 0;
    for (auto& s : stations) {
        // 到不了这一站，就反悔：前面路过的，挑油最多的那个加
        while (reach < s[0] && !heap.empty()) {
            reach += heap.top();
            heap.pop();
            ans++;
        }
        if (reach < s[0]) return -1;  // 前面的油全加了也到不了
        heap.push(s[1]);              // 到了，先不加，记下来
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int target, start, n;
    cin >> target >> start >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& s : a) cin >> s[0] >> s[1];
    cout << minRefuelStops(target, start, a) << "\n";
    return 0;
}
