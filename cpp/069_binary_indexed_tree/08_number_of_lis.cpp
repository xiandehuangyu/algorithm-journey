// 最长的递增子序列（不能相等），一共有几个？位置不一样就算不同的
// 对应原库：class109/Code03_NumberOfLIS.java
// 测试链接：https://leetcode.cn/problems/number-of-longest-increasing-subsequence/
//
// 输入：第一行 n（最大 2000）；第二行 n 个数
// 输出：有几个。力扣上的返回值是 int，所以答案一定放得下
// 样例输入：
// 6
// 1 2 4 3 5 4
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct Node {
    int len = 0;       // 最长有多长
    unsigned cnt = 0;  // 这么长的有几个。答案放得下 int，但是中间算到的，个数可能比答案还大。unsigned 超过了不会出错
};

// 两部分合起来：只要更长的；一样长，个数就加起来
void merge(Node& a, Node b) {
    if (b.len > a.len) a = b;
    else if (b.len == a.len) a.cnt += b.cnt;
}

int findNumberOfLIS(vector<int>& a) {
    vector<int> b = a;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int m = b.size();
    vector<Node> t(m + 1);  // 下标是数值的排名。t[i] 管着一段数值：以它们结尾的，最长多长，有几个
    auto query = [&](int i) {
        Node s;
        for (; i > 0; i -= i & -i) merge(s, t[i]);
        return s;
    };
    for (int v : a) {
        int x = lower_bound(b.begin(), b.end(), v) - b.begin() + 1;
        Node s = query(x - 1);  // 接在比 v 小的数后面，最长多长，有几种接法
        if (s.len == 0) s.cnt = 1;  // 前面没有更小的，自己就是一个
        s.len++;
        for (int i = x; i <= m; i += i & -i) merge(t[i], s);
    }
    return query(m).cnt;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << findNumberOfLIS(a) << "\n";
    return 0;
}
