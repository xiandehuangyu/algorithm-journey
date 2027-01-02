// 没有重复数字的全排列
// 对应原库：class038/Code03_Permutations.java
// 测试链接：https://leetcode.cn/problems/permutations/
//
// 输入：第一行 n，第二行 n 个互不相同的整数
// 输出：n! 行，每行一个排列（写法 1 的顺序）
// 样例输入：
// 3
// 1 2 3
// 样例输出：
// 1 2 3
// 1 3 2
// 2 1 3
// 2 3 1
// 3 2 1
// 3 1 2

#include <bits/stdc++.h>
using namespace std;

// 写法 1：交换。不需要额外的 path 和 used，直接在原数组上做
// ===== 提交区1开始 =====
vector<vector<int>> ans;

// 0..i-1 已经定好了，现在决定 i 位置放谁。候选就是 i 以及后面的所有数
void f(vector<int>& a, int i) {
    if (i == (int)a.size()) {
        ans.push_back(a);
        return;
    }
    for (int j = i; j < (int)a.size(); j++) {
        swap(a[i], a[j]);  // 让 a[j] 来 i 位置。j 从 i 开始：自己和自己换，表示就放原来的
        f(a, i + 1);
        swap(a[i], a[j]);  // 必须换回来，否则下一次循环时，数组已经乱了，会漏掉一些、重复一些
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    ans.clear();
    f(nums, 0);
    return ans;
}
// ===== 提交区1结束 =====

// 写法 2：used 数组标记谁用过了。竞赛里更常用，因为只要数组有序，输出就是字典序（写法 1 不是）
// 提交时改名为 permute
// ===== 提交区2开始 =====
vector<vector<int>> ans2;
vector<int> path;
vector<bool> used;

void g(vector<int>& a) {
    if (path.size() == a.size()) {
        ans2.push_back(path);
        return;
    }
    for (int j = 0; j < (int)a.size(); j++) {
        if (used[j]) continue;
        used[j] = true, path.push_back(a[j]);
        g(a);
        used[j] = false, path.pop_back();  // 改了几个东西，就要恢复几个
    }
}

vector<vector<int>> permute2(vector<int>& nums) {
    ans2.clear(), path.clear();
    used.assign(nums.size(), false);
    g(nums);
    return ans2;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto r1 = permute(a), r2 = permute2(a);
    for (auto& v : r1) {
        for (int x : v) cout << x << " ";
        cout << "\n";
    }

    // 写法 3：C++ 自带的 next_permutation，每次变成字典序的下一个排列。必须从排好序的状态开始
    vector<vector<int>> r3;
    sort(a.begin(), a.end());
    do r3.push_back(a);
    while (next_permutation(a.begin(), a.end()));

    sort(r1.begin(), r1.end()), sort(r2.begin(), r2.end());
    if (r1 != r2 || r1 != r3) cout << "三种写法结果不同，出错了\n";
    return 0;
}
