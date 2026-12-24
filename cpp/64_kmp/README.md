# 64 KMP：字符串匹配

> **对应原库**：`class100`、`class101`
> **需要先会**：[07 栈](../07_queue_stack_deque/README.md)（题目 4）、[23 二叉树](../23_binary_tree_problems/README.md)（题目 2 要把一棵树写成一串）、[56 数位动态规划](../56_digit_dp/README.md)（题目 6）

**学完这一章，你应该能：**

- 在 100 万个字符里，找另一个很长的字符串，从头到尾只走一遍
- 说清楚 next 数组是什么、怎么算、为什么不会漏
- 用 next 数组，看出一个字符串是怎么重复的
- 把同样的办法，搬到栈里、树上、动态规划里

---

## 一、对不上的时候，不用从头再来

在 s = `abababaab` 里找 t = `ababaa`。从第一个位置开始，一个一个比：

```
s: a b a b a b a a b
t: a b a b a a
             ^
```

前 5 个都对上了，第 6 个对不上。

最直接的办法，是把 t 往右挪 1 格，从头再比。但是 s 的前 5 个字符，刚才**已经看过了**，就是 `ababa`。能不能不再看一遍？

挪 1 格，要让 t 开头的 `abab` 对上 `baba`，第一个就不一样。挪 2 格呢？

```
s: a b a b a b a a b
t:     a b a b a a
             ^
```

`aba` 正好对上 `aba`。这 3 个不用再比，直接从刚才对不上的地方接着比。在 s 上，一步都没有退。

不看 s，只看 t，也能知道要挪 2 格：对上的是 `ababa`，它**开头的 3 个**和**结尾的 3 个**，都是 `aba`。

### next 数组

一段字符，既在开头，又在结尾，而且不是全部，就叫 **border**（也叫"公共前后缀"）。

比如 `ababa` 有两个 border：`aba` 和 `a`。开头的 `aba` 和结尾的 `aba` 重叠了一个 a，没有关系。

> **nxt[i]：t 的前 i 个字符，最长的 border 有多长**

t = `ababaa`：

| i | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| 前 i 个 | a | ab | aba | abab | ababa | ababaa |
| 最长的 border | 没有 | 没有 | a | ab | aba | a |
| nxt[i] | 0 | 0 | 1 | 2 | 3 | 1 |

有了它，对不上的时候怎么办，只有一句话：

> 已经对上了 j 个，下一个对不上，就让 **j = nxt[j]**，再比一次。还是对不上，就再跳一次。跳到 0 还对不上，就去看 s 的下一个字符。

代码里叫 `nxt`，不叫 `next`，因为 C++ 自带了一个 `next`，全局变量用这个名字会编译错误。

---

## 二、next 数组怎么算

从左往右算，算后面的时候，前面的都已经好了。

用一个长一点的例子，t = `aabaabaaa`。前 8 个是 `aabaabaa`，最长的 border 有 5 个，是 `aabaa`：

```
i: 0 1 2 3 4 5 6 7 8
t: a a b a a b a a a
   ---------
         ---------
```

现在多了一个 t[8] = a，求前 9 个的。

**能不能接上？** 开头那一段的后面是 t[5] = b，结尾那一段的后面是 t[8] = a。不一样，接不上。如果一样，长度就直接加 1。

**接不上，就换一个短一点的 border**。前 8 个的第二长的 border，有多长？

- 它在整个的开头，所以也在开头那个 `aabaa` 的开头
- 它在整个的结尾，所以也在结尾那个 `aabaa` 的结尾

这两个 `aabaa` 是一样的。所以它就是 `aabaa` 的 border。`aabaa` 有 5 个字符，它最长的 border 是 nxt[5] = 2，**早就算好了**。

```
i: 0 1 2 3 4 5 6 7 8
t: a a b a a b a a a
   ---
               ---
```

开头那一段的后面是 t[2] = b，还是接不上。再跳，nxt[2] = 1。

这次后面是 t[1] = a，接上了。所以 nxt[9] = 1 + 1 = 2。

看出来了吗？这和上一节一模一样，**接不上就 j = nxt[j]**。算 next 数组，就是拿 t 自己和自己对。

### 走一遍

t = `ababaa`。j 是前 i 个的答案，现在加上 t[i]：

