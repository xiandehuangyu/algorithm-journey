// 布隆过滤器：用很少的内存，判断一个网址在不在黑名单里。说"不在"，一定对；说"在"，有很小的可能是错的
// 对应原库：class106 的讲义（原库没有这个的代码）
//
// 输入：n 和 p。黑名单里有 n 个网址，允许出错的比例是 p
// 输出：要多少位、几个哈希函数，和实验的结果
// 样例输入：
// 100000 0.01
// 样例输出：
// 位数 958506，哈希函数 7 个
// 在黑名单里，说不在的：0 个
// 不在黑名单里，说在的：1028 个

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

struct Bloom {
    ull m;             // 一共几位
    int k;             // 一个网址要涂黑几位
    vector<bool> bit;  // vector<bool> 每个只占 1 位，正好省内存

    Bloom(long long n, double p) {
        m = ceil(-n * log(p) / (log(2) * log(2)));
        k = ceil(log(2) * m / n);
        bit.resize(m);
    }

    // 第 i 个哈希函数算出来的位置。不用真的写 k 个函数：
    // 有两个就够了，h1 + i * h2，i 不一样，结果就很不一样
    ull pos(ull h1, ull h2, int i) { return (h1 + i * h2) % m; }

    void add(const string& s) {
        ull h1 = hashValue(s), h2 = hashValue(s + "#");
        for (int i = 0; i < k; i++) bit[pos(h1, h2, i)] = true;
    }

    bool has(const string& s) {
        ull h1 = hashValue(s), h2 = hashValue(s + "#");
        for (int i = 0; i < k; i++)
            if (!bit[pos(h1, h2, i)]) return false;  // 有一位是白的，就一定没有放进来过
        return true;
    }
};

int main() {
    int n;
    double p;
    cin >> n >> p;
    Bloom f(n, p);
    cout << "位数 " << f.m << "，哈希函数 " << f.k << " 个\n";
    for (int i = 0; i < n; i++) f.add("bad.com/" + to_string(i));
    int miss = 0, wrong = 0;
    for (int i = 0; i < n; i++) miss += !f.has("bad.com/" + to_string(i));
    for (int i = 0; i < n; i++) wrong += f.has("good.com/" + to_string(i));
    cout << "在黑名单里，说不在的：" << miss << " 个\n";
    cout << "不在黑名单里，说在的：" << wrong << " 个\n";
    return 0;
}
