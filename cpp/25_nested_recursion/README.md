# 25 嵌套类问题的递归套路

> **对应原库**：`class039`
> **需要先会**：[10 递归和 master 公式](../10_recursion_master/README.md)、[24 经典递归过程](../24_classic_recursion/README.md)

**学完这一章，你应该能：**

- 看到括号套括号的题，马上知道怎么下手
- 写出一个支持加减乘除和括号的计算器
- 用同一个模板，解决表达式、解压字符串、分子式三类题

---

## 一、难在哪里

先看一个没有括号的表达式：`3+2*4`。从左往右读一遍，不难。

再看有括号的：`3+2*(4-1*(2+5))`。读到左括号时，前面的 `3+2*` 还没算完，就要先去算括号里面；括号里面又有括号……

**一层没做完，就要先去做另一层，做完再回来。** 这正是递归擅长的事。

### 一个比喻：外包

你在从左往右处理一个字符串。

- 遇到左括号，就把**括号里面的内容，全部外包给下级**
- 下级做完，会告诉你两件事：**结果是多少**，以及**它做到了哪里**
- 你把结果当作一个普通的数，然后从它停下的地方，接着往后处理

下级遇到括号，也同样外包给它的下级。每个人只需要处理自己那一层，没有括号的内容。

### 为什么要告诉你"做到了哪里"

因为你自己不知道括号有多长。如果不知道，要么重新找一遍对应的右括号（麻烦，还慢），要么就会把括号里的内容再处理一遍。

但是函数只能返回一个东西，结果已经占用了。所以"做到了哪里"，用一个**全局变量 `where`** 来告诉上级。

---

## 二、模板

```cpp
string s;
int where;               // 下级停在了哪里

结果 f(int i) {           // 从 i 开始处理，遇到右括号或者结尾就停
    自己这一层的变量;      // 必须是局部变量
    while (i < s.size() && s[i] != ')') {
        if (s[i] == '(') {
            下级的结果 = f(i + 1);
            i = where + 1;            // 从右括号的下一个继续
        } else {
            处理普通字符，i++;
        }
    }
    where = i;           // 告诉上级，我停在了哪里
    return 自己这一层的结果;
}
```

一共只有三个要点：

| | |
|---|---|
| 1 | **遇到左括号**：调用 `f(i + 1)`，从左括号的下一个开始 |
| 2 | **下级返回后**：`i = where + 1`，跳过右括号 |
| 3 | **自己返回前**：`where = i`，此时 i 指着右括号，或者字符串的末尾 |

**为什么要用局部变量？** 你做到一半，去等下级的结果，下级会用它自己的一套变量，不会弄乱你的。这就是递归帮我们做的事。如果用全局变量，就会被下级改掉。

后面三道题，都是在这个模板里填空，区别只是"自己这一层要记什么"和"普通字符怎么处理"。

---

## 三、题目 1：计算器

**题目**：给一个表达式，有非负整数、`+ - * /` 和括号，求结果。除法只保留整数部分。

例：`3+2*(4-1)*2-6/4` = 3 + 12 - 1 = 14。

### 先解决没有括号的：乘除要先算

`3+2*4`，读到 2 的时候，不能马上加到 3 上，因为后面可能是乘号。

**办法：遇到加减先放着，遇到乘除马上算。**

准备两个数组，`nums` 放数字，`ops` 放**每个数字后面的**运算符。每次读完一个数字 `cur`，看**它前面的运算符**（也就是 `ops` 的最后一个）：

- 是乘或除 → 马上和 `nums` 的最后一个算掉
- 是加或减，或者还没有 → 放进去，等以后再说

```cpp
void push(vector<long long>& nums, vector<char>& ops, long long cur, char op) {
    if (!ops.empty() && ops.back() == '*') nums.back() *= cur, ops.back() = op;
    else if (!ops.empty() && ops.back() == '/') nums.back() /= cur, ops.back() = op;
    else nums.push_back(cur), ops.push_back(op);
}
```

全部读完之后，`nums` 里只剩下需要加减的了，从左到右算一遍就行。

### 加上括号

**括号里的结果，就是一个数字。** 所以遇到左括号，让下级算出来，放进 `cur`，就像刚刚读到一个数字一样：