| i | t[i] | 原来的 j | 比什么 | nxt[i + 1] |
|---|---|---|---|---|
| 1 | b | 0 | t[0] 是 a，接不上 | 0 |
| 2 | a | 0 | t[0] 是 a，接上 | 1 |
| 3 | b | 1 | t[1] 是 b，接上 | 2 |
| 4 | a | 2 | t[2] 是 a，接上 | 3 |
| 5 | a | 3 | t[3] 是 b，跳到 1；t[1] 是 b，跳到 0；t[0] 是 a，接上 | 1 |

### 代码

```cpp
vector<int> build(const string& t) {
    int m = t.size();
    vector<int> nxt(m + 1);
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && t[i] != t[j]) j = nxt[j];
        if (t[i] == t[j]) j++;
        nxt[i + 1] = j;
    }
    return nxt;
}
```

循环里只有三句：

1. 接不上就跳，一直跳到接得上，或者跳到 0
2. 接上了，长度加 1
3. 记下来

i 从 1 开始，因为只有 1 个字符的时候没有 border，nxt[1] 就是 0。

原库的写法是 `next[0] = -1`，用 -1 表示"没有地方可以跳了"。这里用 `j > 0` 来判断，别的位置都一样。

---

## 三、题目 1：第一次出现在哪里

**题目**：给 s 和 t，求 t 在 s 里第一次出现的位置，从 0 开始数，没有就返回 -1。两个最长都是 1 万。

### 笨办法

每个位置都当开头，一个一个比。最坏的情况，s 是 1 万个 a，t 是 4999 个 a 加一个 b。每个开头都要比 5000 次，才知道不行，一共 2500 万次，能过。

如果 s 有 100 万个字符，t 有 50 万个，就是 2500 亿次。

### 关键想法：先算 next 数组，再走一遍 s

就是前面两节。j 是现在对上了 t 的前几个，s 从左往右，一个字符一个字符地看：

- 对不上，就跳
- 对上了，j 加 1
- j 等于 t 的长度，就找到了

### 走一遍

s = `abababaab`，t = `ababaa`，nxt 从 nxt[1] 开始是 0 0 1 2 3 1。

| i | s[i] | 原来的 j | 比什么 | 现在的 j |
|---|---|---|---|---|
| 0 | a | 0 | t[0] 是 a，对上 | 1 |
| 1 | b | 1 | t[1] 是 b，对上 | 2 |
| 2 | a | 2 | t[2] 是 a，对上 | 3 |
| 3 | b | 3 | t[3] 是 b，对上 | 4 |
| 4 | a | 4 | t[4] 是 a，对上 | 5 |
| 5 | b | 5 | t[5] 是 a，跳到 3；t[3] 是 b，对上 | 4 |
| 6 | a | 4 | t[4] 是 a，对上 | 5 |
| 7 | a | 5 | t[5] 是 a，对上 | **6** |

j = 6，全部对上了。最后一个对上的是 s[7]，所以开头是 7 - 6 + 1 = **2**。

### 核心代码

```cpp
for (int i = 0, j = 0; i < n; i++) {
    while (j > 0 && s[i] != t[j]) j = nxt[j];
    if (s[i] == t[j]) j++;
    if (j == m) return i - m + 1;
}
return -1;
```

和 `build` 几乎一样。那边是 t 和 t 对，这边是 s 和 t 对。

如果要找**全部**的位置，找到以后不要停，写一句 `j = nxt[j]`，接着往下走。不能写 `j = 0`，不然在 `aaa` 里找 `aa`，会漏掉第二个。

### 为什么是对的

**跳的时候，会不会漏掉？** 对上了 j 个，跳到 nxt[j]，就是把 t 往右挪 j - nxt[j] 格。如果挪得更少也能对上，那么这 j 个字符，就有一个更长的 border。但是 nxt[j] 已经是最长的了。所以中间跳过去的那些开头，一个都不行。

**有两层循环，为什么还是快？** 把 j 看成手里的钱。i 每走一步，最多赚 1 块；每跳一次，至少花 1 块；钱不会是负的。所以花的次数，不会超过赚的次数，跳的总次数最多是 n。

**复杂度**：算 next 数组 O(m)，走一遍 s 是 O(n)，一共 O(n + m)。

**现在去写**：[力扣 28](https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/)，对照 [01_kmp.cpp](01_kmp.cpp)。这十几行后面每道题都要用，先写到不用看也能写对。

---

## 四、题目 2：是不是它的子树

**题目**：两棵树 root 和 subRoot。root 里有没有一个节点，从它往下的**整棵树**，和 subRoot 一模一样？root 最多 2000 个节点，subRoot 最多 1000 个。

