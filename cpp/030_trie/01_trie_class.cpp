// 前缀树，用指针实现。支持：加入一个单词、删除一个单词、查某个单词有几个、查有几个单词以某个字符串开头
// 对应原库：class044/Code01_TrieTree.java
// 测试链接：https://leetcode.cn/problems/implement-trie-ii-prefix-tree/（会员题，
//           可以用 https://leetcode.cn/problems/implement-trie-prefix-tree/ 代替，同一份代码能直接提交）
//
// 输入：第一行 q；接下来 q 行：insert 单词 / erase 单词 / count 单词 / prefix 前缀（都是小写字母，删除不存在的单词时什么也不做）
// 输出：每个 count、prefix 操作输出一行
// 样例输入：
// 9
// insert apple
// insert app
// insert app
// count app
// prefix ap
// erase app
// count app
// prefix app
// count appl
// 样例输出：
// 2
// 3
// 1
// 2
// 0

#include <bits/stdc++.h>
using namespace std;

// 写法 1：每个节点用一个长度 26 的数组，记录 26 条路
// ===== 提交区1开始 =====
struct Trie {
    struct Node {
        int pass = 0;  // 有几个单词经过这里，也就是有几个单词以"走到这里的字符串"开头
        int end = 0;   // 有几个单词正好在这里结束
        Node* nxt[26] = {};
        ~Node() {
            for (Node* x : nxt) delete x;  // 删掉一个节点时，它下面的全部一起删掉。delete 空指针没有关系
        }
    };
    Node* root = new Node();

    void insert(string word) {
        Node* cur = root;
        cur->pass++;
        for (char c : word) {
            Node*& to = cur->nxt[c - 'a'];  // 注意 &：to 就是那个格子本身，给它赋值，树才会真的改变
            if (!to) to = new Node();       // 没有路就新建，有路就直接走
            cur = to;
            cur->pass++;
        }
        cur->end++;
    }

    // 沿着 s 往下走，返回最后停在哪个节点，中途没路了返回空。查单词和查前缀都要用，所以单独写出来
    Node* walk(const string& s) {
        Node* cur = root;
        for (char c : s) {
            cur = cur->nxt[c - 'a'];
            if (!cur) return nullptr;
        }
        return cur;
    }

    int countWordsEqualTo(string word) {
        Node* p = walk(word);
        return p ? p->end : 0;
    }

    int countWordsStartingWith(string prefix) {
        Node* p = walk(prefix);
        return p ? p->pass : 0;
    }

    void erase(string word) {
        if (countWordsEqualTo(word) == 0) return;  // 必须先确认有这个单词，否则走到一半发现没有，前面的 pass 已经减错了
        Node* cur = root;
        cur->pass--;
        for (char c : word) {
            Node*& to = cur->nxt[c - 'a'];
            if (--to->pass == 0) {  // 没有别的单词经过它，那么它下面的也都没用了，整条剪掉
                // Java 只要写 = null，剩下的会自动回收；C++ 要自己 delete，不然内存一直占着
                delete to;
                to = nullptr;
                return;
            }
            cur = to;
        }
        cur->end--;
    }

    // 力扣 208 用的是这两个名字，只问有没有
    bool search(string word) { return countWordsEqualTo(word) > 0; }
    bool startsWith(string prefix) { return countWordsStartingWith(prefix) > 0; }
};
// ===== 提交区1结束 =====

// 写法 2：字符的种类很多时（比如汉字），每个节点开一个大数组太浪费，换成哈希表，有几条路就存几条
// 提交时改名为 Trie
// ===== 提交区2开始 =====
struct Trie2 {
    struct Node {
        int pass = 0, end = 0;
        unordered_map<char, Node*> nxt;
        ~Node() {
            for (auto& [c, x] : nxt) delete x;
        }
    };
    Node* root = new Node();

    void insert(string word) {
        Node* cur = root;
        cur->pass++;
        for (char c : word) {
            Node*& to = cur->nxt[c];  // 没有这个 key 时，[] 会自动加进去，值是空指针
            if (!to) to = new Node();
            cur = to;
            cur->pass++;
        }
        cur->end++;
    }

    Node* walk(const string& s) {
        Node* cur = root;
        for (char c : s) {
            auto it = cur->nxt.find(c);  // 查询的时候不能用 []，否则会把不存在的路加进去
            if (it == cur->nxt.end()) return nullptr;
            cur = it->second;
        }
        return cur;
    }

    int countWordsEqualTo(string word) {
        Node* p = walk(word);
        return p ? p->end : 0;
    }

    int countWordsStartingWith(string prefix) {
        Node* p = walk(prefix);
        return p ? p->pass : 0;
    }

    void erase(string word) {
        if (countWordsEqualTo(word) == 0) return;
        Node* cur = root;
        cur->pass--;
        for (char c : word) {
            Node* to = cur->nxt[c];
            if (--to->pass == 0) {
                delete to;
                cur->nxt.erase(c);
                return;
            }
            cur = to;
        }
        cur->end--;
    }

    bool search(string word) { return countWordsEqualTo(word) > 0; }
    bool startsWith(string prefix) { return countWordsStartingWith(prefix) > 0; }
};
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    Trie t;
    Trie2 t2;
    while (q--) {
        string op, w;
        cin >> op >> w;
        if (op == "insert") t.insert(w), t2.insert(w);
        else if (op == "erase") t.erase(w), t2.erase(w);
        else {
            int a = op == "count" ? t.countWordsEqualTo(w) : t.countWordsStartingWith(w);
            int b = op == "count" ? t2.countWordsEqualTo(w) : t2.countWordsStartingWith(w);
            cout << a << "\n";
            if (a != b) cout << "两种写法结果不同，出错了\n";
        }
    }
    delete t.root;
    delete t2.root;
    return 0;
}
