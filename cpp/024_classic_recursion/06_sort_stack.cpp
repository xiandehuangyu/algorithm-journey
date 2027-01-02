// 只用递归，把一个栈排好序，从栈顶到栈底是从小到大。不能用别的容器
// 对应原库：class038/Code06_SortStackWithRecursive.java
//
// 输入：第一行 n，第二行 n 个整数，按顺序进栈（最后一个在栈顶）
// 输出：排好序之后，从栈顶到栈底
// 样例输入：
// 5
// 3 1 2 3 1
// 样例输出：
// 1 1 2 3 3

#include <bits/stdc++.h>
using namespace std;

// 下面四个函数是同一个套路：弹出一个，存在局部变量里，递归处理剩下的，回来时再放回去

// 栈里有多少个数，不改变栈
int depth(stack<int>& st) {
    if (st.empty()) return 0;
    int x = st.top();
    st.pop();
    int ans = depth(st) + 1;
    st.push(x);
    return ans;
}

// 从栈顶往下 d 个数里，最大的是多少，不改变栈
int maxOf(stack<int>& st, int d) {
    if (d == 0) return INT_MIN;
    int x = st.top();
    st.pop();
    int ans = max(x, maxOf(st, d - 1));
    st.push(x);
    return ans;
}

// 从栈顶往下 d 个数里，mx 出现了几次，不改变栈
int times(stack<int>& st, int d, int mx) {
    if (d == 0) return 0;
    int x = st.top();
    st.pop();
    int ans = times(st, d - 1, mx) + (x == mx);
    st.push(x);
    return ans;
}

// 从栈顶往下 d 个数里，把 k 个 mx 沉到最下面，其他的数顺序不变
void down(stack<int>& st, int d, int mx, int k) {
    if (d == 0) {  // 到最下面了，先把 k 个 mx 放好
        while (k--) st.push(mx);
        return;
    }
    int x = st.top();
    st.pop();
    down(st, d - 1, mx, k);
    if (x != mx) st.push(x);  // mx 已经放在下面了，回来时不再放
}

// 就是选择排序：每次找出最大的，沉到最下面，下面的不用再管
void sortStack(stack<int>& st) {
    int d = depth(st);  // 还没排好的有多少个，都在上面
    while (d > 0) {
        int mx = maxOf(st, d);
        int k = times(st, d, mx);  // 相同的最大值一次全部沉下去，数越重复越快
        down(st, d, mx, k);
        d -= k;
    }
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
    sortStack(st);
    for (; !st.empty(); st.pop()) cout << st.top() << " ";
    cout << "\n";
    return 0;
}