### 笨办法

root 的每个节点，都和 subRoot 比一次。最多 2000 × 1000 = 200 万次，能过，写起来也短。节点再多就不行了。

### 关键想法：把树写成一串

先序：先写自己，再写左边，再写右边。空的位置也写下来，用 `#` 表示。

```
      3
     / \
    4   5
   / \
  1   2
```

这棵树写成一串，再把 subRoot 也写成一串：

```
root:    3 4 1 # # 2 # # 5 # #
subRoot:   4 1 # # 2 # #
```

一棵子树，总是**连着的一段**，因为要把它全部写完，才会去写别的。所以问题变成了：在第一串里，找第二串。

### 走一遍

上面的例子，第二串在第一串的第 1 个到第 7 个（从 0 开始数），所以有。

如果 root 里的 2，下面还有一个 0，就会变成这样：

```
root:    3 4 1 # # 2 0 # # # 5 # #
```

找不到 `4 1 # # 2 # #` 了。确实，4 往下的整棵树，已经和 subRoot 不一样了。

### 核心代码

```cpp
void serialize(TreeNode* u, vector<int>& a) {
    if (!u) {
        a.push_back(EMPTY);
        return;
    }
    a.push_back(u->val);
    serialize(u->left, a);
    serialize(u->right, a);
}
```

后面的 KMP 和题目 1 一样，只是 `string` 换成了 `vector<int>`。

### 为什么是对的

**空的位置为什么要写？** 1 的左边是 2，和 1 的右边是 2，是两棵不同的树。不写空的，都是 `1 2`。写了就分得清：`1 2 # # #` 和 `1 # 2 # #`。

**找到了一样的一段，就一定是一棵子树吗？** 是的。从一个节点开始写，写到哪里算写完，只看写出来的东西就知道。比如 `4 1 # # 2 # #`，写到最后一个 `#`，4 这棵树就写完了，不可能再多，也不可能更少。两边写的一样，就在同一个地方写完，所以是同一棵树。

**复杂度**：两棵树各走一遍，加上 KMP，O(n + m)。

