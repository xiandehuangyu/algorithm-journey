// 有 n 个员工，每人有一个喜欢的人（不是自己）。请一些人围着圆桌坐，每个来的人，喜欢的人都必须坐在他旁边。最多能请几个
// 对应原库：class060/Code04_MaximumEmployeesToBeInvitedToAMeeting.java
// 测试链接：https://leetcode.cn/problems/maximum-employees-to-be-invited-to-a-meeting/
//
// 输入：第一行 n；第二行 n 个数，第 i 个是 i 喜欢的人（编号从 0 开始，2 <= n <= 100000）
// 输出：最多几个人
// 样例输入：
// 4
// 2 2 1 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maximumInvitations(vector<int>& favorite) {
    int n = favorite.size();
    vector<int> in(n), q;
    vector<int> chain(n, 1);  // chain[x]：一个喜欢一个、最后喜欢到 x 的一串人，最多几个（包括 x）
    for (int y : favorite) in[y]++;
    for (int x = 0; x < n; x++)
        if (in[x] == 0) q.push_back(x);
    // 每人只有一条出边，所以每一块里正好有一个环，外面挂着一些链。拓扑排序会把链全部删掉，剩下的就是环
    for (int i = 0; i < (int)q.size(); i++) {
        int x = q[i], y = favorite[x];
        chain[y] = max(chain[y], chain[x] + 1);
        if (--in[y] == 0) q.push_back(y);
    }
    int big = 0, pairs = 0;
    for (int x = 0; x < n; x++) {
        if (in[x] == 0) continue;  // 被删掉了，或者这个环已经数过了
        int len = 0;
        for (int y = x; in[y]; y = favorite[y]) in[y] = 0, len++;
        if (len == 2) pairs += chain[x] + chain[favorite[x]];  // 互相喜欢的两个人，两边还能各接一串，而且可以有好几对
        else big = max(big, len);                              // 3 个人以上的环，正好坐满一圈，别人插不进来
    }
    return max(big, pairs);
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << maximumInvitations(a) << "\n";
    return 0;
}
