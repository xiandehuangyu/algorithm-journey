// 对数器：用"一定对的笨办法"去验证"可能写错的好办法"
// 对应原库：class005/Validator.java
//
// 输入：无，直接运行
// 输出：全部一致就输出"测试通过"；一旦不一致，打印出错的那组数据
//
// 建议动手试一次：把某个排序故意改错（比如 end > 0 改成 end > 1），看看对数器怎么抓到它

#include <bits/stdc++.h>
using namespace std;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// 返回 [l, r] 上等概率的随机整数。这个小函数在对数器里到处都用
int rnd(int l, int r) { return l + rng() % (r - l + 1); }

void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[minIdx]) minIdx = j;
        swap(a[i], a[minIdx]);
    }
}

void bubbleSort(vector<int>& a) {
    for (int end = (int)a.size() - 1; end > 0; end--)
        for (int i = 0; i < end; i++)
            if (a[i] > a[i + 1]) swap(a[i], a[i + 1]);
}

void insertionSort(vector<int>& a) {
    for (int i = 1; i < (int)a.size(); i++)
        for (int j = i - 1; j >= 0 && a[j] > a[j + 1]; j--) swap(a[j], a[j + 1]);
}
// 上面 a.size() 前面为什么要转成 int？
// size() 返回的是无符号数。空数组时 a.size() - 1 不是 -1，而是一个超大的正数，循环会直接越界。

void print(const string& name, const vector<int>& a) {
    cout << name << "：";
    for (int x : a) cout << x << " ";
    cout << "\n";
}

int main() {
    // 三个参数怎么定？
    // 长度和数值都要小：出错时数据短，才方便拿着它一步一步手动调试；
    // 数值小还能制造大量重复值，重复值恰恰是最容易写错的地方。
    // 次数要多：靠数量去碰到各种边界情况。
    const int MAXN = 20, MAXV = 30, TIMES = 50000;

    for (int t = 1; t <= TIMES; t++) {
        // 长度也要随机，并且包含 0 和 1 这种边界
        int n = rnd(0, MAXN);
        vector<int> a(n);
        for (int& x : a) x = rnd(1, MAXV);

        // C++ 的 vector 赋值就是完整复制一份，不用像 Java 那样手写 copyArray
        vector<int> a1 = a, a2 = a, a3 = a, right = a;
        selectionSort(a1);
        bubbleSort(a2);
        insertionSort(a3);
        sort(right.begin(), right.end());  // 标准库的排序当作"正确答案"

        // vector 可以直接用 != 比较内容，不用像 Java 那样手写 sameArray
        if (a1 != right || a2 != right || a3 != right) {
            cout << "第 " << t << " 组出错了！\n";
            print("原数组", a);
            print("选择排序", a1);
            print("冒泡排序", a2);
            print("插入排序", a3);
            print("正确答案", right);
            return 0;  // 抓到一组就停，先把这组调对
        }
    }
    cout << "测试通过，共 " << TIMES << " 组\n";
    return 0;
}
