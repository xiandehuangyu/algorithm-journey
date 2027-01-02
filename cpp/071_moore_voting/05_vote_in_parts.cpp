// 数太多，一个人数得慢。切成 k 段，交给 k 个人同时做，每个人只交上来两个数。怎么合起来，找出整个数组里超过一半的数？
// 对应原库：class116 的讲义（原库没有这个的代码）
// 测试链接：没有地方可以提交
//
// 输入：第一行 n 和 k；第二行 n 个数。从左到右切成 k 段，每段一样长，除不尽的话，前面几段多一个
// 输出：先是 k 行，每段手里剩下的数和个数；最后一行，超过一半的数，没有就是 -1
// 样例输入：
// 12 3
// 5 5 2 5 2 2 5 2 5 5 5 2
// 样例输出：
// 5 2
// 2 2
// 5 2
// 5

#include <bits/stdc++.h>
using namespace std;

struct Vote {
    int x, hp;  // 不一样的都成对扔掉以后，手里还剩 hp 个 x
};
int n, k;
vector<int> a;

// 一个人做自己的一段 [l, r)，和题目 1 一模一样。不用看别的段，所以 k 个人可以同时做
Vote vote(int l, int r) {
    Vote p = {0, 0};
    for (int i = l; i < r; i++) {
        if (p.hp == 0) p.x = a[i];
        p.hp += a[i] == p.x ? 1 : -1;
    }
    return p;
}

// 两段合起来，就是 p.hp 个 p.x，和 q.hp 个 q.x，再扔一次
Vote merge(Vote p, Vote q) {
    if (p.x == q.x) return {p.x, p.hp + q.hp};
    if (p.hp >= q.hp) return {p.x, p.hp - q.hp};  // 不一样，成对扔掉，多的那一边还有剩
    return {q.x, q.hp - p.hp};
}

int main() {
    cin >> n >> k;
    a.resize(n);
    for (int& v : a) cin >> v;
    vector<int> b(k + 1);  // 第 i 段是 [b[i], b[i + 1])
    for (int i = 0; i < k; i++) b[i + 1] = b[i] + n / k + (i < n % k);
    Vote all = {0, 0};
    for (int i = 0; i < k; i++) {
        Vote p = vote(b[i], b[i + 1]);
        cout << p.x << " " << p.hp << "\n";
        all = merge(all, p);
    }
    // 最后也要真的数一遍。每个人数自己的一段，加起来就行，所以也可以同时做
    int cnt = 0;
    for (int i = 0; i < k; i++) cnt += count(a.begin() + b[i], a.begin() + b[i + 1], all.x);
    cout << (cnt * 2 > n ? all.x : -1) << "\n";
    return 0;
}
