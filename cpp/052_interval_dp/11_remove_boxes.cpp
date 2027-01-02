// 一排有颜色的盒子，每次去掉连续的、颜色一样的 c 个，得 c * c 分，剩下的靠在一起。全部去掉，最多几分
// 对应原库：class077/Code04_RemoveBoxes.java
// 测试链接：https://leetcode.cn/problems/remove-boxes/
//
// 输入：第一行 n，第二行 n 个数，是每个盒子的颜色
// 输出：最多几分
// 样例输入：
// 9
// 1 3 2 2 2 3 4 3 1
// 样例输出：
// 23

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int memo[100][100][100];

// l 到 r 的盒子，l 的左边还紧挨着 k 个和 l 一样颜色的，全部去掉，最多几分
int solve(vector<int>& boxes, int l, int r, int k) {
    if (l > r) return 0;
    int& ans = memo[l][r][k];
    if (ans) return ans;  // 最少也有 1 分，所以 0 就是还没有算过
    // 可能 1：l 和前面的 k 个，现在就去掉
    ans = (k + 1) * (k + 1) + solve(boxes, l + 1, r, 0);
    // 可能 2：先不去掉，等右边同样颜色的 m。把中间的先去掉，它们就和 m 挨在一起了
    for (int m = l + 1; m <= r; m++)
        if (boxes[m] == boxes[l])
            ans = max(ans, solve(boxes, l + 1, m - 1, 0) + solve(boxes, m, r, k + 1));
    return ans;
}

int removeBoxes(vector<int>& boxes) {
    memset(memo, 0, sizeof(memo));  // 力扣会连着测很多组，要清空
    return solve(boxes, 0, (int)boxes.size() - 1, 0);
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> boxes(n);
    for (int& x : boxes) cin >> x;
    cout << removeBoxes(boxes) << "\n";
    return 0;
}
