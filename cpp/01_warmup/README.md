# 01 热身：从 Java 到 C++，以及用代码做实验

> 对应原库：`class001`（语言转换）、`class002`（社会实验）

这一章没有新算法，目的是两件事：把 C++ 竞赛代码的"长相"看熟，再体会一下"想不清楚就写代码跑一遍"。

## 文件

| 文件 | 内容 |
|---|---|
| [01_language_conversion.cpp](01_language_conversion.cpp) | 同一套排序代码，从 Java 翻译成 C++ |
| [02_experiment.cpp](02_experiment.cpp) | 100 个人随机互相给钱，财富会平均吗？ |

## 一、竞赛代码长什么样

本仓库几乎所有文件都是这个骨架：

```cpp
#include <bits/stdc++.h>   // GCC 的"万能头文件"，一行包含所有标准库
using namespace std;       // 省掉到处写 std::

const int N = 100005;      // 题目说最多 1e5，多开 5 个防止下标越界
int n, a[N];               // 全局数组：自动清零，而且不占栈空间

int main() {
    ios::sync_with_stdio(false);   // 这两行让 cin / cout 变快，原因见第 09 章
    cin.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    // ……算法……
    cout << ans << "\n";
    return 0;
}
```

工程里不提倡全局变量和 `using namespace std`，但竞赛代码只有一两百行，写完就交，追求的是**写得快、不容易错**，所以大家都这么写。

## 二、Java → C++ 对照表

| Java | C++ | 要注意什么 |
|---|---|---|
| `int[] a = new int[n]` | `int a[N]` 或 `vector<int> a(n)` | |
| `long` | `long long` | C++ 的 `long` 在 Windows 上只有 32 位，别用 |
| `a.length` | 自己存的 `n`，或 `a.size()` | `size()` 是无符号数，空的时候 `size() - 1` 会变成超大正数 |
| `null` | `nullptr` | |
| `x >>> 1` | `(unsigned)x >> 1` | C++ 没有 `>>>` |
| `Math.random()` | `mt19937 rng(种子); rng() % n` | Windows 的 `rand()` 最大只有 32767，数据大时不够用 |
| `ArrayList` | `vector` | |
| `LinkedList` 当队列 | `queue` / `deque` | |
| `Stack` | `stack` | C++ 的 `pop()` 不返回值，要先 `top()` |
| `HashMap` / `HashSet` | `unordered_map` / `unordered_set` | |
| `TreeMap` / `TreeSet` | `map` / `set` | |
| `PriorityQueue`（默认小根堆） | `priority_queue`（默认**大**根堆） | 正好相反！ |
| `System.out.println` | `cout << ... << "\n"` | |

## 三、翻译时最容易踩的四个坑

**1. 有符号整数溢出。** Java 规定溢出就"绕回来"，C++ 规定这是**未定义行为**，编译器可以乱来。需要绕回来的效果时，转成 `unsigned` 计算。

**2. 计算顺序不固定。** Java 的 `f() + g()` 一定先算 `f()`；C++ 不保证。如果 `f` 和 `g` 都会改数据，必须分成两句写。第 11 章的归并分治就有这个坑。

**3. 全局变量和标准库重名。** 写了 `using namespace std` 之后，全局变量不要叫 `size`、`count`、`next`、`prev`、`left`、`right`、`data`、`hash`，会报 `reference to 'xxx' is ambiguous`。本仓库里用 `sz`、`cnt`，或者在末尾加下划线，比如 `first_`、`merge_`。

**4. 负数取余。** 两种语言一样，`-7 % 3 = -1`，结果是负的。想要非负结果，写 `(x % mod + mod) % mod`。

## 四、社会实验：随机给钱会变平均吗？

规则：100 个人各有 100 元，每一轮每个有钱的人都随机给别人 1 元。跑 100 万轮。

直觉说"每个人给出 1 元，平均也收到 1 元，应该一直差不多"。实际运行，最穷的只有几块钱，最富的有好几百，**基尼系数大约在 0.43 ~ 0.5 之间**，已经接近贫富差距悬殊的警戒线。

**为什么？** 换个角度想：总共 10000 元分给 100 个人，"每个人都恰好 100 元"只有 **1 种**分法，而"有多有少"的分法有天文数字那么多种。完全随机地变来变去，自然几乎永远停在"有多有少"的状态里。

> 基尼系数 = 所有人两两财富差的绝对值之和 ÷（2 × 人数 × 总财富）。0 是完全平均，越大越不平均。

代码里有一个细节值得学：**每一轮先统一记录谁有钱，再统一给钱**。如果边判断边给，排在后面的人可能刚收到钱就被要求给出去，和"这一轮开始时没钱就不用给"的规则不符。这种"同时发生"的模拟题，都要先把旧状态存下来，再更新。

## 小结

- 思路是通用的，语言只是写法。先看懂思路，再看代码。
- 直觉会骗人，写个模拟跑一下最可靠。第 03 章的"对数器"会把这个想法发扬光大。
