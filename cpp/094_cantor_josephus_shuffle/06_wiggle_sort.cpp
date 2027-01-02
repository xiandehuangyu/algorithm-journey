// 把 nums 重新排好，要求 nums[0] < nums[1] > nums[2] < nums[3] > ……，保证能排出来。要求 O(n)，而且不能用另外的数组
// 对应原库：class146/Code06_WiggleSortII.java
// 测试链接：https://leetcode.cn/problems/wiggle-sort-ii/
//
// 输入：第一行 n；第二行 n 个数
// 输出：排好以后的，有很多种，打印一种就行
// 样例输入：
// 6
// 1 5 1 1 6 4
// 样例输出：
// 1 6 1 5 1 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 上一题的，一个字都没有改
void shuffleBlock(int* a, int n) {
    while (n > 0) {
        int p = 3;
        while (p * 3 - 1 <= n) p *= 3;
        int len = p - 1, half = len / 2;
        rotate(a + half, a + n / 2, a + n / 2 + half);
        for (int s = 1; s < p; s *= 3) {
            int i = s, x = a[s - 1];
            do {
                i = i * 2 % p;
                swap(x, a[i - 1]);
            } while (i != s);
        }
        a += len;
        n -= len;
    }
}

void wiggleSort(vector<int>& nums) {
    int n = nums.size();
    // 找到排好序以后，正中间的那个数。再分成三段：比它小的、和它一样的、比它大的
    nth_element(nums.begin(), nums.begin() + n / 2, nums.end());
    int mid = nums[n / 2];
    for (int i = 0, l = 0, r = n - 1; i <= r;) {
        if (nums[i] < mid) swap(nums[l++], nums[i++]);
        else if (nums[i] > mid) swap(nums[i], nums[r--]);
        else i++;
    }
    if (n % 2 == 0) {
        // 小的一半在左边，大的一半在右边。洗完是大小大小……，倒过来，就是小大小大……
        shuffleBlock(nums.data(), n);
        reverse(nums.begin(), nums.end());
    } else {
        // 单数个，第一个不动，后面的洗完，正好是大小大小……
        shuffleBlock(nums.data() + 1, n - 1);
    }
}
// ===== 提交区结束 =====

// 写法 2：不用真的洗牌。洗完以后每个位置在哪里，是算得出来的，分三段的时候，直接放到最后的位置上
void wiggleSort2(vector<int>& nums) {
    int n = nums.size(), m = n | 1;  // m：n 或者 n + 1 里，单数的那个
    nth_element(nums.begin(), nums.begin() + n / 2, nums.end());
    int mid = nums[n / 2];
    // 第 0、1、2……个，放在下标 1、3、5……，放完了再放 0、2、4……。先放大的，所以大的都在单数下标
    auto at = [&](int i) -> int& { return nums[(i * 2 + 1) % m]; };
    for (int i = 0, l = 0, r = n - 1; i <= r;) {
        if (at(i) > mid) swap(at(l++), at(i++));
        else if (at(i) < mid) swap(at(i), at(r--));
        else i++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    wiggleSort(nums);
    for (int i = 0; i < n; i++) cout << nums[i] << (i == n - 1 ? "\n" : " ");
    return 0;
}
