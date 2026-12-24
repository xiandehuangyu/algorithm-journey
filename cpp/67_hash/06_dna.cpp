// s 里有几个和 t 一样长的子串，最多改 3 个字符，就能变成 t？
// 对应原库：class105/Code06_DNA.java
// 测试链接：https://www.luogu.com.cn/problem/P3763
//
// 输入：第一行数据组数 T（最多 10）；每组两行，s 和 t，只有 A C G T，最长都是 10^5
// 输出：每组一行，个数
// 样例输入：
// 2
// ACCTACGAAC
// ACGTACGT
// AAAA
// CC
// 样例输出：
// 1
// 3

#include <bits/stdc++.h>
using namespace std;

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;
        int n = s.size(), m = t.size(), ans = 0;
        vector<ull> hs = build(s), ht = build(t);
        for (int i = 0; i + m <= n; i++) {
            int j = 0, diff = 0;  // t 的前 j 个已经看过了，有 diff 个不一样
            while (j < m && diff <= 3) {
                // 从现在的地方往后，最多连着有几个一样？前面一样，短一点的一定也一样，所以可以二分
                int l = 0, r = m - j;
                while (l < r) {
                    int mid = (l + r + 1) / 2;
                    if (get(hs, i + j, i + j + mid) == get(ht, j, j + mid)) l = mid;
                    else r = mid - 1;
                }
                j += l;  // 一样的一大段，一下就跳过去
                if (j < m) {  // 停下来的地方，一定是一个不一样的，改掉它，再往后看
                    diff++;
                    j++;
                }
            }
            if (diff <= 3) ans++;
        }
        cout << ans << "\n";
    }
    return 0;
}
