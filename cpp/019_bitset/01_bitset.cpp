// 位图：用 1 个二进制位表示一个数在不在集合里
// 对应原库：class032/Code01_Bitset.java
//
// 输入：无，main 里是对数器，直接运行即可
// 输出：测试通过 / 出错

#include <bits/stdc++.h>
using namespace std;

const int N = 1000;  // 支持的数字范围是 0 ~ N-1

// 一个 unsigned 有 32 位，能管 32 个数字。需要几个？N / 32 向上取整。
// 向上取整的固定写法：(a + b - 1) / b，这里就是 (N + 31) / 32
unsigned bits_[(N + 31) / 32];

// 数字 x 在哪？第 x/32 个整数，这个整数的第 x%32 位。
// 就像找座位：每排 32 个座位，x/32 是第几排，x%32 是这一排的第几个
void add(int x) { bits_[x / 32] |= 1u << (x % 32); }       // 或 1：这一位一定变成 1
void remove_(int x) { bits_[x / 32] &= ~(1u << (x % 32)); }  // 与 0：这一位一定变成 0，其他位与 1 不变
void reverse_(int x) { bits_[x / 32] ^= 1u << (x % 32); }    // 异或 1：0 变 1，1 变 0
bool contains(int x) { return (bits_[x / 32] >> (x % 32)) & 1; }
// 为什么用 1u 和 unsigned？第 31 位对 int 来说是符号位，用无符号数就不用操心符号

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int main() {
    // 对数器：同样的操作，位图做一遍，标准库的 set 也做一遍，最后比较结果
    const int TIMES = 100000;
    set<int> st;
    for (int t = 0; t < TIMES; t++) {
        int op = rng() % 3, x = rng() % N;
        if (op == 0) {
            add(x);
            st.insert(x);
        } else if (op == 1) {
            remove_(x);
            st.erase(x);
        } else {
            reverse_(x);
            if (st.count(x)) st.erase(x);
            else st.insert(x);
        }
        // 每一步操作之后，马上检查刚刚动过的这个数
        if (contains(x) != (bool)st.count(x)) {
            cout << "出错了！操作 " << op << "，数字 " << x << "\n";
            return 0;
        }
    }
    // 最后再完整检查一遍，防止操作 x 时误改了别的数
    for (int x = 0; x < N; x++) {
        if (contains(x) != (bool)st.count(x)) {
            cout << "出错了！数字 " << x << "\n";
            return 0;
        }
    }
    cout << "测试通过，共 " << TIMES << " 次操作\n";
    cout << "存 " << N << " 个数字，位图用了 " << sizeof(bits_) << " 字节，int 数组要 "
         << N * sizeof(int) << " 字节\n";
    return 0;
}
