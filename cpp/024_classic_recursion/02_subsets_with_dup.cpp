// 数组里可能有重复的数，返回所有不重复的组合（不考虑顺序，[1,2] 和 [2,1] 算同一个）
// 对应原库：class038/Code02_Combinations.java
// 测试链接：https://leetcode.cn/problems/subsets-ii/
//
// 输入：第一行 n，第二行 n 个整数
// 输出：第一行是组合的个数，接下来每行一个，空的组合输出 (空)
// 样例输入：
// 3
// 1 2 2
// 样例输出：
// 6
// (空)
// 2
// 2 2
// 1
// 1 2
// 1 2 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<vector<int>> ans;
vector<int> path;

// 来到 i 位置，i 是某一种数的第一个。这一种数要几个，一次性决定
void f(vector<int>& a, int i) {
    int n = a.size();
    if (i == n) {
        ans.push_back(path);
        return;
    }
    int j = i;
    while (j < n && a[j] == a[i]) j++;  // a[i..j-1] 都是同一种数，下一种从 j 开始
    // 为什么一次决定一种，而不是一个：
    // 一个一个地决定，"要第一个 2、不要第二个"和"不要第一个 2、要第二个"会得到同样的 [2]，就重复了。
    // 只决定"要几个 2"，每个数量只有一种情况，天然没有重复，也就不用 set 去重
    f(a, j);  // 要 0 个
    for (int k = i; k < j; k++) {
        path.push_back(a[k]);  // 要 1 个、2 个、3 个……每次多放一个，再往后走
        f(a, j);
    }
    path.resize(path.size() - (j - i));  // 恢复现场：一共放了 j - i 个，全部拿掉
}

vector<vector<int>> subsetsWithDup(vector<int>& nums) {
    ans.clear(), path.clear();
    sort(nums.begin(), nums.end());  // 排序是为了让相同的数挨在一起，不是为了大小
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
    auto res = subsetsWithDup(a);
    cout << res.size() << "\n";
    for (auto& v : res) {
        if (v.empty()) cout << "(空)";
        for (int x : v) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
