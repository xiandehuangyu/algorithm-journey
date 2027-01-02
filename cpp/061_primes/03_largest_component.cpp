// 有 n 个不同的数。两个数有大于 1 的公因数，就连一条线。连在一起的算一组，最大的一组有几个数
// 对应原库：class097/Code03_PrimeFactors.java 的 largestComponentSize 方法
// 测试链接：https://leetcode.cn/problems/largest-component-size-by-common-factor/
//
// 输入：第一行 n；第二行 n 个不同的数（1 <= n <= 20000，每个数 1 到 100000）
// 输出：最大的一组有几个数
// 样例输入：
// 4
// 4 6 15 35
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[20005], sz[20005];
int owner[100005];  // owner[p]：第一个有质因数 p 的，是第几个数。-1 表示还没有

int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

void unite(int x, int y) {
    x = find(x), y = find(y);
    if (x != y) fa[x] = y, sz[y] += sz[x];
}

int largestComponentSize(vector<int>& nums) {
    int n = nums.size();
    for (int i = 0; i < n; i++) fa[i] = i, sz[i] = 1;
    memset(owner, -1, sizeof(owner));
    for (int i = 0; i < n; i++) {
        // 有公因数 p 的数，全部要在一组。不用两两去连，都和第一个有 p 的数连就行
        auto add = [&](int p) {
            if (owner[p] == -1) owner[p] = i;
            else unite(owner[p], i);
        };
        int x = nums[i];
        for (int p = 2; p * p <= x; p++) {
            if (x % p) continue;
            add(p);
            while (x % p == 0) x /= p;
        }
        if (x > 1) add(x);  // 最后剩下的，也是一个质因数
    }
    return *max_element(sz, sz + n);  // 只有每组的头，sz 才是准的；别的只会更小，不影响最大值
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << largestComponentSize(nums) << "\n";
    return 0;
}
