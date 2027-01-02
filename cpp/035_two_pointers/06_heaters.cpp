// 一条直线上有一些房屋和一些供暖器，所有供暖器的半径都一样。要让每个房屋都能取暖，半径最小是多少
// 对应原库：class050/Code06_Heaters.java
// 测试链接：https://leetcode.cn/problems/heaters/
//
// 输入：第一行 n m；第二行 n 个房屋的位置；第三行 m 个供暖器的位置（1 <= n, m <= 3e4，位置 <= 1e9，没有排好序）
// 输出：最小的半径
// 样例输入：
// 4 2
// 1 2 3 4
// 1 4
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findRadius(vector<int>& houses, vector<int>& heaters) {
    sort(houses.begin(), houses.end());
    sort(heaters.begin(), heaters.end());
    int ans = 0, j = 0, m = heaters.size();
    for (int x : houses) {
        // 下一个供暖器更近，就换成下一个。j 不用退回去：房屋往右走，最近的供暖器也只会往右走。
        // 一样近时也必须换（用 >= 而不是 >）：供暖器的位置可能重复，不换的话，会一直卡在重复的地方，看不到后面更近的
        while (j + 1 < m && abs(heaters[j] - x) >= abs(heaters[j + 1] - x)) j++;
        ans = max(ans, abs(heaters[j] - x));  // 每个房屋都用最近的，半径由最远的那一家决定
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    cout << findRadius(a, b) << "\n";
    return 0;
}
