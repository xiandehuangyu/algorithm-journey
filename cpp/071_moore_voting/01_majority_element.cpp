// n 个数里，有一个数出现的次数超过 n / 2，把它找出来。没有这样的数，就返回 -1
// 对应原库：class116/Code01_WaterKing.java
// 测试链接：https://leetcode.cn/problems/majority-element/ （这道题保证一定有）
//
// 输入：第一行 n；第二行 n 个数
// 输出：这个数，没有就是 -1
// 样例输入：
// 9
// 3 3 4 2 4 4 2 4 4
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int majorityElement(vector<int>& a) {
    int x = 0, hp = 0;  // 手里拿着 hp 个 x。手里的数，永远都是一样的
    for (int v : a) {
        if (hp == 0) x = v;     // 手里空了，就拿它
        hp += v == x ? 1 : -1;  // 一样，手里多一个；不一样，就和手里的一个一起扔掉
    }
    // 有超过一半的数，就一定是 x。可是也可能根本没有，所以要真的数一遍
    int cnt = count(a.begin(), a.end(), x);
    return cnt > (int)a.size() / 2 ? x : -1;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    cout << majorityElement(a) << "\n";
    return 0;
}
