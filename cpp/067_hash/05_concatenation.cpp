// 有很多个一样长的单词，可能有重复的。在 s 里找一段，正好是所有单词连在一起（顺序随便，每个用一次）。
// 返回所有这样的开头
// 对应原库：class105/Code05_ConcatenationAllWords.java
// 测试链接：https://leetcode.cn/problems/substring-with-concatenation-of-all-words/
//
// 输入：第一行 s（最长 10000）；第二行单词的个数 m（最大 5000）；第三行 m 个单词，每个一样长，最长 30
// 输出：所有的开头，从小到大；没有就输出空行
// 样例输入：
// ababcdabx
// 3
// ab cd ab
// 样例输出：
// 0 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
typedef unsigned long long ull;  // 到 get 为止都是模板，讲解在 03_substring_hash.cpp
static const ull P = (1ULL << 61) - 1;
ull B = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (P - 1000) + 500;
vector<ull> pw = {1};

ull mul(ull a, ull b) {
    __int128 x = (__int128)a * b;
    ull r = (ull)(x >> 61) + (ull)(x & P);
    return r >= P ? r - P : r;
}

vector<ull> build(const string& s) {
    vector<ull> h(1);
    for (char c : s) h.push_back((mul(h.back(), B) + c) % P);
    while (pw.size() < h.size()) pw.push_back(mul(pw.back(), B));
    return h;
}

ull get(const vector<ull>& h, int l, int r) {
    return (h[r] + P - mul(h[l], pw[r - l])) % P;
}

vector<int> findSubstring(string s, vector<string>& words) {
    int n = s.size(), m = words.size(), len = words[0].size();
    unordered_map<ull, int> id;  // 单词的哈希值 -> 它是几号单词
    vector<int> need;            // need[x]：x 号单词要用几次
    for (auto& w : words) {
        ull x = build(w)[len];
        if (!id.count(x)) {
            id[x] = need.size();
            need.push_back(0);
        }
        need[id[x]]++;
    }
    // a[i]：从 i 开始的 len 个字符，是几号单词，不是单词就是 -1。
    // 不用哈希的话，这一步每个位置都要把 len 个字符看一遍
    vector<ull> h = build(s);
    vector<int> a(n, -1);
    for (int i = 0; i + len <= n; i++) {
        auto it = id.find(get(h, i, i + len));
        if (it != id.end()) a[i] = it->second;
    }
    vector<int> ans;
    // 开头除以 len 余数一样的，放在一组。一组里面，窗口每次往右移一个单词，进一个，出一个
    for (int st = 0; st < len; st++) {
        vector<int> cnt = need;  // 每个单词还差几次，负数就是多了
        int lack = m;            // 一共还差几个
        for (int i = st; i + len <= n; i += len) {
            if (a[i] >= 0 && cnt[a[i]]-- > 0) lack--;  // 进来的，正好是还差的
            int j = i - m * len;
            if (j >= 0 && a[j] >= 0 && cnt[a[j]]++ >= 0) lack++;  // 出去的，不是多出来的
            if (lack == 0) ans.push_back(i - (m - 1) * len);
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    string s;
    int m;
    cin >> s >> m;
    vector<string> words(m);
    for (auto& w : words) cin >> w;
    vector<int> ans = findSubstring(s, words);
    sort(ans.begin(), ans.end());
    for (int x : ans) cout << x << " ";
    cout << "\n";
    return 0;
}
