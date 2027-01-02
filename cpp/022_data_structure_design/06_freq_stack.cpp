// 最大频率栈：弹出时，弹出现次数最多的；次数一样多，弹离栈顶最近的（最后放进来的）
// 对应原库：class035/Code06_MaximumFrequencyStack.java
// 测试链接：https://leetcode.cn/problems/maximum-frequency-stack/
//
// 输入：第一行 q；接下来 q 行：push x / pop（保证 pop 时栈不空）
// 输出：每个 pop 输出一行
// 样例输入：
// 10
// push 5
// push 7
// push 5
// push 7
// push 4
// push 5
// pop
// pop
// pop
// pop
// 样例输出：
// 5
// 7
// 5
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct FreqStack {
    unordered_map<int, int> cnt;  // 每个数现在有几个
    vector<vector<int>> level;    // level[i]：第 i + 1 层，按放进来的先后顺序排。一个数第几次出现，就放在第几层

    void push(int val) {
        int c = ++cnt[val];
        // 一个数的次数每次只加 1，所以最多只会多出一层，不会跳着增加
        if (c > (int)level.size()) level.push_back({});
        level[c - 1].push_back(val);
    }

    int pop() {
        // 最高的一层，里面都是次数最多的数；这一层的最后一个，就是其中最晚放进来的
        int val = level.back().back();
        level.back().pop_back();
        if (level.back().empty()) level.pop_back();
        cnt[val]--;
        return val;
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    FreqStack s;
    while (q--) {
        string op;
        int x;
        cin >> op;
        if (op == "push") cin >> x, s.push(x);
        else cout << s.pop() << "\n";
    }
    return 0;
}
