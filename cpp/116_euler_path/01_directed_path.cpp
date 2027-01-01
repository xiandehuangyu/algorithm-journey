// 一张图，n 个点，m 条边，边有方向。随便从哪个点开始，一口气走完所有的边，每条边正好走一次。
// 有好几种走法的，打印最小的：先比第一个点，一样再比第二个点，一直比下去。走不完，就打印 No
// 对应原库：class188/Code01_DirectedEuler1.java、class188/Code01_DirectedEuler2.java
// 测试链接：https://www.luogu.com.cn/problem/P7771
//
// 输入：第一行 n（最大 10 万）、m（最大 20 万）；后面 m 行，每行 u v：一条从 u 到 v 的边
// 输出：一行 m + 1 个数，依次走到哪些点；走不完就打印 No
// 样例输入：
// 4 6
// 1 3
// 2 1
// 4 2
// 3 3
// 1 2
// 3 4
// 样例输出：
// 1 2 1 3 3 4 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m;
vector<int> g[N];  // g[u]：从 u 出去，能走到哪些点
int in[N];         // 有几条边走进来
int cur[N];        // 从 u 出去的边，已经走掉几条了
vector<int> path;  // 走不动的时候才记，所以是倒着的

// 从哪里开始。一定走不完的，返回 0
int findStart() {
    int start = 0, any = 0;
    for (int u = n; u > 0; u--) {  // 从大到小看，留下来的就是最小的
        int d = (int)g[u].size() - in[u];
        if (abs(d) > 1 || (d == 1 && start)) return 0;
        if (d == 1) start = u;  // 出去的多一条，只能从这里开始
        if (!g[u].empty()) any = u;
    }
    // 少一条的点，不用另外数：所有的 d 加起来是 0，多一条的最多一个，少一条的也就最多一个
    return start ? start : any;
}

void walk(int s) {
    vector<int> st = {s};  // 手里的路，从 s 走到 st.back()。不用递归：路可能有 20 万步长
    while (!st.empty()) {
        int u = st.back();
        if (cur[u] < (int)g[u].size()) {
            st.push_back(g[u][cur[u]++]);  // 还有路，就往前走
        } else {
            path.push_back(u);  // 没有路了，记下来，退一步
            st.pop_back();
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        in[v]++;
    }
    for (int u = 1; u <= n; u++) sort(g[u].begin(), g[u].end());  // 每次先走小的，答案就是最小的
    int s = findStart();
    if (s) walk(s);
    if ((int)path.size() != m + 1) {  // 进出都对，可是图分成了几块，也走不完
        cout << "No\n";
        return 0;
    }
    for (int i = m; i >= 0; i--) cout << path[i] << " \n"[i == 0];
    return 0;
}
