// 一开始有 n 个问号。印章 stamp 长度是 m，每次盖在连续的 m 格上（不能超出去），后盖的会覆盖先盖的。
// 想盖出 target，给出每次盖章的左端位置，次数不能超过 10 * n。做不到就返回空数组
// 对应原库：class059/Code05_StampingTheSequence.java
// 测试链接：https://leetcode.cn/problems/stamping-the-sequence/
//
// 输入：一行两个单词 stamp target（1 <= stamp 的长度 <= target 的长度 <= 1000）
// 输出：依次盖在哪里；做不到就输出空行。有多种时，输出任意一种都算对
// 样例输入：
// abc ababc
// 样例输出：
// 1 0 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 倒着想：最后一次盖的印章没有被覆盖，一定完整。把它揭掉，这几格变成"什么都行"，再找下一个完整的。
// "位置 p 的印章要等哪几格变成什么都行"就是依赖关系，全部满足了才能揭，所以是拓扑排序
vector<int> movesToStamp(string stamp, string target) {
    int m = stamp.size(), n = target.size();
    vector<int> in(n - m + 1);  // in[p]：印章盖在 p 时，有几格和 target 不一样
    vector<vector<int>> g(n);   // g[i]：第 i 格变成"什么都行"以后，哪些位置的不一样会少一个
    vector<int> q;
    for (int p = 0; p + m <= n; p++) {
        for (int j = 0; j < m; j++)
            if (target[p + j] != stamp[j]) in[p]++, g[p + j].push_back(p);
        if (in[p] == 0) q.push_back(p);
    }
    vector<bool> done(n);  // 第 i 格是不是已经"什么都行"了。同一格会被好几个印章盖到，只能算一次
    for (int k = 0; k < (int)q.size(); k++)
        for (int i = q[k]; i < q[k] + m; i++) {
            if (done[i]) continue;
            done[i] = true;
            for (int p : g[i])
                if (--in[p] == 0) q.push_back(p);
        }
    // 如果能盖出来，每一格最后都会变成"什么都行"，所以每个位置的 in 都会减到 0
    if ((int)q.size() < n - m + 1) return {};
    reverse(q.begin(), q.end());  // 揭的顺序反过来，才是盖的顺序。每个位置最多一次，不会超过 10 * n
    return q;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    cin >> a >> b;
    vector<int> ans = movesToStamp(a, b);
    for (int i = 0; i < (int)ans.size(); i++) cout << (i ? " " : "") << ans[i];
    cout << "\n";
    return 0;
}
