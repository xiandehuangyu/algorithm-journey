// 只用递归，把一个栈倒过来，不能用别的容器
// 对应原库：class038/Code05_ReverseStackWithRecursive.java
//
// 输入：第一行 n，第二行 n 个整数，按顺序进栈（最后一个在栈顶）
// 输出：倒过来之后，从栈顶到栈底
// 样例输入：
// 5
// 1 2 3 4 5
// 样例输出：
// 1 2 3 4 5

#include <bits/stdc++.h>
using namespace std;

// 拿走栈底的数并返回它，其他的数顺序不变
// 参数要写成引用 &，否则改的是复印件，外面的栈不会变
int bottomOut(stack<int>& st) {
    int x = st.top();
    st.pop();
    if (st.empty()) return x;  // 拿走之后空了，说明 x 就是栈底
    int last = bottomOut(st);  // x 存在这一层的局部变量里，相当于"用系统栈当容器"
    st.push(x);                // 回来的时候放回去。先进去的后回来，所以顺序不变
    return last;
}

void reverseStack(stack<int>& st) {
    if (st.empty()) return;
    int x = bottomOut(st);  // 拿出栈底
    reverseStack(st);       // 剩下的倒过来
    st.push(x);             // 原来的栈底，变成了新的栈顶
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    stack<int> st;
    while (n--) {
        int x;
        cin >> x;
        st.push(x);
    }
    reverseStack(st);
    for (; !st.empty(); st.pop()) cout << st.top() << " ";
    cout << "\n";
    return 0;
}
