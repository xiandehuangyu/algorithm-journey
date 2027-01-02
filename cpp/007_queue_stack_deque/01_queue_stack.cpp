// 队列和栈：标准库写法 + 竞赛常用的数组写法
// 对应原库：class013/QueueStackAndCircularQueue.java 的 Queue1、Queue2、Stack1、Stack2
//
// 输入：第一行 q，接下来 q 行，每行一个操作：
//   1 x ：把 x 同时放进队列和栈
//   2   ：队列和栈各弹出一个，输出"队列弹出的 栈弹出的"，为空则输出 empty
// 样例输入：
// 6
// 1 10
// 1 20
// 1 30
// 2
// 2
// 2
// 样例输出：
// 10 30
// 20 20
// 30 10
// 可以直观看到：队列先进先出，栈后进先出

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

// 数组队列：l 是队头的位置，r 是下一个空位，有效范围是左闭右开 [l, r)
// 用左闭右开的好处：l == r 就是空，r - l 就是元素个数，都不用加减 1。
// 限制：l、r 只增不减，用过的位置不会重复使用，所以数组大小要 >= "总共放入的次数"。
// 竞赛题的数据范围都是给定的，所以这个限制基本不是问题。
int que[N], l, r;

// 数组栈：top_ 既是元素个数，也是下一个空位。
// 栈的位置弹出后可以重复使用，所以数组大小只要 >= "同时在栈里的最大个数"。
int stk[N], top_;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 标准库版本，用来和数组版对照。对应 Java 的 LinkedList、Stack
    queue<int> q1;
    stack<int> s1;

    int q;
    cin >> q;
    while (q--) {
        int op, x;
        cin >> op;
        if (op == 1) {
            cin >> x;
            que[r++] = x;     // 队列：放到尾巴，r 后移
            stk[top_++] = x;  // 栈：放到顶上
            q1.push(x);
            s1.push(x);
        } else if (l == r) {  // 弹出之前一定先判断空！空的时候弹，数组会越界，标准库会直接崩
            cout << "empty\n";
        } else {
            int fromQue = que[l++];     // 队列：从头拿，l 后移
            int fromStk = stk[--top_];  // 栈：先减再取，因为 top_ 指的是空位
            // 和 Java 不同：C++ 的 pop() 没有返回值，要先 front()/top() 取值，再 pop() 删除
            assert(fromQue == q1.front() && fromStk == s1.top());
            q1.pop();
            s1.pop();
            cout << fromQue << " " << fromStk << "\n";
        }
    }
    return 0;
}
