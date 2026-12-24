// 1 到 n 的两个排列，最长公共子序列多长。n 最大 10 万
// 对应原库：class087/Code03_PermutationLCS.java
// 测试链接：https://www.luogu.com.cn/problem/P1439 （整个文件直接提交）
//
// 输入：第一行 n，接下来两行，每行一个排列
// 输出：最长公共子序列的长度
// 样例输入：
// 5
// 3 2 1 4 5
// 1 2 3 4 5
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

int pos[100005];  // pos[x]：x 在第一个排列里，是第几个

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> x;
        pos[x] = i;
    }
    // 第二个排列里的每个数，换成它在第一个里的位置。
    // 选出来的数要在两边都按顺序，就是位置一个比一个大，也就是最长递增子序列（第 52 章）
    vector<int> ends;
    for (int i = 0; i < n; i++) {
        cin >> x;
        auto it = lower_bound(ends.begin(), ends.end(), pos[x]);
        if (it == ends.end()) ends.push_back(pos[x]);
        else *it = pos[x];
    }
    cout << ends.size() << "\n";
    return 0;
}
