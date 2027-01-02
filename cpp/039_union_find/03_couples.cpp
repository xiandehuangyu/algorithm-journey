// 2n 个人坐在一排，座位两个两个一组。0 和 1 是情侣，2 和 3 是情侣……
// 每次可以让任意两个人交换座位，最少交换几次，能让每对情侣都坐在同一组
// 对应原库：class056/Code03_CouplesHoldingHands.java
// 测试链接：https://leetcode.cn/problems/couples-holding-hands/
//
// 输入：第一行是人数（偶数，4 到 60）；第二行是每个座位上坐的人的编号
// 输出：最少的交换次数
// 样例输入：
// 6
// 0 2 1 4 3 5
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[35];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int minSwapsCouples(vector<int>& row) {
    int n = row.size() / 2, sets = n;  // sets：现在有几个集合
    for (int i = 0; i < n; i++) fa[i] = i;
    for (int i = 0; i < 2 * n; i += 2) {
        // 编号除以 2，就是第几对情侣。坐在同一组的两个人，把他们各自的情侣合并到一个集合
        int x = find(row[i] / 2), y = find(row[i + 1] / 2);
        if (x != y) fa[x] = y, sets--;
    }
    // 有 c 对情侣互相坐乱的一个集合，要换 c - 1 次。所有集合加起来，就是 n - 集合的个数
    return n - sets;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minSwapsCouples(a) << "\n";
    return 0;
}
