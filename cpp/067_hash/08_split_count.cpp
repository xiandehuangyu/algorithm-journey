// 一个很大的文件，里面全是字符串，内存放不下。哪个字符串出现的次数最多？这里用很少的数据，演示怎么分组
// 对应原库：class106 的讲义（原库没有这个的代码）
//
// 输入：第一行 n 和 m，有 n 个字符串，分成 m 组；下面是 n 个字符串
// 输出：每组有几个、几种；最后一行是出现最多的字符串，和它的次数（一样多的，输出字典序最小的）
// 样例输入：
// 10 4
// cat dog cat pig cow cat dog ant bee pig
// 样例输出：
// 第 0 组：3 个，2 种
// 第 1 组：3 个，1 种
// 第 2 组：2 个，2 种
// 第 3 组：2 个，1 种
// cat 3

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

ull hashValue(const string& s) {  // 讲解在 07_hash_function.cpp
    ull h = 14695981039346656037ULL;
    for (char c : s) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    h ^= h >> 32;
    h *= 11400714819323198485ULL;
    h ^= h >> 32;
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<string>> file(m);  // 真的做的时候，这是硬盘上的 m 个小文件，不占内存
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        file[hashValue(s) % m].push_back(s);  // 一样的字符串，哈希值一样，一定在同一个文件里
    }
    string best;
    int mx = 0;
    for (int i = 0; i < m; i++) {
        unordered_map<string, int> cnt;  // 每次只数一个文件，数完就清空，内存里只有这一个
        for (auto& s : file[i]) cnt[s]++;
        cout << "第 " << i << " 组：" << file[i].size() << " 个，" << cnt.size() << " 种\n";
        for (auto& [s, c] : cnt)
            if (c > mx || (c == mx && s < best)) {
                mx = c;
                best = s;
            }
    }
    cout << best << " " << mx << "\n";
    return 0;
}
