// 做个实验，看看哈希函数的特点：一样的输入，输出一样；很像的输入，输出差很多；输出很均匀
// 对应原库：class106/HashFunction.java
//
// 输入：没有
// 输出：几个例子的哈希值，和 1048576 个字符串的统计结果
// 样例输入：
// （没有）
// 样例输出：
// hello1 -> 16872304094968060484
// hello2 -> 5510944125490536088
// hello1 -> 16872304094968060484
// 不同的字符串 1048576 个，不同的哈希值 1048576 个
// 余数 0：81131 个
// 余数 1：80238 个
// 余数 2：80505 个
// 余数 3：80826 个
// 余数 4：80987 个
// 余数 5：80348 个
// 余数 6：80219 个
// 余数 7：80307 个
// 余数 8：81132 个
// 余数 9：80605 个
// 余数 10：80573 个
// 余数 11：80945 个
// 余数 12：80760 个

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

// 原库用的是 Java 自带的 MD5。C++ 没有自带，这里写一个很短的，效果也很好
ull hashValue(const string& s) {
    ull h = 14695981039346656037ULL;  // 这几个大数都是别人试出来的，效果好，不用记
    for (char c : s) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    // 再搅拌一下：把高位的变化带到低位，再乘一个大数，把低位的变化带到高位
    h ^= h >> 32;
    h *= 11400714819323198485ULL;
    h ^= h >> 32;
    return h;
}

int main() {
    for (string s : {"hello1", "hello2", "hello1"}) cout << s << " -> " << hashValue(s) << "\n";
    // 长度是 20，每个字符是 a 或者 b，一共 2^20 = 1048576 个字符串，长得都很像
    int n = 20, m = 13;
    vector<ull> all;
    vector<int> cnt(m);  // 哈希值除以 13 的余数，每一种有几个
    for (int x = 0; x < (1 << n); x++) {
        string s;
        for (int i = 0; i < n; i++) s += (x >> i & 1) ? 'b' : 'a';
        ull h = hashValue(s);
        all.push_back(h);
        cnt[h % m]++;
    }
    sort(all.begin(), all.end());
    cout << "不同的字符串 " << all.size() << " 个，不同的哈希值 " << unique(all.begin(), all.end()) - all.begin() << " 个\n";
    for (int i = 0; i < m; i++) cout << "余数 " << i << "：" << cnt[i] << " 个\n";
    return 0;
}
