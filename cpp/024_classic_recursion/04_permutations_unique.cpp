// 可能有重复数字的全排列，结果要去重
// 对应原库：class038/Code04_PermutationWithoutRepetition.java
// 测试链接：https://leetcode.cn/problems/permutations-ii/
//
// 输入：第一行 n，第二行 n 个整数
// 输出：第一行是排列的个数，接下来每行一个
// 样例输入：
// 3
// 1 1 2
// 样例输出：
// 3
// 1 1 2
// 1 2 1
// 2 1 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<vector<int>> ans;

void f(vector<int>& a, int i) {
    if (i == (int)a.size()) {
        ans.push_back(a);
        return;
    }
    // 记录哪些数已经来过 i 位置。
    // 必须是局部变量：每一层递归、每一次来到 i，都要重新开始记，不能共用
    set<int> seen;
    for (int j = i; j < (int)a.size(); j++) {
        // 同样的数来到 i 位置，后面能排出的结果完全一样，所以跳过。
        // 提前跳过，比先生成全部排列、最后再去重快得多：整个分支都不用走了
        if (!seen.insert(a[j]).second) continue;  // insert 的返回值里，second 表示是不是第一次插入
        swap(a[i], a[j]);
        f(a, i + 1);
        swap(a[i], a[j]);
    }
}

vector<vector<int>> permuteUnique(vector<int>& nums) {
    ans.clear();
    f(nums, 0);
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
    auto res = permuteUnique(a);
    cout << res.size() << "\n";
    for (auto& v : res) {
        for (int x : v) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
