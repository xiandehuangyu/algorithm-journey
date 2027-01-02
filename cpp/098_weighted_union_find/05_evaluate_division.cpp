// 告诉你几个式子，每个是：变量 a ÷ 变量 b = v。再问几个 a ÷ b 是多少
// 算不出来，或者变量从来没有出现过，答案是 -1
// 对应原库：class156/Code05_EvaluateDivision.java
// 测试链接：https://leetcode.cn/problems/evaluate-division/
//
// 输入：第一行 n、q（n 最大 20）。后面 n 行，每行 a、b、v。后面 q 行，每行 a、b
// 输出：每个问题打印一行，保留 5 位小数
// 样例输入：
// 2 5
// a b 2.0
// b c 3.0
// a c
// b a
// a e
// a a
// x x
// 样例输出：
// 6.00000
// 0.50000
// -1.00000
// 1.00000
// -1.00000

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[45];
double mul[45];  // i 是 fa[i] 的几倍，也就是 i ÷ fa[i]

int find(int i) {
    if (fa[i] == i) return i;
    int f = fa[i];
    fa[i] = find(f);
    mul[i] *= mul[f];  // i ÷ 头 = (i ÷ f) × (f ÷ 头)
    return fa[i];
}

vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values,
                            vector<vector<string>>& queries) {
    unordered_map<string, int> id;  // 名字换成编号
    for (auto& e : equations)
        for (auto& name : e)
            if (!id.count(name)) {
                int k = id.size();
                id[name] = k, fa[k] = k, mul[k] = 1;  // 自己是自己的 1 倍，不是 0 倍
            }
    for (int i = 0; i < (int)values.size(); i++) {
        int l = id[equations[i][0]], r = id[equations[i][1]];
        int lf = find(l), rf = find(r);
        if (lf == rf) continue;
        fa[lf] = rf;
        mul[lf] = values[i] * mul[r] / mul[l];  // 题目 1 的加改成乘，减改成除
    }
    vector<double> ans;
    for (auto& e : queries) {
        if (!id.count(e[0]) || !id.count(e[1])) {  // 没有出现过。不能直接写 id[…]，那样会加进去一个新的
            ans.push_back(-1);
            continue;
        }
        int l = id[e[0]], r = id[e[1]];
        ans.push_back(find(l) == find(r) ? mul[l] / mul[r] : -1);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vector<string>> e(n, vector<string>(2)), ask(q, vector<string>(2));
    vector<double> v(n);
    for (int i = 0; i < n; i++) cin >> e[i][0] >> e[i][1] >> v[i];
    for (auto& x : ask) cin >> x[0] >> x[1];
    cout << fixed << setprecision(5);
    for (double x : calcEquation(e, v, ask)) cout << x << "\n";
    return 0;
}