```cpp
long long f(int i) {
    long long cur = 0;
    vector<long long> nums;
    vector<char> ops;
    while (i < (int)s.size() && s[i] != ')') {
        if (s[i] == ' ') i++;
        else if (isdigit(s[i])) cur = cur * 10 + (s[i++] - '0');
        else if (s[i] == '(') {
            cur = f(i + 1);
            i = where + 1;
        } else {
            push(nums, ops, cur, s[i++]);    // 遇到运算符，说明前一个数字读完了
            cur = 0;
        }
    }
    push(nums, ops, cur, '+');               // 最后一个数字，后面没有运算符，补一个
    where = i;
    long long ans = nums[0];
    for (int k = 1; k < (int)nums.size(); k++) ans += ops[k - 1] == '+' ? nums[k] : -nums[k];
    return ans;
}
```

### 走一遍

`3+2*(4-1)*2-6/4`，缩进的是下级：

| 读到 | cur | nums | ops | |
|---|---|---|---|---|
| 3 | 3 | | | |
| + | 0 | 3 | + | |
| 2 | 2 | 3 | + | |
| * | 0 | 3 2 | + * | 2 前面是加号，先放着 |
| ( | | | | 外包给下级 |
| 　4 | 4 | | | |
| 　- | 0 | 4 | - | |
| 　1 | 1 | 4 | - | |
| 　) | | 4 1 | - + | 结束，4 - 1 = 3，返回 |
| | 3 | 3 2 | + * | 回来，cur = 3 |
| * | 0 | 3 6 | + * | 3 前面是乘号，2 × 3 = 6 |
| 2 | 2 | 3 6 | + * | |
| - | 0 | 3 12 | + - | 6 × 2 = 12 |
| 6 | 6 | 3 12 | + - | |
| / | 0 | 3 12 6 | + - / | |
| 4 | 4 | 3 12 6 | + - / | |
| 结束 | | 3 12 1 | + - + | 6 / 4 = 1 |

最后算 3 + 12 - 1 = 14。

### 几个细节

- **开头是负号怎么办？** 比如 `-2+1`，或者 `3*(-2)`。读到 `-` 时，`cur` 还是 0，放进去的就是 `0 -`，相当于 `0-2+1`，正好是对的，不用特判。
- **为什么用 `long long`？** 防止中间过程超过 int。
- **为什么写 `(s[i++] - '0')`，要加括号？** 不加的话，会先算 `cur * 10 + s[i]`，字符 `'7'` 的编码是 55，中间会多加 48，数字很大时可能溢出。加上括号，先变成真正的数字再加。
- **每个字符只处理一次**，下级处理过的，上级会跳过，所以时间是 O(n)。

### 括号太多会不会爆栈

会。每一层括号都是一层递归。实测，栈空间 8MB 时，5 万层括号没有问题，10 万层就崩溃了。一般的题目不会有这么深。

**现在去写**：本题在力扣是会员题，可以用下面三道代替。同一份代码都适用，只需要按题目要求改函数名：

