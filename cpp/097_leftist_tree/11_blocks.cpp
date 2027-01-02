// n 盒积木，每块有一个重量。每盒拿一块，加起来是总重量。总重量最小的 k 种拿法，分别是多重？
// 换了任何一块，都算另一种拿法，总重量一样也要重复打印
// 对应原库：class155/Code04_Blocks1.java、class155/Code04_Blocks2.java
// 测试链接：https://www.luogu.com.cn/problem/P2409
//
// 输入：第一行 n、k（n 最大 100，k 最大 10^4）。后面 n 行，每行先是这一盒有几块（最多 100），再是每一块的重量
//       （重量最大 100，保证至少有 k 种拿法）
// 输出：一行 k 个数，从小到大
// 样例输入：
// 3 10
// 4 1 3 4 5
// 3 1 7 9
// 4 1 2 3 5
// 样例输出：
// 3 4 5 5 6 6 7 7 7 7

#include <bits/stdc++.h>
using namespace std;

const int N = 105;
// 一开始不超过 1000 个点。后面每打印一个，删头最多抄 11 个，加一步最多抄 6 个，再加 1 个新的
const int T = 1000 + 10000 * 18;

int a[N][N], cnt[N];

// 堆里的一个点，是"可以走的一步"：第 box 盒，从第 pos 块换成第 pos + 1 块，总重量会多 cost
int box[T], pos[T], cost[T];
int ls[T], rs[T], dist[T], tot;

int newNode(int i, int j) {
    box[++tot] = i, pos[tot] = j, cost[tot] = a[i][j + 1] - a[i][j];
    return tot;
}

int copyNode(int i) {
    box[++tot] = box[i], pos[tot] = pos[i], cost[tot] = cost[i];
    ls[tot] = ls[i], rs[tot] = rs[i], dist[tot] = dist[i];
    return tot;
}

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (cost[i] > cost[j]) swap(i, j);
    i = copyNode(i);  // 同一个堆，会分出两个新的来，所以不能直接改
    rs[i] = merge(rs[i], j);
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    return i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k, sum = 0, root = 0;
    cin >> n >> k;
    dist[0] = -1;
    for (int i = 1; i <= n; i++) {
        cin >> cnt[i];
        for (int j = 1; j <= cnt[i]; j++) cin >> a[i][j];
        sort(a[i] + 1, a[i] + cnt[i] + 1);
        sum += a[i][1];
        if (cnt[i] > 1) root = merge(root, newNode(i, 1));
    }
    cout << sum << " ";  // 每盒都拿最轻的，就是最小的
    // (w, h)：走了 h 的头这一步以后，总重量是 w
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
    if (root) q.push({sum + cost[root], root});
    while (--k) {
        auto [w, h] = q.top();
        q.pop();
        cout << w << " ";
        int rest = merge(ls[h], rs[h]);
        // 一，这一步不走了，这一盒就停在这里，换成堆里下一个便宜的
        if (rest) q.push({w - cost[h] + cost[rest], rest});
        // 二，这一步留着，再走一步。这一盒还能往后换的话，也放进堆里
        int i = box[h], j = pos[h] + 1;
        if (j < cnt[i]) rest = merge(rest, newNode(i, j));
        if (rest) q.push({w + cost[rest], rest});
    }
    cout << "\n";
}
