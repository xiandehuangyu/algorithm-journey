// 汉诺塔：n 个圆盘，从左边的柱子移到右边，每次只能移一个，大的不能压在小的上面。打印步数最少的方案
// 对应原库：class038/Code07_TowerOfHanoi.java
//
// 输入：n
// 输出：第一行是总步数，接下来每行一步
// 样例输入：
// 3
// 样例输出：
// 7
// 移动圆盘 1 从 左 到 右
// 移动圆盘 2 从 左 到 中
// 移动圆盘 1 从 右 到 中
// 移动圆盘 3 从 左 到 右
// 移动圆盘 1 从 中 到 左
// 移动圆盘 2 从 中 到 右
// 移动圆盘 1 从 左 到 右

#include <bits/stdc++.h>
using namespace std;

// 把最上面的 i 个圆盘，从 from 移到 to，other 是剩下的那根柱子
// 参数用 const string&，不复制字符串。递归次数是 2^n，复制就太浪费了
void f(int i, const string& from, const string& to, const string& other) {
    if (i == 0) return;  // 没有圆盘，什么都不用做。原库从 i == 1 开始特判，这样写更短，效果一样
    f(i - 1, from, other, to);  // 1. 上面 i-1 个，先挪到空闲的柱子上，给最大的让路
    cout << "移动圆盘 " << i << " 从 " << from << " 到 " << to << "\n";  // 2. 最大的，一步到位
    f(i - 1, other, to, from);  // 3. 那 i-1 个，再从空闲的柱子挪过来
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cout << (1LL << n) - 1 << "\n";  // 步数是 2^n - 1，推导见讲解
    f(n, "左", "右", "中");
    return 0;
}
