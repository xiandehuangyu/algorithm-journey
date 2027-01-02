// 有两张魔法卷轴，每张可以把连续的一段全部变成 0，可以不用。最后整个数组加起来，最大是多少
// 对应原库：class071/Code03_MagicScrollProbelm.java
// 测试链接：无
//
// 输入：第一行 n（1 到 100000），第二行 n 个数（-10000 到 10000）
// 输出：最大的和
// 样例输入：
// 7
// 3 -5 2 1 -4 -1 6
// 样例输出：
// 12

#include <bits/stdc++.h>
using namespace std;

// best[i]：前 i 个数，最多用一张卷轴，加起来最大是多少
vector<int> oneScroll(vector<int>& a) {
    int n = a.size();
    vector<int> best(n + 1);
    int sum = 0, maxSum = 0;  // 前缀和，和到现在为止最大的前缀和（可以是空的，也就是 0）
    for (int i = 1; i <= n; i++) {
        sum += a[i - 1];
        maxSum = max(maxSum, sum);
        // 第 i 个数没有被卷轴盖住：前面最多用一张，再加上它。
        // 第 i 个数被盖住了：卷轴一直盖到这里，前面剩下的是一个前缀，选最大的
        best[i] = max(best[i - 1] + a[i - 1], maxSum);
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> lft = oneScroll(a);
    reverse(a.begin(), a.end());
    vector<int> rgt = oneScroll(a);  // 反过来算一遍，rgt[i] 就是最后 i 个数的
    int ans = INT_MIN;
    for (int i = 0; i <= n; i++) ans = max(ans, lft[i] + rgt[n - i]);  // 从哪里分开，每种都试一遍
    cout << ans << "\n";
    return 0;
}
