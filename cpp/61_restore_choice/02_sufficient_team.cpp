// 需要一些技能，每个人会其中几种。选最少的人，把需要的技能凑齐，选哪些人
// 对应原库：class086/Code02_SmallestSufficientTeam.java
// 测试链接：https://leetcode.cn/problems/smallest-sufficient-team/
//
// 输入：第一行 n m（几种技能、几个人），第二行 n 种技能，接下来 m 行，每行先是个数，然后是这个人会的技能
// 输出：选的人的编号，从 0 开始，从小到大（有好几种时，任意一种）
// 样例输入：
// 3 3
// java nodejs reactjs
// 1 java
// 1 nodejs
// 2 nodejs reactjs
// 样例输出：
// 0 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
// 写法 1：把每一格从哪里来的记下来
vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
    int n = req_skills.size(), m = people.size();
    unordered_map<string, int> id;  // 技能的编号
    for (int i = 0; i < n; i++) id[req_skills[i]] = i;
    vector<int> has(m);  // has[i]：第 i 个人会哪些技能，用一个整数表示
    for (int i = 0; i < m; i++)
        for (auto& s : people[i])
            if (id.count(s)) has[i] |= 1 << id[s];
    vector<int> dp(1 << n, INT_MAX / 2);        // dp[s]：凑齐了 s 里的技能，最少几个人
    vector<int> who(1 << n), from(1 << n);      // 最后加进来的是谁，加进来之前是什么样
    dp[0] = 0;
    for (int s = 0; s < 1 << n; s++)
        for (int i = 0; i < m; i++) {
            int t = s | has[i];
            if (dp[s] + 1 < dp[t]) {
                dp[t] = dp[s] + 1;
                who[t] = i;  // 更新 dp 的时候，一起更新
                from[t] = s;
            }
        }
    vector<int> ans;
    for (int s = (1 << n) - 1; s > 0; s = from[s]) ans.push_back(who[s]);  // 顺着往回走
    return ans;
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 写法 2：不多记，看着表倒推。提交时把 smallestSufficientTeam2 改名为 smallestSufficientTeam
vector<int> smallestSufficientTeam2(vector<string>& req_skills, vector<vector<string>>& people) {
    int n = req_skills.size(), m = people.size(), full = (1 << n) - 1;
    unordered_map<string, int> id;
    for (int i = 0; i < n; i++) id[req_skills[i]] = i;
    vector<int> has(m);
    for (int i = 0; i < m; i++)
        for (auto& s : people[i])
            if (id.count(s)) has[i] |= 1 << id[s];
    // dp[i][s]：已经有了 s 里的技能，只能从第 i 个人和后面的里选，最少还要几个人
    vector<vector<int>> dp(m + 1, vector<int>(full + 1, INT_MAX / 2));
    dp[m][full] = 0;
    for (int i = m - 1; i >= 0; i--)
        for (int s = 0; s <= full; s++) dp[i][s] = min(dp[i + 1][s], dp[i + 1][s | has[i]] + 1);
    vector<int> ans;
    for (int i = 0, s = 0; i < m; i++)
        if (dp[i][s] != dp[i + 1][s]) {  // 不选 i，得不到这个答案，所以一定是选了
            ans.push_back(i);
            s |= has[i];
        }
    return ans;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> skills(n);
    for (auto& s : skills) cin >> s;
    vector<vector<string>> people(m);
    for (auto& p : people) {
        int k;
        cin >> k;
        p.resize(k);
        for (auto& s : p) cin >> s;
    }
    auto ans = smallestSufficientTeam(skills, people);
    assert(ans.size() == smallestSufficientTeam2(skills, people).size());  // 选的人可以不一样，人数应该一样
    sort(ans.begin(), ans.end());
    for (int x : ans) cout << x << " ";
    cout << "\n";
    return 0;
}
