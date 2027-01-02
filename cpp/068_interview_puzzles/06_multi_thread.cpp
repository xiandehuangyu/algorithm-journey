// 有很多个字符串，每个里面都是用逗号隔开的单词。用很多个线程一起数，每个单词一共出现几次，要尽量快
// 对应原库：class107 的讲义（原库没有这个的代码）
//
// 输入：第一行线程的个数 T 和字符串的个数 n；下面 n 行，每行一个字符串
// 输出：每个单词和它的次数，按字典序
// 样例输入：
// 3 3
// hello,world,have,hello,world
// a,b,a
// world,a
// 样例输出：
// a 3
// b 1
// have 1
// hello 2
// world 3

#include <bits/stdc++.h>
using namespace std;

typedef unordered_map<string, int> Map;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, n;
    cin >> T >> n;
    vector<string> list(n);
    for (auto& s : list) cin >> s;

    // part[t][j]：第一轮的 t 号线程，数出来的单词里，要交给第二轮 j 号线程的
    vector<vector<Map>> part(T, vector<Map>(T));
    vector<Map> res(T);

    // 第一轮：每个线程读自己的那一份，只写自己的表。别人不会碰，所以不用加锁
    auto split = [&](int t) {
        for (int i = t; i < n; i += T) {
            string w;
            stringstream ss(list[i]);
            // 按哈希值决定交给谁。一样的单词，不管是谁数到的，都会交给同一个线程
            while (getline(ss, w, ',')) part[t][hash<string>()(w) % T][w]++;
        }
    };
    // 第二轮：j 号线程，把所有要交给自己的加起来，也只写自己的表，不用加锁
    auto merge = [&](int j) {
        for (int t = 0; t < T; t++)
            for (auto& [w, c] : part[t][j]) res[j][w] += c;
    };

    vector<thread> a;
    for (int t = 0; t < T; t++) a.emplace_back(split, t);
    for (auto& x : a) x.join();  // 等第一轮的全部做完，才能开始第二轮
    a.clear();
    for (int j = 0; j < T; j++) a.emplace_back(merge, j);
    for (auto& x : a) x.join();

    // res 里面，不同的表没有一样的单词，合起来就是答案。这里为了输出好看，再排一下序
    map<string, int> ans;
    for (auto& m : res) ans.insert(m.begin(), m.end());
    for (auto& [w, c] : ans) cout << w << " " << c << "\n";
    return 0;
}