**现在去写**：[力扣 572](https://leetcode.cn/problems/subtree-of-another-tree/)，对照 [02_subtree.cpp](02_subtree.cpp)。

---

## 五、题目 3：最短的循环节

**题目**：一段信息不停地重复，从中间截出一段，得到长度是 n 的字符串 s。原来的信息，最短有多长？n 最大 100 万。

比如 s = `cabcabca`，它是 `abcabcabcabc` 里的一段，答案是 3。

### 笨办法

信息的长度从 1 开始试。试到长度 p，就检查每个字符，和它前面第 p 个是不是一样。

s 是一长串 a，最后一个是 b，每次都要检查到最后才知道不行，一共大约 5000 亿次。

### 关键想法：挪 p 格，还能对上

每个字符，都和前面第 p 个一样。换一个说法：把 s 往右挪 p 格，重叠的地方全部一样。

```
s: c a b c a b c a
         c a b c a b c a
```

重叠的这一段，是下面的开头，也是上面的结尾，它就是 s 的 border。

border 的长度是 n - p。要 p 最短，就要 border 最长。所以：

> **最短的循环节 = n - nxt[n]**

### 走一遍

s = `cabcabca`：

| i | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| s 的第 i 个 | c | a | b | c | a | b | c | a |
| nxt[i] | 0 | 0 | 0 | 1 | 2 | 3 | 4 | 5 |

8 - 5 = **3**。

### 核心代码

算好 next 数组，只要一句：

```cpp
cout << n - nxt[n] << "\n";
```

### 为什么是对的

- **信息的长度是 p，就有一个长度是 n - p 的 border**：隔 p 个就一样，去掉开头的 p 个，和去掉结尾的 p 个，剩下的就一样
- **有一个长度是 n - p 的 border，信息的长度就可以是 p**：把 s 的前 p 个字符不停地重复，就能得到 s

所以两件事是一回事。如果没有 border，nxt[n] = 0，答案是 n，就是全部。

**复杂度**：O(n)。

**现在去写**：[洛谷 P4391](https://www.luogu.com.cn/problem/P4391)，对照 [03_shortest_period.cpp](03_shortest_period.cpp)。

---

## 六、题目 4：删了又删

**题目**：在 s 里找到第一个 t，删掉，剩下的拼起来，再找第一个 t，再删，直到没有为止。输出剩下的字符串。s 最长 100 万。

比如 s = `whatthemomooofun`，t = `moo`。删掉中间的 `moo`，前面剩下的 `mo` 和后面的 `o` 又拼成了一个 `moo`，还要再删。

### 笨办法

每次都从头找，找到就删。s 是 50 万个 a 接着 50 万个 b，t 是 `ab`，要删 50 万次，每次都要走过前面所有的 a，一共 1250 亿步。

### 关键想法：记住每个位置对上了几个

删掉以后，要接着往下对，就要知道一件事：**剩下的这些字符，最后对上了 t 的前几个？**

这个数，当时走到那里的时候就算过。所以每放一个字符，都记下来。用一个栈放字符，删掉就是从栈顶拿走 m 个，再看一下新的栈顶记的是几，接着往下对。

### 走一遍

s = `aabcbcd`，t = `abc`：

| 来的字符 | a | a | b | c | b | c | d |
|---|---|---|---|---|---|---|---|
| 来之前，对上几个 | 0 | 1 | 1 | 2 | 1 | 2 | 0 |
| 来之后，对上几个 | 1 | 1 | 2 | **3** | 2 | **3** | 0 |
| 栈里剩下 | a | aa | aab | a | ab | 空 | d |

第一次对上 3 个，拿走 `abc`，栈里剩下 `a`，它当时记的是 1。所以下一个 b，从 1 接着对。最后剩下 `d`。

### 核心代码

```cpp
string st;
vector<int> cnt(s.size() + 1);
for (char c : s) {
    int j = cnt[st.size()];
    while (j > 0 && c != t[j]) j = nxt[j];
    if (c == t[j]) j++;
    st.push_back(c);
    cnt[st.size()] = j;
    if (j == m) st.resize(st.size() - m);
}
```

`cnt[k]` 是栈里有 k 个字符的时候，对上了几个。`cnt[0]` 是 0，栈空的时候也不用另外判断。

### 为什么是对的

**删的是不是第一个 t？** 字符从左往右放，一凑成 t 就马上删，所以栈里从来没有留着一个完整的 t。最先凑成的，就是最左边的。

**为什么还是只走一遍？** 还是看手里的钱。删的时候，j 从 m 变成一个比 m 小的数，也没有变多。所以还是每个字符最多赚 1 块，跳的总次数不超过 n。

**复杂度**：O(n + m)。

**现在去写**：[洛谷 P4824](https://www.luogu.com.cn/problem/P4824)，对照 [04_censoring.cpp](04_censoring.cpp)。

---

## 七、题目 5：树上的一条路

**题目**：一棵二叉树，最多 2500 个节点；一条链表，最多 100 个。能不能在树里找到一条**一直往下**的路，上面的数正好和链表一样？从哪里开始、到哪里结束都可以。

### 笨办法

每个节点都当开头，往下比。一个节点，最多被它上面的 100 个开头看到，所以最多 25 万次，能过。

### 关键想法：把 j 传下去

从根往下走的每一条路，都可以看成一个 s，链表就是 t。走到一个节点，只要知道它上面的路对上了几个，就能接着对。

树会分叉，怎么办？**把 j 当成递归的参数**。两个孩子各拿到一份，左边怎么改，都不影响右边。

### 走一遍

链表是 `1 2 1 3`，nxt 从 nxt[1] 开始是 0 0 1 0。树是这样：

```
      1
     /
    2
   / \
  1   3
 / \
2   3
```

| 走到 | 拿到的 j | 比什么 | 现在的 j |
|---|---|---|---|
| 1（根） | 0 | t[0] 是 1，对上 | 1 |
| 2 | 1 | t[1] 是 2，对上 | 2 |
| 1 | 2 | t[2] 是 1，对上 | 3 |
| 最下面左边的 2 | 3 | t[3] 是 3，跳到 1；t[1] 是 2，对上 | 2 |
| 最下面右边的 3 | 3 | t[3] 是 3，对上 | **4** |

最后两行，两个孩子拿到的都是 3。

### 核心代码

```cpp
bool dfs(TreeNode* u, int j) {
    if (!u) return false;
    while (j > 0 && u->val != t[j]) j = nxt[j];
    if (u->val == t[j]) j++;
    if (j == (int)t.size()) return true;
    return dfs(u->left, j) || dfs(u->right, j);
}
```

### 为什么是对的

一个节点拿到的 j，只和从根走到它的这一条路有关。所以每一条路，都和在一条直线上做 KMP 完全一样。

**复杂度**：最坏 O(n × m)，也是 25 万。

这里不能说"只走一遍"。还是看手里的钱：一条直线上，赚 1 块只能花 1 次。但是在树上，一个节点赚的钱，两个孩子**各拿到一份**，都可以花掉。想要更快，可以像下一题那样，先把表算好，每个节点只查一次。

**现在去写**：[力扣 1367](https://leetcode.cn/problems/linked-list-in-binary-tree/)，对照 [05_linked_list_in_tree.cpp](05_linked_list_in_tree.cpp)。

---

## 八、题目 6：不能出现 evil 的字符串

**题目**：长度是 n 的小写字母串，按字典序在 s1 和 s2 之间（包括两头），而且里面不能出现 evil。有几个？对 10⁹ + 7 取余。n 最大 500，evil 最长 50。

比如 n = 2，从 `aa` 到 `da`，evil 是 `b`，一共 51 个。

### 笨办法

一个一个写出来检查。n = 10 就有 26 的 10 次方，约 141 万亿个，不可能。

### 关键想法 1：要记住什么

"在 s1 和 s2 之间"，用第 56 章的数位 dp，一位一位往后填。

填的时候要避开 evil，就要知道：**已经填好的，最后几个对上了 evil 的前几个。** 这就是 KMP 里的 j。所以状态里多记一个 j：

> `f(i, j, limit)`：从第 i 位开始往后填，前面对上了 j 个，有几种合格的

j 等于 evil 的长度，就是出现了，返回 0。

### 关键想法 2：先把跳到哪里算好

填一个字母，就要跳一次。但是 j 只有 50 种，字母只有 26 种，不如先算成一张表：

> `to[j][c]`：对上了 j 个，再来一个字母 c，变成对上几个

- 接得上，就是 j + 1
- 接不上，就去看 nxt[j] 那一行，**to[j][c] = to[nxt[j]][c]**。它在上面，已经算好了，不用一直跳

### 走一遍

evil = `aab`，nxt 从 nxt[1] 开始是 0 1 0：

| j | 来 a | 来 b | 来别的 |
|---|---|---|---|
| 0 | 1 | 0 | 0 |
| 1（`a`） | 2 | 0 | 0 |
| 2（`aa`） | 2 | **3** | 0 |

看 j = 2 来 a：evil 的下一个是 b，接不上，去看 nxt[2] = 1 那一行的 a，是 2。没有错，`aaa` 的最后两个，还是 `aa`。

用这张表，数一下 3 个字母的，不出现 `aab` 的有几个。每一格是"还要填几个，现在对上了 j 个，有几种"：

| 还要填几个 | j = 0 | j = 1 | j = 2 |
|---|---|---|---|
| 0 | 1 | 1 | 1 |
| 1 | 26 | 26 | 25 |
| 2 | 676 | 675 | 649 |
| 3 | **17575** | | |

最后一格：来 a，变成 j = 1，还要填 2 个，是 675；来别的 25 个字母，还是 j = 0，是 25 × 676 = 16900。加起来 17575。

检查一下：一共 26 × 26 × 26 = 17576 个，不行的只有 `aab` 自己，正好少 1 个。

### 核心代码

先算表：

```cpp
for (int j = 0; j < m; j++)
    for (int c = 0; c < 26; c++) {
        if (c == evil[j] - 'a') to[j][c] = j + 1;
        else to[j][c] = j == 0 ? 0 : to[nxt[j]][c];
    }
```

再套第 56 章的模板，步骤都一样，只是把"数字加起来是多少"换成了 j：

```cpp
int f(int i, int j, bool limit) {
    if (j == m) return 0;
    if (i == n) return 1;
    if (!limit && dp[i][j] != -1) return dp[i][j];
    int up = limit ? num[i] - 'a' : 25;
    long long ans = 0;
    for (int c = 0; c <= up; c++) ans += f(i + 1, to[j][c], limit && c == up);
    ans %= MOD;
    if (!limit) dp[i][j] = ans;
    return ans;
}
```

最后是"不超过 s2 的"减去"不超过 s1 的"。s1 自己也被减掉了，如果它里面没有 evil，再加回来。

### 为什么是对的

**只记 j 够不够？** 后面会不会出现 evil，只和已经填好的最后几个字母有关：它们要正好是 evil 的开头，后面才可能接成 evil。最长的那一段就是 j 个；短一点的，都是这一段的 border，跳的时候都会试到。所以 j 一样，后面合格的填法就一样多。

**复杂度**：先算表是 50 × 26。每个状态试 26 个字母，500 × 50 × 26 = 65 万，s1 和 s2 各做一次。

**现在去写**：[力扣 1397](https://leetcode.cn/problems/find-all-good-strings/)，对照 [06_good_strings.cpp](06_good_strings.cpp)。

---

## 九、怎么认出这类题

| 题里的样子 | 怎么做 |
|---|---|
| 一个串在另一个串里，出现在哪里、出现几次 | 题目 1，找到以后 `j = nxt[j]`，接着找 |
| 要找的不是字母，是数字、谁大谁小、一整行 | 先变成一串数，再用 KMP |
| 重复、循环、周期 | `n - nxt[n]` |
| 既是开头，又是结尾 | 就是 border。从 nxt[n] 开始一直跳，能得到所有的 border |
| 一边删，一边找 | 用栈，每个位置记下对上了几个 |
| 转圈的字符串 | 在 s + s 里找 |
| 不能出现某一段，问有几种 | 动态规划，多记一个 j |

如果要找的词有**很多个**，就不是 KMP 了，要用[第 65 章的 AC 自动机](../65_ac_automaton/README.md)。

---

## 十、出错了怎么查

| 现象 | 原因 | 改法 |
|---|---|---|
| 编译错误，`reference to 'next' is ambiguous` | 全局数组叫 `next`，和 C++ 自带的重名 | 改叫 `nxt` |
| 程序一直不结束 | `while` 里少了 `j > 0`。nxt[0] 是 0，会一直停在 0 | 加上 `j > 0 &&` |
| 简单的数据对，复杂的错 | `while` 写成了 `if`，只跳了一次 | 要一直跳 |
| 在 `aaa` 里找 `aa`，只找到 1 个 | 找到以后写了 `j = 0` | `j = nxt[j]` |
| 位置总是差 1 | 最后一个对上的是 s[i]，一共 m 个 | 开头是 `i - m + 1` |
| 第一个字符就错 | 算 next 数组的时候，i 从 0 开始，自己和自己对上了 | i 从 1 开始 |
| 题目 2，不是子树也说是 | 空的位置没有写 | 空的也要放一个数 |
| 题目 4，有的没有删掉 | 删掉以后，从 j = 0 开始对 | 从新的栈顶记的数开始 |
| 题目 6，结果差 1 | 忘了看 s1 自己合不合格 | 合格就加回来 |

---

## 十一、练习路线

**必做**

| 题目 | 练什么 |
|---|---|
| [力扣 28 找出字符串中第一个匹配项的下标](https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/) | 模板 |
| [洛谷 P3375 【模板】KMP](https://www.luogu.com.cn/problem/P3375) | 找全部的位置 |
| [力扣 572 另一棵树的子树](https://leetcode.cn/problems/subtree-of-another-tree/) | 把树写成一串 |
| [洛谷 P4391 [BalticOI 2009] Radio Transmission 无线传输](https://www.luogu.com.cn/problem/P4391) | 循环节 |
| [洛谷 P4824 [USACO15FEB] Censoring S](https://www.luogu.com.cn/problem/P4824) | KMP 加栈 |
| [力扣 1367 二叉树中的链表](https://leetcode.cn/problems/linked-list-in-binary-tree/) | 在树上走 |
| [力扣 1397 找到所有好字符串](https://leetcode.cn/problems/find-all-good-strings/) | KMP 加数位 dp |

**巩固**

| 题目 | 练什么 |
|---|---|
| [力扣 1392 最长快乐前缀](https://leetcode.cn/problems/longest-happy-prefix/) | next 数组的定义 |
| [力扣 459 重复的子字符串](https://leetcode.cn/problems/repeated-substring-pattern/) | 循环节，要正好重复完 |
| [力扣 1910 删除一个字符串中所有出现的给定子字符串](https://leetcode.cn/problems/remove-all-occurrences-of-a-substring/) | 和题目 4 一样 |
| [力扣 796 旋转字符串](https://leetcode.cn/problems/rotate-string/) | 转圈，s + s |
| [力扣 686 重复叠加字符串匹配](https://leetcode.cn/problems/repeated-string-match/) | 重复几次才够 |
| [力扣 3036 匹配模式数组的子数组数目 II](https://leetcode.cn/problems/number-of-subarrays-that-match-a-pattern-ii/) | 先变成一串数 |
| [力扣 3008 找出数组中的美丽下标 II](https://leetcode.cn/problems/find-beautiful-indices-in-the-given-array-ii/) | 找两次，再配对 |
| [力扣 3031 将单词恢复初始状态所需的最短时间 II](https://leetcode.cn/problems/minimum-time-to-revert-word-to-initial-state-ii/) | 从长到短看每一个 border |
| [力扣 214 最短回文串](https://leetcode.cn/problems/shortest-palindrome/) | 和反过来的自己拼在一起 |

**挑战**

| 题目 | 练什么 |
|---|---|
| [洛谷 P3435 [POI 2006] OKR-Periods of Words](https://www.luogu.com.cn/problem/P3435) | 最短的 border |
| [洛谷 P2375 [NOI2014] 动物园](https://www.luogu.com.cn/problem/P2375) | 数 border 的个数 |
| [洛谷 P10475 [USACO03FALL] Milking Grid（数据加强版）](https://www.luogu.com.cn/problem/P10475) | 两个方向的循环节 |
| [力扣 3455 最短匹配子字符串](https://leetcode.cn/problems/shortest-matching-substring/) | 三段分别找 |
| [洛谷 P3193 [HNOI2008] GT考试](https://www.luogu.com.cn/problem/P3193) | 题目 6 的表，加矩阵快速幂 |
| [力扣 2851 字符串转换](https://leetcode.cn/problems/string-transformation/) | s + s，加矩阵快速幂 |

<details>
<summary>P3375 和 1392 的提示</summary>

P3375：找到一个以后，记下位置，然后 <code>j = nxt[j]</code>，接着走。位置从 1 开始数。最后把 nxt[1] 到 nxt[m] 输出来。

1392：答案就是 s 的前 nxt[n] 个字符。

</details>

<details>
<summary>459 的提示</summary>

最短的循环节是 p = n - nxt[n]。题目 3 截出来的一段，最后一次可以不完整；这道题要正好重复完，所以还要 n 是 p 的倍数。而且至少要重复 2 次，所以 nxt[n] 不能是 0。

不用担心最短的不行，长一点的反而行：正好能重复完的长度，一定是最短的那个的倍数。

</details>

<details>
<summary>796 和 686 的提示</summary>

796：不管怎么转，结果都是 s + s 里的一段。所以两个长度一样，而且在 s + s 里能找到 goal，就是可以。

686：b 如果能找到，开头一定可以在第一个 a 里。所以把 a 重复到长度不小于 b，再多重复一次，就够了。在里面找 b 第一次出现的位置 p，答案是 (p + b 的长度) ÷ a 的长度，往上取整。

</details>

<details>
<summary>3036 和 3008 的提示</summary>

3036：相邻的两个数比一下，变大写 1，一样写 0，变小写 -1，得到 n - 1 个数。然后数 pattern 在里面出现了几次。

3008：分别找出 a 和 b 出现的所有位置，都是从小到大的。对每个 a 的位置 i，二分找出最靠近的 b，看距离是不是不超过 k。

</details>

<details>
<summary>3031 的提示</summary>

过了 t 秒，还留着的是去掉开头 t × k 个以后的那一段，它要和 word 的开头一样，也就是一个 border。后面加上的可以随便选，不用管。

所以从最长的 border 开始，j = nxt[n]，一个一个往短的跳，第一个让 n - j 是 k 的倍数的，答案就是 (n - j) ÷ k。都不行，就等到全部换掉，答案是 n ÷ k，往上取整。

</details>

<details>
<summary>214 的提示</summary>

只能在前面加，所以要找 s 开头最长的一段回文，把后面剩下的反过来，加到前面。

一段开头是回文，就是说，它反过来还是自己，所以也是"反过来的 s"的结尾。拼成 s + <code>#</code> + 反过来的 s，它最长的 border，就是要找的那一段。中间的 <code>#</code> 是为了不让 border 超过 s 的长度。

</details>

<details>
<summary>P3435 的提示</summary>

周期 Q 重复两次要能盖住整个，所以前 i 个的周期，长度是 i 减去一个 border 的长度。要周期最长，就要 border <b>最短</b>（不能是 0）。

最短的 border，长度不会超过一半，所以不用担心盖不住。

一直跳到 0 之前的最后一个，就是最短的。为了不超时，记下来：如果前 nxt[i] 个也有 border，那么前 i 个最短的 border，和前 nxt[i] 个最短的是同一个；没有，就是 nxt[i]。

答案要用 <code>long long</code>。

</details>

<details>
<summary>P2375 的提示</summary>

先算 cnt[i] = cnt[nxt[i]] + 1，是从 i 开始，一直跳到 0，一共能跳几次。比如 <code>ababa</code>，跳 5 → 3 → 1 → 0，就是 3 次。

对每个 i，要找的 border 不能重叠，长度不超过 i 的一半。找到满足条件的最长的一个 j，那么它自己，和它所有的 border，都可以，正好是 cnt[j] 个。

怎么找 j？再走一遍，和算 next 数组一样接上，然后只要 j × 2 > i，就再跳一次。注意 j 接着用，不要每次都从 nxt[i] 开始跳，不然全是 a 的时候会超时。

</details>

<details>
<summary>P10475 的提示</summary>

把一整行看成一个字符，求出上下方向最短的循环节 p。再把一整列看成一个字符，求出左右方向最短的循环节 q。答案是 p × q。

比较两个字符，就是比较两行，<code>vector&lt;string&gt;</code> 可以直接用 <code>==</code>。

</details>

<details>
<summary>3455 的提示</summary>

用两个 <code>*</code> 把 p 分成三段 A、B、C，分别找出所有出现的位置。空的一段，在每个位置都算出现。

枚举 B 的位置：A 选结束的地方不超过 B 的开头的，最靠右的一个；C 选开头不小于 B 结束的地方的，最靠左的一个。B 往右走，A 和 C 也只会往右走，所以用双指针。

</details>

<details>
<summary>P3193 的提示</summary>

没有上下限，只有"不能出现"。n 有 10 亿，但是 m 只有 20，用<a href="../62_matrix_power/README.md">矩阵快速幂</a>。

f[i][j] 是写了 i 位，对上了 j 个，有几种。先算好 to 表，j 每写一个数字 c，就去 to[j][c]，所以矩阵的第 j 行第 to[j][c] 列加 1。去到 m 的不要。答案是第 0 行加起来。

取余的数不一定是质数，没有关系，这里没有除法。

</details>

<details>
<summary>2851 的提示</summary>

操作一次，就是把 s 转一下，转 1 到 n - 1 格都可以。转了几次，加起来还是转了某个格数。

先算转 k 次以后，正好回到 0 格的有 a 种，正好是某一个别的格数的有 b 种（1 到 n - 1，每个格数都一样多）。再转一次：新的 a = b × (n - 1)，新的 b = a + b × (n - 2)。k 有 10¹⁵，用<a href="../62_matrix_power/README.md">矩阵快速幂</a>。

再用 KMP，看转几格会变成 t：在 s + s 里找 t，只看开头在 0 到 n - 1 的。转 0 格可以，就加 a；别的格数，每有一个可以的，就加 b。

</details>

---

## 十二、自测

<details>
<summary>1. <code>abcabcab</code> 的 nxt[8] 是几？最短的循环节有多长？</summary>

最长的 border 是 <code>abcab</code>，nxt[8] = 5。最短的循环节是 8 - 5 = 3，就是 <code>abc</code>。

</details>

<details>
<summary>2. 对不上的时候，为什么要跳到最长的 border，不能跳到短一点的？</summary>

跳到短的，就是 t 往右挪得多。中间可能有一个开头是对的，就漏掉了。跳到最长的，中间一定没有对的。

</details>

<details>
<summary>3. 前 i 个字符，第二长的 border 有多长？为什么？</summary>

nxt[nxt[i]]。第二长的 border，既在最长的 border 的开头，又在它的结尾，所以就是它的 border 里最长的那个。

</details>

<details>
<summary>4. <code>for</code> 里面套了 <code>while</code>，为什么总次数还是 O(n)？</summary>

每走一步，j 最多加 1；每跳一次，j 至少减 1；j 不会是负的。所以跳的次数，不超过加的次数，最多 n 次。

</details>

<details>
<summary>5. 题目 4 里，删掉一个 t 以后，为什么不能让 j = 0？</summary>

前面剩下的字符，可能已经对上了几个。比如 s = <code>aabcbc</code>，t = <code>abc</code>：删掉中间的 <code>abc</code>，剩下的 <code>a</code> 已经对上 1 个了，和后面的 <code>bc</code> 还能再拼成一个。

</details>

<details>
<summary>6. 题目 6 的 to 表，接不上的时候，为什么看一眼 to[nxt[j]][c] 就行，不用一直跳？</summary>

nxt[j] 比 j 小，它那一行已经算好了。如果它也接不上，那一格里存的，就已经是接着往下跳的结果。

</details>
