// 一排怪兽，要从左到右全部通过。能力一开始是 0，不小于怪兽的能力就能直接过去；
// 也可以花钱贿赂它，它的能力会加到自己身上。最少花多少钱
// 对应原库：class087/Code01_BuyMonster.java
// 测试链接：https://www.nowcoder.com/practice/736e12861f9746ab8ae064d4aae2d5a9 （整个文件直接提交）
//
// 输入：第一行 n，接下来 n 行，每行是一只怪兽的能力 a 和贿赂它要花的钱 b
// 输出：最少花多少钱
// 样例输入：
// 4
// 5 3
// 3 1
// 1 1
// 8 6
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> a, b;  // 下标从 1 开始

// 写法 1：钱当下标，能力当值。钱的总和不大时用
// dp[j]：花的钱不超过 j，通过了前面的怪兽，能力最大是多少。-1 表示过不去
long long byMoney() {
    long long sum = accumulate(b.begin(), b.end(), 0LL);
    vector<long long> dp(sum + 1, 0);  // 还没有遇到怪兽，不管有多少钱，能力都是 0
    for (int i = 1; i <= n; i++)
        for (long long j = sum; j >= 0; j--) {  // 每只怪兽只能贿赂一次，所以钱从大到小
            long long now = dp[j] >= a[i] ? dp[j] : -1;  // 不给钱，能力要够才能过去
            if (j >= b[i] && dp[j - b[i]] >= 0) now = max(now, dp[j - b[i]] + a[i]);
            dp[j] = now;
        }
    for (long long j = 0; j <= sum; j++)
        if (dp[j] >= 0) return j;  // 从小到大，第一个能全部过去的
    return -1;                     // 走不到这里：全部贿赂，一定能过去
}

// 写法 2：能力当下标，钱当值。能力的总和不大时用
// dp[j]：能力正好是 j，通过了前面的怪兽，最少花多少钱
long long byPower() {
    const long long INF = LLONG_MAX / 2;  // 除以 2，后面还要加，不会超出范围
    long long sum = accumulate(a.begin(), a.end(), 0LL);
    vector<long long> dp(sum + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; i++)
        for (long long j = sum; j >= 0; j--) {
            // 能力是 j，不到 a[i]：不给钱过不去；给了钱，能力至少是 a[i]。所以两种都不可能
            if (j < a[i]) dp[j] = INF;
            else dp[j] = min(dp[j], dp[j - a[i]] + b[i]);
        }
    return *min_element(dp.begin(), dp.end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    a.resize(n + 1);
    b.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i] >> b[i];
    // 两种写法的答案一样，格子数不一样。哪个的总和小，就拿哪个当下标
    long long sa = accumulate(a.begin(), a.end(), 0LL), sb = accumulate(b.begin(), b.end(), 0LL);
    cout << (sb <= sa ? byMoney() : byPower()) << "\n";
    return 0;
}
