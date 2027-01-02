// 文件太大，内存放不下，怎么从小到大排好？
// 对应原库：class107 的讲义（原库没有这个的代码）
//
// 真的题目：文件 10G，内存 5G。这里用很少的数据，演示怎么做
// 输入：第一行 n 和 k，一共 n 个数，内存里一次只能放 k 个；下面是 n 个数
// 输出：先输出排好序的每一段，再输出最后的结果
// 样例输入：
// 8 3
// 5 2 9 1 7 3 8 4
// 样例输出：
// 2 5 9
// 1 3 7
// 4 8
// 1 2 3 4 5 7 8 9

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<vector<unsigned>> run;  // 真的做的时候，这是硬盘上的很多个小文件
    for (int i = 0; i < n; i += k) {
        vector<unsigned> t(min(k, n - i));  // 只有这个在内存里
        for (auto& x : t) cin >> x;
        sort(t.begin(), t.end());
        run.push_back(t);
    }
    for (auto& t : run) {
        for (unsigned x : t) cout << x << " ";
        cout << "\n";
    }
    // 合并。每一段都已经排好了，所以最小的一定在某一段的最前面。用小根堆，马上知道是哪一段的
    typedef pair<unsigned, int> pui;  // 数，它是哪一段的
    priority_queue<pui, vector<pui>, greater<pui>> q;
    vector<size_t> pos(run.size());  // 每一段用到第几个了
    for (int i = 0; i < (int)run.size(); i++) q.push({run[i][0], i});
    while (!q.empty()) {
        auto [x, i] = q.top();
        q.pop();
        cout << x << " ";  // 写进最后的文件，不留在内存里
        if (++pos[i] < run[i].size()) q.push({run[i][pos[i]], i});  // 从哪一段拿走的，就从哪一段补一个
    }
    cout << "\n";
    return 0;
}
