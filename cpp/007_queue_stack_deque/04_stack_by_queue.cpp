// 用一个队列实现栈
// 对应原库：class014/ConvertQueueAndStack.java 的 MyStack
// 测试链接：https://leetcode.cn/problems/implement-stack-using-queues/
//
// 输入：第一行 q，接下来 q 行：push x / pop / top / empty（保证不会对空栈 pop、top）
// 输出：除 push 外，每个操作的返回值占一行
// 样例输入：
// 6
// push 1
// push 2
// top
// pop
// empty
// pop
// 样例输出：
// 2
// 2
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct MyStack {
    queue<int> q;

    // 目标：让最新来的数永远排在队头，这样出队就等于出栈。
    // 做法：新数先排到队尾，然后让它前面的 n 个人依次出队、重新排到队尾，
    // 新数自然就轮到了队头，而且其他人的相对顺序没有变。
    // 代价：push 是 O(n)，其余操作 O(1)
    void push(int x) {
        int n = q.size();  // 要在放入 x 之前记下来，这才是"它前面有几个人"
        q.push(x);
        while (n--) q.push(q.front()), q.pop();
    }

    int pop() {
        int x = q.front();
        q.pop();
        return x;
    }

    int top() { return q.front(); }
    bool empty() { return q.empty(); }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    MyStack st;
    while (q--) {
        string op;
        cin >> op;
        if (op == "push") {
            int x;
            cin >> x;
            st.push(x);
        } else if (op == "pop") cout << st.pop() << "\n";
        else if (op == "top") cout << st.top() << "\n";
        else cout << st.empty() << "\n";
    }
    return 0;
}
