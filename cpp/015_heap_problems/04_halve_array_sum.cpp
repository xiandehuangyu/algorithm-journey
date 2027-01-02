// 将数组和减半的最少操作次数
// 对应原库：class027/Code03_MinimumOperationsToHalveArraySum.java
// 测试链接：https://leetcode.cn/problems/minimum-operations-to-halve-array-sum/
//
// 每次操作可以选任意一个数，把它变成原来的一半（可以是小数，之后还能再选它）。
// 问最少几次操作，能让整体的和至少减少一半
//
// 输入：第一行 n，第二行 n 个正整数（n <= 1e5，每个数 <= 1e7，版本 2 的放大倍数是按这个范围算的）
// 输出：最少操作次数
// 样例输入：
// 4
// 5 19 8 1
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始（两个版本选一个，提交时改名为 halveArray） =====

// 版本 1：直接用 double 的大根堆
int halveArray1(vector<int>& nums) {
    // 贪心：每次砍最大的，减得最多。砍完之后它变小了，要放回去和别人重新比，
    // "反复取出最大值，再放回一个新值"正是堆最擅长的事
    priority_queue<double> heap(nums.begin(), nums.end());
    double sum = 0;
    for (int x : nums) sum += x;
    double target = sum / 2, minus = 0;  // minus：已经减掉了多少
    int ans = 0;
    while (minus < target) {
        double cur = heap.top() / 2;
        heap.pop();
        minus += cur;  // 减掉的一半
        heap.push(cur);  // 剩下的一半
        ans++;
    }
    return ans;
}

// 版本 2：把小数变成整数，再加上手写堆。实测和版本 1 差不多快，这里主要是学两个技巧
long long heap[100005];
int sz;

void heapify(int i) {
    int l = i * 2 + 1;
    while (l < sz) {
        int best = l + 1 < sz && heap[l + 1] > heap[l] ? l + 1 : l;
        if (heap[best] <= heap[i]) break;
        swap(heap[best], heap[i]);
        i = best;
        l = i * 2 + 1;
    }
}

int halveArray2(vector<int>& nums) {
    sz = nums.size();
    long long sum = 0;
    for (int i = sz - 1; i >= 0; i--) {
        // 所有数先放大 2^20 倍再除以 2，相当于用整数保留 20 位二进制小数，不用浮点数。
        // 放大之后最大约 1e7 * 1e6 = 1e13，10 万个加起来约 1e18，long long 放得下
        heap[i] = (long long)nums[i] << 20;
        sum += heap[i];
        heapify(i);  // 从下往上建堆，O(n)
    }
    long long target = sum / 2, minus = 0;
    int ans = 0;
    while (minus < target) {
        // 只改堆顶，不用先弹出再加入：堆顶变小了，向下调整一次就好，省掉一次 pop + push
        heap[0] /= 2;
        minus += heap[0];
        heapify(0);
        ans++;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int r1 = halveArray1(a), r2 = halveArray2(a);
    assert(r1 == r2);  // 两种实现互相验证
    cout << r1 << "\n";
    return 0;
}
