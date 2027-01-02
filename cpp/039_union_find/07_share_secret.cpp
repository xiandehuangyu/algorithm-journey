// n 个专家，编号 0 到 n - 1。0 号知道一个秘密，一开始就告诉了 first 号。
// 每场会议有两个人和一个时刻，开会时只要有一个人知道秘密，另一个人马上也知道，并且同一时刻可以继续传给别的会议。
// 最后有哪些人知道秘密
// 对应原库：class057/Code02_FindAllPeopleWithSecret.java
// 测试链接：https://leetcode.cn/problems/find-all-people-with-secret/
//
// 输入：第一行 n m first；接下来 m 行，每行 x y t（2 <= n <= 1e5，1 <= m, t <= 1e5，1 <= first < n）
// 输出：一行，所有知道秘密的人，从小到大
// 样例输入：
// 6 3 1
// 1 2 5
// 2 3 8
// 1 5 10
// 样例输出：
// 0 1 2 3 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[100005];
bool secret[100005];  // 集合的标签，只有代表元素的有意义：这个集合知不知道秘密
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

vector<int> findAllPeople(int n, vector<vector<int>>& meetings, int firstPerson) {
    for (int i = 0; i < n; i++) fa[i] = i, secret[i] = false;
    fa[firstPerson] = 0;
    secret[0] = true;
    sort(meetings.begin(), meetings.end(), [](const vector<int>& a, const vector<int>& b) { return a[2] < b[2]; });
    int m = meetings.size();
    for (int l = 0, r = 0; l < m; l = r) {
        // l 到 r - 1 是同一时刻的会议，必须放在一起处理，不能一场一场来
        while (r < m && meetings[r][2] == meetings[l][2]) r++;
        for (int i = l; i < r; i++) {
            int x = find(meetings[i][0]), y = find(meetings[i][1]);
            if (x != y) fa[x] = y, secret[y] |= secret[x];  // 合并时，标签也要合并
        }
        // 这一刻结束了，还不知道秘密的人要拆开，恢复成自己一个人。
        // 否则以后其中一个人知道了，会让其他人也"知道"，但是他们的会早就开完了
        for (int i = l; i < r; i++)
            for (int k = 0; k < 2; k++) {
                int x = meetings[i][k];
                if (!secret[find(x)]) fa[x] = x;
            }
    }
    vector<int> ans;
    for (int i = 0; i < n; i++)
        if (secret[find(i)]) ans.push_back(i);
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, first;
    cin >> n >> m >> first;
    vector<vector<int>> a(m, vector<int>(3));
    for (auto& v : a) cin >> v[0] >> v[1] >> v[2];
    vector<int> ans = findAllPeople(n, a, first);
    for (int i = 0; i < (int)ans.size(); i++) cout << ans[i] << " \n"[i + 1 == (int)ans.size()];
    return 0;
}
