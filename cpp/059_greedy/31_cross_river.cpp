// n 个人过河，只有一条船，一次最多坐两个人，时间按慢的那个算，船要有人划回来。最少多久全部过河
// 对应原库：class093/Code04_CrossRiver.java
// 测试链接：https://www.luogu.com.cn/problem/P1809 （整个文件直接提交）
//
// 输入：第一行 n，接下来 n 个数，是每个人过河要多久
// 输出：最少多久
// 样例输入：
// 6
// 10
// 1
// 5
// 9
// 4
// 5
// 样例输出：
// 35

#include <bits/stdc++.h>
using namespace std;

// 10 万个人，每人最多 1000 万，加起来超过 int，要用 long long（原库用的 int，数据大时会溢出）
long long minTime(vector<long long>& t) {
    sort(t.begin(), t.end());
    int n = t.size();
    long long ans = 0;
    while (n > 3) {  // 每次把最慢的两个人送过去，有两种办法，选快的
        long long one = t[0] * 2 + t[n - 2] + t[n - 1];  // 最快的人，一个一个地送
        long long two = t[0] + t[1] * 2 + t[n - 1];      // 最慢的两个人一起过，最快的两个人负责把船划回来
        ans += min(one, two);
        n -= 2;
    }
    if (n == 3) return ans + t[0] + t[1] + t[2];  // 最快的人送两次，中间回来一次
    if (n == 2) return ans + t[1];
    return ans + t[0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> t(n);
    for (auto& x : t) cin >> x;
    cout << minTime(t) << "\n";
    return 0;
}
