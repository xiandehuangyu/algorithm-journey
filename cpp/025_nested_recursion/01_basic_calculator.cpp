// 带括号的表达式求值：+ - * / 和括号，除法只保留整数部分
// 对应原库：class039/Code01_BasicCalculatorIII.java
// 测试链接：https://www.nowcoder.com/practice/c215ba61c8b1443b996351df929dc4d4
//           https://leetcode.cn/problems/basic-calculator-iii/ （会员题，提交时把 solve 改名为 calculate）
//           https://leetcode.cn/problems/basic-calculator/     （只有加减和括号，同样改名为 calculate）
//           https://leetcode.cn/problems/basic-calculator-ii/  （没有括号，同样改名为 calculate）
//
// 输入：一行，一个表达式，可以有空格
// 输出：结果
// 样例输入：
// 3+2*(4-1)*2-6/4
// 样例输出：
// 14

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string s;
int where;  // 下级递归停在了哪里。上级靠它知道该从哪里继续

// 把数字 cur 和它后面的运算符 op 收进来。
// 收之前先看上一个运算符：是乘除，马上算掉；是加减，先放着，因为后面可能有优先级更高的乘除
void push(vector<long long>& nums, vector<char>& ops, long long cur, char op) {
    if (!ops.empty() && ops.back() == '*') nums.back() *= cur, ops.back() = op;
    else if (!ops.empty() && ops.back() == '/') nums.back() /= cur, ops.back() = op;
    else nums.push_back(cur), ops.push_back(op);
}

// 从 i 开始计算，遇到右括号或者字符串结束就停，返回这一段的结果
long long f(int i) {
    long long cur = 0;
    // 必须是局部变量：每一层括号有自己的一套，不能和外层混在一起
    vector<long long> nums;
    vector<char> ops;
    while (i < (int)s.size() && s[i] != ')') {
        if (s[i] == ' ') i++;
        // 括号不能省。cur * 10 + s[i] - '0' 会先加上字符的编码再减，用 int 的话，数字很大时中间会溢出
        else if (isdigit(s[i])) cur = cur * 10 + (s[i++] - '0');
        else if (s[i] == '(') {
            cur = f(i + 1);  // 括号里的事，全部交给下级。它的结果，就当作一个普通的数字
            i = where + 1;   // where 是右括号的位置，从它的下一个继续
        } else {
            push(nums, ops, cur, s[i++]);  // 遇到运算符，说明前一个数字完整了，结算
            cur = 0;
            // 开头就是负号，比如 -2+1，cur 还是 0，相当于 0-2+1，正好是对的，不用特判
        }
    }
    push(nums, ops, cur, '+');  // 最后一个数字后面没有运算符，补一个，让它也能结算
    where = i;                  // 告诉上级停在了哪里
    // 现在只剩加减了，从左到右算
    long long ans = nums[0];
    for (int k = 1; k < (int)nums.size(); k++) ans += ops[k - 1] == '+' ? nums[k] : -nums[k];
    return ans;
}

int solve(string str) {
    s = str;
    return f(0);
}
// ===== 提交区结束 =====

int main() {
    string str;
    getline(cin, str);  // 表达式里可能有空格，不能用 cin >>
    if (!str.empty() && str.back() == '\r') str.pop_back();  // Windows 的换行符会多出一个 \r
    cout << solve(str) << "\n";
    return 0;
}
