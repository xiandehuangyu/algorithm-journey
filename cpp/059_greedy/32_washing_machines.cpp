// 一排洗衣机，每一步可以选任意几台，每台把一件衣服送到旁边的一台。最少几步，每台的衣服一样多，做不到输出 -1
// 对应原库：class093/Code05_SuperWashingMachines.java
// 测试链接：https://leetcode.cn/problems/super-washing-machines/
//
// 输入：第一行 n，第二行是每台有几件衣服
// 输出：最少几步
// 样例输入：
// 4
// 0 0 11 5
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findMinMoves(vector<int>& machines) {
    int n = machines.size();
    int total = accumulate(machines.begin(), machines.end(), 0);
    if (total % n) return -1;
    int avg = total / n;  // 最后每台都是 avg 件
    int more = 0;         // 从第一台到这一台，一共多出来几件，负的就是少了几件
    int ans = 0;
    for (int x : machines) {
        more += x - avg;
        // 1. 左边多的（少的），都要从这一台和下一台之间过去，一步只能过一件
        // 2. 这一台自己多的，要送出去，一步只能送一件
        ans = max({ans, abs(more), x - avg});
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
    cout << findMinMoves(a) << "\n";
    return 0;
}
