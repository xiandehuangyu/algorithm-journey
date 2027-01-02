// 一些非负整数，排一个顺序，拼在一起，拼出来的数最大是多少
// 对应原库：class089/Code01_LargestNumber.java
// 测试链接：https://leetcode.cn/problems/largest-number/
//
// 输入：第一行 n，第二行 n 个数
// 输出：最大的数
// 样例输入：
// 5
// 3 30 34 5 9
// 样例输出：
// 9534330

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string largestNumber(vector<int>& nums) {
    vector<string> a;
    for (int x : nums) a.push_back(to_string(x));
    // 谁放在前面，直接拼一下试试。按大小排、按字典序排都不对，比如 3 和 30，330 比 303 大
    sort(a.begin(), a.end(), [](const string& x, const string& y) { return x + y > y + x; });
    if (a[0] == "0") return "0";  // 最前面的都是 0，说明全是 0，不能输出一串 0
    string ans;
    for (auto& x : a) ans += x;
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
    cout << largestNumber(a) << "\n";
    return 0;
}
