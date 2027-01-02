// 每次操作，选两个位置，一个加 2，另一个减 2。最少几次，nums 里的数和 target 里的数就一样了（顺序可以不一样）
// 对应原库：class092/Code03_MinimumOperationsMakeSimilar.java
// 测试链接：https://leetcode.cn/problems/minimum-number-of-operations-to-make-arrays-similar/
//
// 输入：第一行 n，第二行 nums，第三行 target，保证能做到
// 输出：最少几次
// 样例输入：
// 3
// 8 12 6
// 2 14 10
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long makeSimilar(vector<int>& nums, vector<int>& target) {
    // 加 2 减 2，奇数还是奇数，偶数还是偶数，所以奇数只能变成奇数。奇数放前面，偶数放后面，各自从小到大
    auto cmp = [](int x, int y) { return x % 2 != y % 2 ? x % 2 > y % 2 : x < y; };
    sort(nums.begin(), nums.end(), cmp);
    sort(target.begin(), target.end(), cmp);
    long long sum = 0;
    for (int i = 0; i < (int)nums.size(); i++) sum += abs(nums[i] - target[i]);  // 小的变成小的，大的变成大的
    return sum / 4;  // 每次操作，一个近了 2，另一个也近了 2，一共近了 4
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    cout << makeSimilar(a, b) << "\n";
    return 0;
}
