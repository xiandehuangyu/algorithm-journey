// 热搜：不停地有人搜索，任何时候都要能马上说出，搜得最多的前 k 个词
// 对应原库：class107 的讲义（原库没有这个的代码）
// 测试链接：https://leetcode.cn/problems/top-k-frequent-words/ （先全部放进去，再问一次）
//
// 输入：第一行机器的台数 m、k、操作的次数 q；下面 q 行，"+ 词"是有人搜了这个词，"?"是问现在的前 k 个
// 输出：每次问，输出一行：次数多的在前面，一样多的按字典序，不够 k 个就有几个输出几个
// 样例输入：
// 2 2 8
// + cat
// + dog
// + dog
// ?
// + pig
// + pig
// + pig
// ?
// 样例输出：
// dog 2 cat 1
// pig 3 dog 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 一台机器：自己数每个词几次，自己随时留着前 k 名
struct Machine {
    int k;
    unordered_map<string, int> cnt;
    set<pair<int, string>> top;  // 存 (-次数, 词)，这样从小到大排，就是次数多的在前面，一样多的按字典序

    Machine(int k) : k(k) {}

    void add(const string& w) {
        int c = cnt[w]++;
        top.erase({-c, w});  // 如果它本来就在前 k 名里，先拿出来。不在里面的话，什么都不会发生
        top.insert({-(c + 1), w});
        // 每次只有这一个词变多了，所以别的词不可能超过前 k 名，只要把多出来的最后一名去掉
        if ((int)top.size() > k) top.erase(prev(top.end()));
    }
};

vector<string> topKFrequent(vector<string>& words, int k) {
    Machine m(k);
    for (auto& w : words) m.add(w);
    vector<string> ans;
    for (auto& [c, w] : m.top) ans.push_back(w);
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, k, q;
    cin >> m >> k >> q;
    vector<Machine> a(m, Machine(k));
    while (q--) {
        string op, w;
        cin >> op;
        if (op == "+") {
            cin >> w;
            // 一样的词，一定要分给同一台机器，不然次数就分散了，谁都不知道总数
            a[hash<string>()(w) % m].add(w);
        } else {
            // 总的前 k 名，在它自己那台机器上，一定也是前 k 名。所以只要把每台的前 k 名合起来看
            set<pair<int, string>> all;
            for (auto& x : a) all.insert(x.top.begin(), x.top.end());
            int i = 0;
            for (auto& [c, w] : all)
                if (i++ < k) cout << w << " " << -c << " ";
            cout << "\n";
        }
    }
    return 0;
}
