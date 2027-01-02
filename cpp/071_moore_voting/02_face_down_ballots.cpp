// 一堆选票，都正面朝下放着，看不到写的是谁。有一台机器，放进去两张，它只会说：写的一样，或者不一样。
// 得票超过一半的人当选。全程不看选票，怎么知道有没有人当选？有的话，找出一张写着当选人的选票，最后再翻开
// 对应原库：class116 的讲义（原库没有这个的代码）
// 测试链接：没有地方可以提交
//
// 输入：第一行 n；第二行 n 个名字，是每张选票上写的。只有 same 函数会去看
// 输出：第一行，翻开第几张，写着谁；没有就是"没有人当选"。第二行，机器用了几次
// 样例输入：
// 7
// A A B C A B A
// 样例输出：
// 第 7 张：A
// 机器用了 10 次

#include <bits/stdc++.h>
using namespace std;

int n, used;
vector<string> name;  // 每张选票上写的是谁。只有机器能看

// 机器：只说一样不一样，不会说写的是谁
bool same(int i, int j) {
    used++;
    return name[i] == name[j];
}

// 返回要翻开哪一张，没有人当选就返回 -1
int elect() {
    int c = 0, hp = 0;  // 手里拿着 hp 张写得一样的选票，第 c 张是其中的一张
    for (int i = 0; i < n; i++) {
        if (hp == 0) {
            c = i;  // 手里空了，直接拿着，不用机器
            hp = 1;
        } else {
            hp += same(c, i) ? 1 : -1;
        }
    }
    int cnt = 1;  // 第 c 张自己，不用机器
    for (int i = 0; i < n; i++)
        if (i != c) cnt += same(c, i);
    return cnt * 2 > n ? c : -1;
}

int main() {
    cin >> n;
    name.resize(n);
    for (auto& s : name) cin >> s;
    int c = elect();
    if (c < 0) cout << "没有人当选\n";
    else cout << "第 " << c + 1 << " 张：" << name[c] << "\n";  // 到最后才翻开
    cout << "机器用了 " << used << " 次\n";
    return 0;
}
