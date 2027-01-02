// 一个 01 串，找两个不同的区间（可以有重叠），0 的个数一样，1 的个数也一样，这两个区间最长是多长
// 对应原库：class091/Code06_LongestSameZerosOnes.java
// 测试链接：无
//
// 输入：一行，一个 01 串
// 输出：最长的长度，找不到输出 0
// 样例输入：
// 01101011
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

int longestSame(const string& s) {
    int ans = 0;
    // 最左边的 c 在 l，最右边的 c 在 r，那么 [l, r-1] 和 [l+1, r] 就是两个满足要求的区间：
    // 中间是一样的，只是一个多了左边的 c，一个多了右边的 c
    for (char c : {'0', '1'})
        if (s.find(c) != string::npos) ans = max(ans, int(s.rfind(c) - s.find(c)));
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << longestSame(s) << "\n";
    return 0;
}
