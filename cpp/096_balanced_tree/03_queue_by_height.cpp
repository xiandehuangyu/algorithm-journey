// n 个人排队。每个人给两个数：h 是身高；k 是前面不比自己矮的，正好有几个人
// 把他们排成一队，让每个人的 k 都对。保证排得出来
// 对应原库：class148/Code02_ReconstructionQueue.java
// 测试链接：https://leetcode.cn/problems/queue-reconstruction-by-height/
//
// 输入：第一行 n。后面 n 行，每行两个数 h k
// 输出：从前到后，每个人一行，打印 h k
// 样例输入：
// 6
// 7 0
// 4 4
// 7 1
// 5 0
// 6 1
// 5 2
// 样例输出：
// 5 0
// 7 0
// 5 2
// 6 1
// 4 4
// 7 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
static const int N = 2005;
int ls[N], rs[N], sz[N], h[N];
int tot;

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + 1;
    h[i] = max(h[ls[i]], h[rs[i]]) + 1;
}

int rotateRight(int i) {
    int l = ls[i];
    ls[i] = rs[l];
    rs[l] = i;
    up(i);
    up(l);
    return l;
}

int rotateLeft(int i) {
    int r = rs[i];
    rs[i] = ls[r];
    ls[r] = i;
    up(i);
    up(r);
    return r;
}

int fix(int i) {
    up(i);
    int l = ls[i], r = rs[i];
    if (h[l] > h[r] + 1) {
        if (h[rs[l]] > h[ls[l]]) ls[i] = rotateLeft(l);
        return rotateRight(i);
    }
    if (h[r] > h[l] + 1) {
        if (h[ls[r]] > h[rs[r]]) rs[i] = rotateRight(r);
        return rotateLeft(i);
    }
    return i;
}

// 在以 i 为头的树里插一个点，让它的前面正好有 k 个。不比大小，只看个数
int insert(int i, int k) {
    if (!i) {
        i = ++tot;
        ls[i] = rs[i] = 0;
        up(i);
        return i;
    }
    if (k <= sz[ls[i]]) ls[i] = insert(ls[i], k);
    else rs[i] = insert(rs[i], k - sz[ls[i]] - 1);  // 左边的和自己，已经在它前面了
    return fix(i);
}

// 从左到右走一遍，就是从前到后的顺序。第 i 个加进来的人，就是 people[i - 1]
void inorder(int i, vector<vector<int>>& people, vector<vector<int>>& ans) {
    if (!i) return;
    inorder(ls[i], people, ans);
    ans.push_back(people[i - 1]);
    inorder(rs[i], people, ans);
}

vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
    // 高的先来，一样高的 k 小的先来。后来的人，都不会让前面的人的 k 变
    sort(people.begin(), people.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[0] != b[0] ? a[0] > b[0] : a[1] < b[1];
    });
    int root = 0;
    tot = ls[0] = rs[0] = sz[0] = h[0] = 0;
    for (auto& p : people) root = insert(root, p[1]);
    vector<vector<int>> ans;
    inorder(root, people, ans);
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> people(n, vector<int>(2));
    for (auto& p : people) cin >> p[0] >> p[1];
    for (auto& p : reconstructQueue(people)) cout << p[0] << " " << p[1] << "\n";
    return 0;
}
