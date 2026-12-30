// n 个城市连成一棵树。要分成几个省，每个省有 b 到 3b 个城市，还要有一个省会（省会可以不在这个省里，也可以管好几个省）。
// 一个省里的每个城市，走到省会，一路上除了省会，都只能经过这个省自己的城市。打印一种分法
// 对应原库：class173/Code07_Royal1.java、class173/Code07_Royal2.java
// 测试链接：https://www.luogu.com.cn/problem/P2325
//
// 输入：第一行 n、b（1 <= b <= n <= 1000）；后面 n - 1 行，每行两个数，一条路两头的城市
// 输出：第一行 k，分成了几个省；第二行 n 个数，每个城市在第几个省；第三行 k 个数，每个省的省会。
//       哪一种分法都可以。同一个例子，题目里打印的是另一种分法
// 样例输入：
// 8 2
// 1 2
// 2 3
// 1 8
// 8 7
// 8 6
// 4 6
// 6 5
// 样例输出：
// 3
// 3 1 1 2 2 3 3 3
// 1 6 8

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int n, b, k;
vector<int> g[N];
int belong[N];   // 每个城市在第几个省
int capital[N];  // 每个省的省会
vector<int> st;  // 还没有省的城市，先放在这里

// 最多 1000 个点，可以递归
void dfs(int u, int fa) {
    int low = st.size();  // 进来的时候，里面已经有几个。那些不是 u 下面的，不能动
    for (int v : g[u]) {
        if (v == fa) continue;
        dfs(v, u);
        if ((int)st.size() - low >= b) {  // 从 u 的孩子们那里，攒够了 b 个，就成立一个省，省会是 u
            capital[++k] = u;
            while ((int)st.size() > low) belong[st.back()] = k, st.pop_back();
        }
    }
    st.push_back(u);  // u 自己最后才放：它是下面那些省的省会，自己归上面管
}

int main() {
    cin >> n >> b;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    dfs(1, 0);
    if (k == 0) capital[++k] = 1;    // 一个省都没有成立，全国就是一个省
    for (int u : st) belong[u] = k;  // 最后剩下的，都给最后成立的那个省
    cout << k << "\n";
    for (int i = 1; i <= n; i++) cout << belong[i] << " \n"[i == n];
    for (int i = 1; i <= k; i++) cout << capital[i] << " \n"[i == k];
    return 0;
}
