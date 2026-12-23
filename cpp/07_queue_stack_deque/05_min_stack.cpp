// 最小栈：在普通栈的基础上，O(1) 得到当前栈里的最小值
// 对应原库：class015/GetMinStack.java
// 测试链接：https://leetcode.cn/problems/min-stack/
//
// 输入：第一行 q，接下来 q 行：push x / pop / top / getMin（保证不会对空栈操作）
// 输出：每个 top、getMin 的结果占一行
// 样例输入：
// 7
// push -2
// push 0
// push -3
// getMin
// pop
// top
// getMin
// 样例输出：
// -3
// 0
// -2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始（提交时把名字改成 MinStack） =====
struct MinStack1 {
    // 只用一个变量记最小值行不行？不行：最小值被弹走之后，就不知道第二小的是谁了。
    // 所以给每一层都配一个记录：mn 的第 i 层 = data 从底到第 i 层的最小值。
    // 弹出时两个栈一起弹，mn 的栈顶永远对应"当前还剩下的这些数"的最小值。
    stack<int> data, mn;

    void push(int x) {
        data.push(x);
        // 新的最小值 = min(新来的, 之前的最小值)。先判断空，空栈不能取 top
        mn.push(mn.empty() ? x : min(x, mn.top()));
    }
    void pop() { data.pop(), mn.pop(); }
    int top() { return data.top(); }
    int getMin() { return mn.top(); }
};
// ===== 提交区1结束 =====

// ===== 提交区2开始（提交时把名字改成 MinStack） =====
struct MinStack2 {
    // 数组版，思路完全一样，常数更小。
    // 大小要 >= "同时在栈里的最大个数"，题目说操作最多 3 * 10^4 次，开到 30005 一定够
    static const int N = 30005;
    int data[N], mn[N], cnt = 0;

    void push(int x) {
        data[cnt] = x;
        mn[cnt] = cnt == 0 ? x : min(x, mn[cnt - 1]);
        cnt++;
    }
    void pop() { cnt--; }  // 不用清数据，下次 push 会覆盖
    int top() { return data[cnt - 1]; }
    int getMin() { return mn[cnt - 1]; }
};
// ===== 提交区2结束 =====

MinStack2 s2;  // 里面有大数组，放全局，别放在 main 里占栈空间

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    MinStack1 s1;
    while (q--) {
        string op;
        cin >> op;
        if (op == "push") {
            int x;
            cin >> x;
            s1.push(x), s2.push(x);
        } else if (op == "pop") {
            s1.pop(), s2.pop();
        } else if (op == "top") {
            assert(s1.top() == s2.top());  // 两种实现互相验证
            cout << s1.top() << "\n";
        } else {
            assert(s1.getMin() == s2.getMin());
            cout << s1.getMin() << "\n";
        }
    }
    return 0;
}
