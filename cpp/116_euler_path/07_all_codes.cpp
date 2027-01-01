// 密码有 n 位，每一位是 0 到 9。写一个最短的字符串，让所有的密码都在里面出现。一样短的，写最小的。
// 就是 06 那道题，k 是 10，只是 n 最大到 6，有 100 万个密码
// 对应原库：class188/Code07_Password1.java、class188/Code07_Password2.java
// 测试链接：https://www.luogu.com.cn/problem/SP1785
// 测试链接：https://www.spoj.com/problems/CODE/
//
// 输入：每行一个 n（1 到 6），最后一行是 0，不用管
// 输出：每个 n 打印一行，就是这个字符串
// 样例输入：
// 1
// 2
// 0
// 样例输出：
// 0123456789
// 00102030405060708091121314151617181922324252627282933435363738394454647484955657585966768697787988990

#include <bits/stdc++.h>
using namespace std;

const int M = 100005;

int cur[M];

string solve(int n) {
    int m = 1;
    for (int i = 1; i < n; i++) m *= 10;
    fill(cur, cur + m, 0);  // 有好几个 n，每次都要清空
    string path;
    vector<pair<int, int>> st = {{0, -1}};  // {走到哪个点，是输哪个数字过来的}。路有 100 万步，不能写成递归
    while (!st.empty()) {
        auto [u, e] = st.back();
        if (cur[u] < 10) {
            int d = cur[u]++;
            st.push_back({(u * 10 + d) % m, d});
        } else {
            if (e >= 0) path += '0' + e;
            st.pop_back();
        }
    }
    path += string(n - 1, '0');
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n && n) cout << solve(n) << "\n";
    return 0;
}
