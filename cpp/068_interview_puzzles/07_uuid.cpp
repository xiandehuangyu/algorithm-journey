// 很多台机器一起发编号，每秒要发很多个，而且永远不能重复
// 对应原库：class107 的讲义（原库没有这个的代码）
//
// 输入：a 个地区，每个地区 b 台机器，每台机器发 c 个编号
// 输出：最前面的 3 个和最后面的 3 个编号；一共几个，不同的几个
// 样例输入：
// 2 3 4
// 样例输出：
// 0-1-1-1
// 0-1-1-2
// 0-1-1-3
// 0-2-3-2
// 0-2-3-3
// 0-2-3-4
// 一共 24 个，不同的 24 个

#include <bits/stdc++.h>
using namespace std;

// 一台机器。它发出去的，都是"自己的编号-第几个"
struct Machine {
    string id;
    long long cnt = 0;

    Machine(string id) : id(id) {}

    // 只用到自己的两个变量，不用问别人，所以很快
    string next() { return id + "-" + to_string(++cnt); }

    // 开一台新机器：发一个编号给它，当作它自己的编号。这个编号以后不会再给别人
    Machine create() { return Machine(next()); }
};

int main() {
    int a, b, c;
    cin >> a >> b >> c;
    vector<string> all;
    Machine root("0");  // 总机器只负责给地区发编号，很少用到
    for (int i = 0; i < a; i++) {
        Machine area = root.create();
        for (int j = 0; j < b; j++) {
            Machine m = area.create();
            for (int k = 0; k < c; k++) all.push_back(m.next());
        }
    }
    int n = all.size();
    for (int i = 0; i < n; i++)
        if (i < 3 || i >= n - 3) cout << all[i] << "\n";
    cout << "一共 " << n << " 个，不同的 " << set<string>(all.begin(), all.end()).size() << " 个\n";
    return 0;
}
