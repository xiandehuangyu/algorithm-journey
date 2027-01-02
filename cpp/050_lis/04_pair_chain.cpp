// 数对 [c, d] 可以接在 [a, b] 后面，要求 b < c。可以按任何顺序选，最多能接几个
// 对应原库：class072/Code04_MaximumLengthOfPairChain.java
// 测试链接：https://leetcode.cn/problems/maximum-length-of-pair-chain/
//
// 输入：第一行 n，接下来 n 行，每行一个数对的左边和右边（左边 < 右边）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 3
// 1 2
// 7 8
// 4 5
// 样例输出：
// 3 3

#include <bits/stdc++.h>
using namespace std;

// 写法 1：和最长递增子序列一样，用 ends
// ===== 提交区1开始 =====
int findLongestChain(vector<vector<int>>& pairs) {
    sort(pairs.begin(), pairs.end());  // 按左边从小到大
    vector<int> ends;                  // ends[i]：接了 i + 1 个，最后一个的右边，最小是多少
    for (auto& e : pairs) {
        // 用左边去找位置，放进去的却是右边
        int p = lower_bound(ends.begin(), ends.end(), e[0]) - ends.begin();
        if (p == (int)ends.size()) ends.push_back(e[1]);
        else ends[p] = min(ends[p], e[1]);  // 放进去的不是用来找位置的数，不一定更小，所以要取 min
    }
    return ends.size();
}
// ===== 提交区1结束 =====

// 写法 2：贪心。提交时把 findLongestChain2 改名为 findLongestChain
// ===== 提交区2开始 =====
int findLongestChain2(vector<vector<int>>& pairs) {
    // 按右边从小到大，能接就接：右边越小，留给后面的地方越多
    sort(pairs.begin(), pairs.end(),
         [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
    int last = INT_MIN, ans = 0;
    for (auto& e : pairs)
        if (last < e[0]) {
            last = e[1];
            ans++;
        }
    return ans;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> pairs(n, vector<int>(2));
    for (auto& e : pairs) cin >> e[0] >> e[1];
    cout << findLongestChain(pairs) << " " << findLongestChain2(pairs) << "\n";
    return 0;
}
