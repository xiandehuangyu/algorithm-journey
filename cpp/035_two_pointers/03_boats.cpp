// 每艘船最多坐两个人，总重量不能超过 limit。最少要几艘船才能把所有人都运走
// 附加题：如果两个人坐一艘船，重量之和还必须是偶数，最少要几艘
// 对应原库：class050/Code04_BoatsToSavePeople.java
// 测试链接：https://leetcode.cn/problems/boats-to-save-people/
//
// 输入：第一行 n limit；第二行 n 个整数（1 <= n <= 5e4，每个人的体重 <= limit <= 3e4）
// 输出：一行两个数，原题的答案、附加题的答案
// 样例输入：
// 4 5
// 3 5 3 4
// 样例输出：
// 4 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int numRescueBoats(vector<int>& people, int limit) {
    sort(people.begin(), people.end());
    int ans = 0;
    // 每次安排最重的人 r。他能不能和别人一起坐，只需要问最轻的人 l：
    // 和最轻的都不行，那和谁都不行，只能自己坐一艘
    for (int l = 0, r = (int)people.size() - 1; l <= r; r--, ans++) {
        // l == r 时只剩一个人，不用特判：不管 l 动不动，都是加一艘船，然后循环结束
        if (people[l] + people[r] <= limit) l++;
    }
    return ans;
}
// ===== 提交区结束 =====

// 附加题：和是偶数，只能是奇数配奇数，偶数配偶数。分成两组，互不影响，各做一遍
int evenBoats(vector<int>& people, int limit) {
    vector<int> odd, even;
    for (int x : people) (x % 2 ? odd : even).push_back(x);
    return numRescueBoats(odd, limit) + numRescueBoats(even, limit);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, limit;
    cin >> n >> limit;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << numRescueBoats(a, limit) << " " << evenBoats(a, limit) << "\n";
    return 0;
}