- [力扣 227](https://leetcode.cn/problems/basic-calculator-ii/)：有乘除，没有括号
- [力扣 224](https://leetcode.cn/problems/basic-calculator/)：有括号，只有加减
- [牛客：表达式求值](https://www.nowcoder.com/practice/c215ba61c8b1443b996351df929dc4d4)

对照 [01_basic_calculator.cpp](01_basic_calculator.cpp)。

---

## 四、题目 2：字符串解码

**题目**：`k[内容]` 表示内容重复 k 次，可以嵌套。`3[a2[c]]ef` 解码后是 `accaccaccef`。

### 填模板

| | |
|---|---|
| 自己这一层要记什么 | 已经解码的字符串 `path`，当前读到的次数 `cnt` |
| 普通字符怎么处理 | 字母：加到 path 后面；数字：累积到 cnt |
| 下级回来之后 | 把下级的结果重复 cnt 次，加到 path 后面，cnt 清零 |

括号从 `()` 变成了 `[]`，其他都一样：

```cpp
string f(int i) {
    string path;
    int cnt = 0;
    while (i < (int)s.size() && s[i] != ']') {
        if (isalpha(s[i])) path += s[i++];
        else if (isdigit(s[i])) cnt = cnt * 10 + (s[i++] - '0');
        else {
            string sub = f(i + 1);
            i = where + 1;
            while (cnt--) path += sub;
            cnt = 0;
        }
    }
    where = i;
    return path;
}
```

### 走一遍

`3[a2[c]]ef`，下标从 0 开始：

```
f(0)  读到 3，cnt = 3
      读到 [，调用 f(2)
        f(2)  读到 a，path = "a"
              读到 2，cnt = 2
              读到 [，调用 f(5)
                f(5)  读到 c，path = "c"
                      读到 ]，where = 6，返回 "c"
              重复 2 次，path = "acc"，i = 7
              读到 ]，where = 7，返回 "acc"
      重复 3 次，path = "accaccacc"，i = 8
      读到 ef，path = "accaccaccef"
      到结尾，返回
```

**为什么 `cnt` 要清零？** `while (cnt--)` 结束时，cnt 是 -1，不清零的话，下一个数字就读错了。

**次数可能有好几位**，比如 `100[a]`，所以要 `cnt * 10 + 新的一位`，不能只看一个字符。

**现在去写**：[力扣 394](https://leetcode.cn/problems/decode-string/)，对照 [02_decode_string.cpp](02_decode_string.cpp)。

---

## 五、题目 3：分子式里的原子数量

**题目**：给一个分子式，统计每种原子的个数，按字母顺序输出，个数是 1 就省略。

- `H2O` → `H2O`
- `Mg(OH)2` → `H2MgO2`
- `K4(ON(SO3)2)2` → `K4N2O14S4`

原子名：一个大写字母开头，后面跟着 0 个或多个小写字母（如 `H`、`Mg`）。后面的数字表示个数，没写就是 1 个。

### 填模板

| | |
|---|---|
| 自己这一层要记什么 | 一张表：原子名 → 个数。要按字母顺序输出，所以用 `map` |
| 普通字符怎么处理 | 读一个完整的原子名，再读后面的数字，加到表里 |
| 下级回来之后 | 读右括号后面的数字 k，把下级表里的每个个数乘以 k，加到自己的表里 |

数字总是紧跟在原子名或右括号的后面，两个地方都要读，所以单独写一个函数：

```cpp
int readNum(int& i) {
    int x = 0;
    while (i < (int)s.size() && isdigit(s[i])) x = x * 10 + (s[i++] - '0');
    return x ? x : 1;     // 没有写数字，就是 1 个
}
```

**`int& i`** 用了引用，读数字的时候，外面的 `i` 也会跟着往后走。

```cpp
map<string, int> f(int i) {
    map<string, int> ans;
    while (i < (int)s.size() && s[i] != ')') {
        if (s[i] == '(') {
            auto sub = f(i + 1);
            i = where + 1;
            int k = readNum(i);
            for (auto& [name, cnt] : sub) ans[name] += cnt * k;
        } else {
            string name(1, s[i++]);
            while (i < (int)s.size() && islower(s[i])) name += s[i++];
            ans[name] += readNum(i);
        }
    }
    where = i;
    return ans;
}
```

`for (auto& [name, cnt] : sub)` 是遍历一个 map，每次拿到一对，拆成名字和个数。

### 走一遍

`K4(ON(SO3)2)2`：

| 层 | 读到 | 这一层的表 |
|---|---|---|
| 1 | K4 | K:4 |
| 1 | ( | 外包给第 2 层 |
| 2 | O | O:1 |
| 2 | N | N:1 O:1 |
| 2 | ( | 外包给第 3 层 |
| 3 | S | S:1 |
| 3 | O3 | O:3 S:1 |
| 3 | ) | 返回 O:3 S:1 |
| 2 | 2 | 乘以 2 加进来，N:1 O:7 S:2 |
| 2 | ) | 返回 N:1 O:7 S:2 |
| 1 | 2 | 乘以 2 加进来，K:4 N:2 O:14 S:4 |

**现在去写**：[力扣 726](https://leetcode.cn/problems/number-of-atoms/)，对照 [03_number_of_atoms.cpp](03_number_of_atoms.cpp)。

---

## 六、另一种写法：引用代替 where

`readNum(int& i)` 已经用过这个技巧了：把 `i` 写成引用，下级往后走，上级的 `i` 也跟着变，就不需要 `where` 了。字符串解码可以写成：

```cpp
string f(int& i) {                      // 注意 &
    string path;
    int cnt = 0;
    while (i < (int)s.size() && s[i] != ']') {
        if (isalpha(s[i])) path += s[i++];
        else if (isdigit(s[i])) cnt = cnt * 10 + (s[i++] - '0');
        else {
            string sub = f(++i);        // 跳过 [，然后交给下级
            i++;                        // 下级停在 ]，跳过它
            while (cnt--) path += sub;
            cnt = 0;
        }
    }
    return path;
}
```

两种写法是一回事。原库用 `where`，因为 Java 没有引用。C++ 里你觉得哪个顺手就用哪个。

也有人用**栈**来写这类题：遇到左括号，把当前的东西压进栈；遇到右括号，再弹出来。那其实就是自己动手模拟了递归，道理完全一样。

---

## 七、怎么认出这类题

题面有**成对的括号，而且可以嵌套**：`()`、`[]`、`{}`，或者 `<tag></tag>` 这样的。

拿到题之后，只需要回答三个问题：

1. 自己这一层，要记住什么？
2. 普通字符怎么处理？
3. 下级回来之后，它的结果怎么合并进来？

然后套模板。

---

## 八、出错了怎么查

| 现象 | 原因 | 改法 |
|---|---|---|
| 死循环 | 下级返回后，没有更新 i | `i = where + 1` |
| 括号里的内容被算了两遍 | 写成了 `i++`，没有跳到 where | 同上 |
| 右括号后面的内容丢了 | 写成了 `i = where`，停在右括号上，自己也结束了 | 要加 1 |
| 单层括号对，嵌套就错 | 这一层的变量写成了全局的，被下级改掉了 | 改成局部变量 |
| 最后一个数字没有算进去 | 循环结束后，没有结算 | 计算器最后要再 push 一次 |
| `2-3-4` 算成了 3 | 从右往左算了 | 加减要从左往右算 |
| 多位数只读了一位 | 没有 `cur * 10 +` | 把数字读完整 |
| 有空格时出错 | 用 `cin >>` 读，遇到空格就停了；或者没有跳过空格 | 用 `getline`，循环里跳过空格 |

---

## 九、练习路线

**必做**

| 题目 | 练什么 |
|---|---|
| [力扣 394 字符串解码](https://leetcode.cn/problems/decode-string/) | 模板，建议第一个做 |
| [力扣 227 基本计算器 II](https://leetcode.cn/problems/basic-calculator-ii/) | 乘除优先 |
| [力扣 224 基本计算器](https://leetcode.cn/problems/basic-calculator/) | 括号 |
| [力扣 726 原子的数量](https://leetcode.cn/problems/number-of-atoms/) | 合并一张表 |

**巩固**

| 题目 | 练什么 |
|---|---|
| [力扣 1190 反转每对括号间的子串](https://leetcode.cn/problems/reverse-substrings-between-each-pair-of-parentheses/) | 下级的结果，反转之后再拼 |
| [洛谷 P1928 外星密码](https://www.luogu.com.cn/problem/P1928) | 字符串解码，格式稍有不同 |
| [洛谷 P1981 表达式求值](https://www.luogu.com.cn/problem/P1981) | 加法和乘法，结果取最后 4 位 |

**挑战**

| 题目 | 练什么 |
|---|---|
| [力扣 1106 解析布尔表达式](https://leetcode.cn/problems/parsing-a-boolean-expression/) | 一层里有多个参数 |
| [力扣 736 Lisp 语法解析](https://leetcode.cn/problems/parse-lisp-expression/) | 每一层还有自己的变量表 |

<details>
<summary>1190 的提示</summary>

和字符串解码几乎一样，把"重复 k 次"换成"反转"。

</details>

<details>
<summary>P1928 的提示</summary>

`[3FUN]` 表示 FUN 重复 3 次，次数写在括号**里面**。所以可以这样：下级先读数字 k，再读内容，返回重复 k 次之后的结果。最外层没有数字，当作 1 次。

</details>

<details>
<summary>P1981 的提示</summary>

只看最后 4 位，所以每次加和乘之后，都对 10000 取余。最后直接输出这个余数，前面的 0 本来就不用输出。

</details>

<details>
<summary>1106 的提示</summary>

`&(t,f,t)`：遇到 `&`、`|`、`!`，它后面一定是左括号，把里面交给下级，同时告诉下级要做哪种运算。下级每遇到一个 `t`、`f`，或者它的下级返回一个结果，就合并一次，逗号跳过。

</details>

---

## 十、自测

<details>
<summary>1. 计算器里，为什么 <code>ops</code> 存的是数字<b>后面</b>的运算符？</summary>

因为读到运算符时，才知道前一个数字读完了，这时正好可以把数字和运算符一起放进去。下一个数字来的时候，`ops` 的最后一个，就是它前面的运算符。

</details>

<details>
<summary>2. 最后为什么要补一个 <code>'+'</code>？换成 <code>'-'</code> 可以吗？</summary>

为了让最后一个数字也能结算。换成什么都可以，因为最后一个运算符不会被用到：最后的循环只用到 `ops[0]` 到 `ops[n-2]`。

</details>

<details>
<summary>3. <code>where = i</code> 如果写在 while 循环的前面，会怎样？</summary>

上级就会以为你停在了开头，把括号里的内容重新处理一遍，结果错误。必须在处理完之后，才能告诉上级停在了哪里。

</details>

<details>
<summary>4. 计算 <code>2*(3+4)*5</code>，一共调用了几次 <code>f</code>？</summary>

2 次。最外层一次，括号里一次。有几对括号，就多几次。

</details>
