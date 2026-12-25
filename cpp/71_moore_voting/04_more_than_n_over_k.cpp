// n 个数，找出所有出现次数超过 n / k 的数。力扣的这道题，k 是 3
// 对应原库：class116/Code05_MoreThanNK.java
// 测试链接：https://leetcode.cn/problems/majority-element-ii/
//
// 输入：第一行 n 和 k；第二行 n 个数
// 输出：这些数，从小到大。没有就是空的一行
// 样例输入：
// 8 3
// 1 1 2 3 2 1 2 3
// 样例输出：
// 1 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct Item {
    int x, cnt;  // 手里拿着 cnt 个 x。cnt 是 0，就是空位
};
vector<Item> h;

// 来了一个 v
void add(int v) {
    // 一定要先看完手里有没有 v，再去找空位。看到空位就放，同一个数可能会占两个位置
    for (auto& p : h)
        if (p.cnt > 0 && p.x == v) {
            p.cnt++;
            return;
        }
    for (auto& p : h)
        if (p.cnt == 0) {
            p = {v, 1};
            return;
        }
    for (auto& p : h) p.cnt--;  // 手里的 k - 1 种，每种扔一个，加上 v，一共扔掉 k 个都不一样的数
}

vector<int> majority(vector<int>& a, int k) {
    h.assign(k - 1, {0, 0});  // 超过 n / k 的，最多只有 k - 1 个，所以手里最多拿 k - 1 种
    for (int v : a) add(v);
    vector<int> ans;
    // 剩下的只是可能，每一种都要真的数一遍
    for (auto& p : h)
        if (p.cnt > 0 && count(a.begin(), a.end(), p.x) > (int)a.size() / k) ans.push_back(p.x);
    return ans;
}

vector<int> majorityElement(vector<int>& a) {
    return majority(a, 3);
}
// ===== 提交区结束 =====

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    vector<int> ans = majority(a, k);
    sort(ans.begin(), ans.end());
    for (int v : ans) cout << v << " ";
    cout << "\n";
    return 0;
}
