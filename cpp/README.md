# C++ 版：按知识点重新整理

这个文件夹把 [`src`](../src) 里的 Java 代码改写成了**算法竞赛风格的 C++**，并把相邻的、讲同一件事的 class 合并成一个知识点。每个知识点一个文件夹，里面有：

- 一个 `README.md`：完整的讲解。目标是**没看过视频，只看讲解加练习，也能学会**。每道题都会讲：题目是什么、笨办法慢在哪、怎么一步步想到好办法、用小例子走一遍、为什么是对的
- 若干个 `.cpp`：可以直接编译提交的代码，注释重点解释**为什么这么写**

**目前完成了前 125 个知识点，对应 `class001` ~ `class206`。**

## 目录

| # | 知识点 | 对应原库 | 重要程度 |
|---|---|---|---|
| 01 | [热身：看懂竞赛代码，用代码做实验](001_warmup/README.md) | class001、002 | ★ |
| 02 | [二进制和位运算](002_binary/README.md) | class003 | ★★★ |
| 03 | [三种简单排序，以及对数器](003_simple_sort/README.md) | class004、005 | ★★★ 对数器必会 |
| 04 | [二分搜索](004_binary_search/README.md) | class006 | ★★★ |
| 05 | [时间复杂度和空间复杂度](005_complexity/README.md) | class007（008 只有讲义） | ★★★ |
| 06 | [链表入门](006_linked_list/README.md) | class009 ~ 012 | ★★ |
| 07 | [队列、栈、双端队列](007_queue_stack_deque/README.md) | class013 ~ 016 | ★★★ |
| 08 | [二叉树的遍历](008_binary_tree_traversal/README.md) | class017、018 | ★★★ |
| 09 | [输入和输出](009_input_output/README.md) | class019 | ★★ |
| 10 | [递归和 master 公式](010_recursion_master/README.md) | class020 | ★★★ |
| 11 | [归并排序和归并分治](011_merge_sort/README.md) | class021、022 | ★★★ |
| 12 | [随机快速排序和随机选择](012_quick_sort/README.md) | class023、024 | ★★★ |
| 13 | [堆结构和堆排序](013_heap/README.md) | class025 | ★★★ |
| 14 | [哈希表、有序表、比较器](014_hash_ordered_comparator/README.md) | class026 | ★★★ |
| 15 | [堆的经典题目](015_heap_problems/README.md) | class027 | ★★★ |
| 16 | [基数排序，以及排序算法总结](016_radix_sort/README.md) | class028（029 只有讲义） | ★★ |
| 17 | [异或的妙用](017_xor/README.md) | class030 | ★★★ |
| 18 | [位运算的骚操作](018_bit_tricks/README.md) | class031 | ★★ |
| 19 | [位图](019_bitset/README.md) | class032 | ★★ |
| 20 | [用位运算实现加减乘除](020_bit_arithmetic/README.md) | class033 | ★★ |
| 21 | [链表高频题](021_linked_list_problems/README.md) | class034 | ★★★ |
| 22 | [数据结构设计高频题](022_data_structure_design/README.md) | class035 | ★★★ |
| 23 | [二叉树高频题](023_binary_tree_problems/README.md) | class036、037 | ★★★ |
| 24 | [经典递归过程](024_classic_recursion/README.md) | class038 | ★★★ |
| 25 | [嵌套类问题的递归套路](025_nested_recursion/README.md) | class039 | ★★ |
| 26 | [N 皇后](026_n_queens/README.md) | class040 | ★★ |
| 27 | [最大公约数和同余](027_gcd_and_mod/README.md) | class041 | ★★★ |
| 28 | [打表找规律](028_find_pattern/README.md) | class042 | ★★ |
| 29 | [根据数据量猜解法](029_guess_by_data_size/README.md) | class043 | ★★★ 每道题都用得上 |
| 30 | [前缀树](030_trie/README.md) | class044、045 | ★★★ |
| 31 | [前缀和与子数组](031_prefix_sum/README.md) | class046 | ★★★ |
| 32 | [差分](032_difference_array/README.md) | class047 | ★★ 等差数列差分主要用于竞赛 |
| 33 | [二维前缀和、二维差分、离散化](033_2d_prefix_and_diff/README.md) | class048 | ★★ |
| 34 | [滑动窗口](034_sliding_window/README.md) | class049 | ★★★ |
| 35 | [双指针](035_two_pointers/README.md) | class050 | ★★★ |
| 36 | [二分答案](036_binary_search_answer/README.md) | class051 | ★★★ |
| 37 | [单调栈](037_monotonic_stack/README.md) | class052、class053 | ★★★ |
| 38 | [单调队列](038_monotonic_queue/README.md) | class054、class055 | ★★★ |
| 39 | [并查集](039_union_find/README.md) | class056、class057 | ★★★ |
| 40 | [洪水填充](040_flood_fill/README.md) | class058 | ★★ |
| 41 | [建图和拓扑排序](041_topological_sort/README.md) | class059、class060 | ★★★ |
| 42 | [最小生成树](042_minimum_spanning_tree/README.md) | class061 | ★★ |
| 43 | [宽度优先搜索](043_bfs/README.md) | class062 | ★★★ |
| 44 | [双向广搜和折半搜索](044_meet_in_the_middle/README.md) | class063 | ★★★ |
| 45 | [最短路](045_shortest_path/README.md) | class064、065 | ★★★ 有 10 道题，分六次学。Dijkstra、分层图、Floyd、Bellman-Ford、SPFA |
| 46 | [从递归到动态规划](046_dp_1d/README.md) | class066 | ★★★ 动态规划从这里开始 |
| 47 | [二维动态规划](047_dp_2d/README.md) | class067、068 | ★★★ 有 11 道题，分五次学。最长公共子序列、编辑距离是面试常考题 |
| 48 | [三维动态规划](048_dp_3d/README.md) | class069 | ★★★ |
| 49 | [子数组最大累加和](049_max_subarray/README.md) | class070 ~ 071 | ★★★ 有 12 道题，分四次学 |
| 50 | [最长递增子序列](050_lis/README.md) | class072 | ★★ |
| 51 | [背包](051_knapsack/README.md) | class073 ~ 075 | ★★★ 有 16 道题，分八次学。01 背包、分组背包、完全背包、多重背包，一次讲完 |
| 52 | [区间动态规划](052_interval_dp/README.md) | class076 ~ 077 | ★★★ 有 12 道题，分四次学 |
| 53 | [树形动态规划](053_tree_dp/README.md) | class078 ~ 079 | ★★★ 站在一个节点上，向子树要信息；dfn 序；树上的背包 |
| 54 | [状态压缩动态规划](054_bitmask_dp/README.md) | class080 ~ 081 | ★★★ 用一个整数表示哪些用过了；n 不超过 20 就想到它 |
| 55 | [动态规划：少试一些](055_dp_optimize_enumeration/README.md) | class082 ~ 083 | ★★★ 买卖股票六道题；把"每格要试很多种"变快 |
| 56 | [数位动态规划](056_digit_dp/README.md) | class084 ~ 085 | ★★★ 一到 n 里有几个数满足条件；一份模板，换"要记住什么" |
| 57 | [动态规划：写出具体的方案](057_restore_choice/README.md) | class086 | ★★ 不只算最多是多少，还要写出选了哪些 |
| 58 | [动态规划：看数据量选写法](058_dp_by_data_size/README.md) | class087（088 只有讲义） | ★★ 数太大不能当下标怎么办；最后有整个动态规划的总结 |
| 59 | [贪心](059_greedy/README.md) | class089 ~ 094 | ★★★ 有 35 道题，分十二次学。怎么确认贪心是对的；按什么排序；先选上再反悔；最远能到哪 |
| 60 | [博弈：必胜必败、Nim、SG 值](060_game_theory/README.md) | class095 ~ 096 | ★★ 两个人轮流玩，谁会赢；先打表找规律；把大游戏拆成小游戏 |
| 61 | [质数](061_primes/README.md) | class097 | ★★★ 试到根号 n；分解质因数；一次筛出几百万个质数；很大的数用 Miller-Rabin |
| 62 | [快速幂和矩阵快速幂](062_matrix_power/README.md) | class098 | ★★★ n 有 10¹⁸ 也能马上算出第 n 项；把"走一步"写成一张表 |
| 63 | [逆元、组合数、容斥](063_inverse_and_inclusion_exclusion/README.md) | class099 | ★★★ 要取余的时候怎么做除法；直接数很难，就用总数减 |
| 64 | [KMP：字符串匹配](064_kmp/README.md) | class100 ~ 101 | ★★★ 不匹配的时候，不用从头再来；用 next 数组找循环节 |
| 65 | [AC 自动机](065_ac_automaton/README.md) | class102 | ★★ 一次找很多个单词：前缀树加 KMP |
| 66 | [回文（Manacher）和 Z 函数](066_manacher_and_z/README.md) | class103 ~ 104 | ★★ 走一遍，求出所有的回文；从每个位置开始，和开头有几个一样 |
| 67 | [哈希](067_hash/README.md) | class105 ~ 106 | ★★★ 有 10 道题，分三次学。把一段字符变成一个数，马上看出两段一不一样；哈希表、布隆过滤器、一致性哈希 |
| 68 | [面试里常聊的题](068_interview_puzzles/README.md) | class107 | ★ 等概率地选；内存放不下怎么办；囚徒问题 |
| 69 | [树状数组](069_binary_indexed_tree/README.md) | class108 ~ 109 | ★★★ 有 10 道题，分三次学。一边改一边求和；数逆序对 |
| 70 | [线段树](070_segment_tree/README.md) | class110 ~ 115 | ★★★ 有 31 道题，分九次学。一段一起改，一段一起问；懒更新；扫描线 |
| 71 | [摩尔投票](071_moore_voting/README.md) | class116 | ★★ 面试常考。只用两个变量，找出超过一半的数；切成几段分开做，再合起来 |
| 72 | [倍增和 ST 表](072_doubling_and_sparse_table/README.md) | class117 | ★★★ 走 10 亿步，变成走 30 次；数组不会变的时候，看两个数就知道一段里最大的是几 |
| 73 | [树上倍增和最近公共祖先](073_lowest_common_ancestor/README.md) | class118 ~ 119 | ★★★ 有 8 道题，分三次学。往上跳很多步；两个点往上走，在哪里碰头；从 a 到 b 的一段路，有多长、最小的是几 |
| 74 | [树的重心](074_tree_centroid/README.md) | class120 | ★★ 拿掉它，剩下的每一块都不超过一半；大家都去那里集合，走的路加起来最少 |
| 75 | [树的直径](075_tree_diameter/README.md) | class121 | ★★★ 树上最远的两个点，走两遍就能找到；加一条边，让它变长或者变短；在直径上选一段 |
| 76 | [树上差分](076_tree_difference/README.md) | class122 | ★★★ 很多条路，每个点、每条边被走过几次；每条路只改 4 个地方，最后从下往上加一遍；和树形 dp、二分答案合在一起 |
| 77 | [换根 dp](077_rerooting/README.md) | class123 | ★★★ 每个点都当一次根，只把树走两遍；答案只差一点、减掉自己这一边、要记第二大 |
| 78 | [Morris 遍历](078_morris_traversal/README.md) | class124 | ★★ 面试可以聊。不用递归，也不用栈，走完一棵二叉树：借用空着的指针，走完左边就能回来 |
| 79 | [轮廓线 dp 和三进制状压](079_broken_profile_dp/README.md) | class125 ~ 126 | ★★ 笔试、比赛会考。表格的列很少，一格一格地填，只记住每一列最近的一格；一格有三四种情况，就用三进制 |
| 80 | [动态规划：状态怎么定](080_dp_better_state/README.md) | class127 ~ 128 | ★★★ 有 12 道题，分三次学。只记会影响后面的；来回走两趟，看成两个人一起走；下标太大，就压短，或者和答案换过来 |
| 81 | [动态规划：倍增](081_doubling_dp/README.md) | class129 | ★★ 笔试、比赛会考。要走很多很多步的题：先想好走一步是什么、要记什么，再一次一次地翻倍 |
| 82 | [动态规划：单调队列和单调栈](082_dp_monotonic/README.md) | class130 | ★★ 笔试、比赛会考。从前面固定的一段里挑最好的，用单调队列；式子里有 i 又有 j，先拆开再用 |
| 83 | [动态规划：树状数组和线段树](083_dp_tree_structures/README.md) | class131 | ★★ 比赛会考。只能接在不比它大的数后面，用树状数组；前面每个的值还会变，用线段树 |
| 84 | [动态规划：先算好再用](084_dp_precompute/README.md) | class132 | ★★ 笔试、比赛会考。最里面那一层循环，问的是一段的和、最大、最小，就先算好，少一层循环 |
| 85 | [高斯消元](085_gaussian_elimination/README.md) | class133 ~ 135 | ★★ 比赛会考，笔试少见。很多个数不知道，只知道它们怎么加起来，就列成方程组来解。开关、星期几，也是一样的做法 |
| 86 | [线性基](086_linear_basis/README.md) | class136 ~ 137 | ★★ 比赛会考，笔试少见。随便选几个数，异或起来：一大堆数换成几十个，就能马上说出最大是多少、能得到几种、第 k 小是几 |
| 87 | [01 分数规划](087_fractional_programming/README.md) | class138 | ★★ 比赛会考，笔试少见。几个数的和 ÷ 几个数的和，要最大：先猜一个答案，除法就变成了加减，再和背包、最小生成树、负环合在一起 |
| 88 | [裴蜀定理和扩展欧几里得](088_exgcd/README.md) | class139 ~ 140 | ★★ 比赛会考，笔试少见。几种步子可以往前往后，能走到哪里；ax + by = c 怎么求整数答案，怎么推出所有的；模数不是质数，也能求逆元 |
| 89 | [中国剩余定理](089_crt/README.md) | class141 | ★★ 比赛会考，笔试少见。一个数除以几个数，分别余几，把这个数求出来。除数互质，一个条件凑一块；不互质，一个一个地合并。要先会第 88 章 |
| 90 | [差分约束](090_difference_constraints/README.md) | class142 | ★★ 比赛会考，笔试少见。一堆"谁最多比谁大几"，每一句是一条边：有没有矛盾，看负环；最多能差多少，求最短路。要先会第 45 章 |
| 91 | [同余最短路](091_congruence_shortest_path/README.md) | class143 | ★★ 比赛会考，笔试少见。几种数，每种随便用几个，在 10¹² 以内能凑出几个，最大的凑不出来的是几：按余数分组，每组只记最小的。要先会第 45 章 |
| 92 | [二项式定理和杨辉三角](092_binomial_theorem/README.md) | class144 | ★★ 比赛会考，笔试少见。(a + b) 的 n 次方展开以后，前面的数就是组合数。模数不是质数，就用杨辉三角；数组不能变小，就变成分糖。要先会第 63 章 |
| 93 | [二项式反演](093_binomial_inversion/README.md) | class145 | ★★ 比赛会考，笔试少见。问"正好 k 个"，就先挑 k 个一定满足、别的不管，再用一个公式变回来。要先会第 63、92 章 |
| 94 | [康托展开、约瑟夫环、完美洗牌](094_cantor_josephus_shuffle/README.md) | class146 | ★★ 比赛会考，笔试少见。排列是第几个，每一位看后面有几个比它小；约瑟夫环从只剩 1 个人倒着推；左右交叉不用另外的数组 |
| 95 | [卡特兰数](095_catalan/README.md) | class147 | ★★ 比赛会考，笔试少见。数到哪里都不能少、分成左右两边各做各的，答案都是 1、1、2、5、14、42……；看 n 有多大、除以几，选一种算法 |
| 96 | [平衡树（有序表）](096_balanced_tree/README.md) | class148 ~ 153 | ★★ 比赛会考，笔试少见。一堆数一边加一边删，随时问排第几、第几个是谁；六种不让它变慢的办法，最常用的是 FHQ Treap 和 Splay：还能把一排数插、删、倒过来，问一段的和 |
| 97 | [左偏树](097_leftist_tree/README.md) | class154、155 | ★★ 比赛会考，笔试少见。两堆合成一堆，只走二三十步；中间的数也能删，一整堆能一起乘，旧的堆还能留着，用来求最小的 k 个和、第 k 短的路。要先会第 13、39 章 |
| 98 | [带权并查集](098_weighted_union_find/README.md) | class156 | ★★ 比赛会考，面试偶尔也考。不光知道两个在不在一起，还知道差多少：差几米、隔几艘、是几倍、谁吃谁；还能找出哪一句是假话。有 9 道题，分四次学。要先会第 39 章 |
| 99 | [可持久化线段树](099_persistent_segment_tree/README.md) | class157、158 | ★★ 比赛会考，笔试少见。也叫主席树。每改一次，旧的样子都还留着，随时能回去看、接着改；两个版本相减，问一段里第几小、树上一条路的第几小。有 10 道题，分四次学。要先会第 70 章 |
| 100 | [可持久化前缀树](100_persistent_trie/README.md) | class159 | ★★ 比赛会考，笔试少见。每放一个数，旧的前缀树都还留着；在第 l～r 个数里、树上一条路上、一棵子树里，选一个和 x 异或最大的；还能问第 k 大、前 k 大的和。有 7 道题，分三类。要先会第 30、99 章 |
| 101 | [树套树](101_tree_in_tree/README.md) | class160 | ★★ 比赛会考，笔试少见。外面一棵树，每一格里再放一棵树，同时管两个条件；数随时会改，也能问第 l～r 个数里第 k 小的；还有带修改的逆序对、树上路径第 k 大。有 7 道题，分四类。要先会第 69、99 章 |
| 102 | [树链剖分](102_heavy_light/README.md) | class161、162 | ★★ 比赛会考，笔试少见。把一棵树切成很多条链，一条路只剩下很少几段，一边改一边问路上的和、最大的、几段颜色；数写在边上也能做；还有另外两种切法，用来找第 k 个祖先、数每一层有几个点。有 14 道题，分五次学。要先会第 53、70、73 章 |
| 103 | [树上启发式合并](103_dsu_on_tree/README.md) | class163 | ★★ 比赛会考，笔试少见。每个点都要问自己的子树：有几种颜色，哪种最多，是不是一样多，某一层有几个。只用一个桶，从下往上，一条链一条链地做；还有子树里最长的路，和只连边、不断边的森林。有 7 道题，分四类。要先会第 102 章 |
| 104 | [Kruskal 重构树](104_kruskal_tree/README.md) | class164 | ★★ 比赛会考，笔试少见。把一条一条加边的过程记成一棵树。问路上最大的边最小是几，就找最近公共祖先；只能走不超过 x 的边，就往上跳，找到一棵子树，再问有几个点、最近的有多远、第 k 大是几；还能一边删边一边问。有 7 道题，分三类。要先会第 42、73 章 |
| 105 | [可撤销并查集、可持久化并查集](105_rollback_union_find/README.md) | class165 | ★★ 比赛会考，笔试少见。让并查集退回去：不压缩路径，只做小挂大，每合并一次记一笔，倒着退；每个旧的样子都要留着，就放进可持久化数组。有 4 道题，分两类。要先会第 39、42、99 章 |
| 106 | [线段树分治](106_segment_tree_divide_conquer/README.md) | class166、167 | ★★ 比赛会考，笔试少见。一会儿加、一会儿删，可是删不掉，就先把操作全都读完：每件东西有一段在的时间，挂到线段树上，从上往下走，走进来就加，走出去就退。图上加边删边、问能不能分成两队、来了又走的背包、异或起来最小的路，都能做。有 14 道题，分六次学。要先会第 70、105 章 |
| 107 | [整体二分](107_parallel_binary_search/README.md) | class168、169 | ★★ 比赛会考，笔试少见。要问很多次，每一问自己都能二分，就把所有的问放在一起二分，东西只放一遍：一段里、一个矩形里第 k 小，第几次才够，数会改也能问，还能用在树上；换成按位置分，左右两半合起来也行。有 9 道题，分四次学。要先会第 36、69 章 |
| 108 | [CDQ 分治](108_cdq_divide_conquer/README.md) | class170、171 | ★★ 比赛会考，笔试少见。好几个条件要同时满足，问有几个、加起来是多少、最大是几：一个条件先排好，一个归并，一个交给树状数组，不用写树套树。一边改一边问，先后也当成一个条件；还能用来算 dp，四个条件就再套一层。有 12 道题，分五次学。要先会第 11、69 章 |
| 109 | [分块和根号分治](109_sqrt_decomposition/README.md) | class172 ~ 175 | ★★ 比赛会考，笔试少见。左右两半的答案合不起来，线段树做不了的时候用：切成一块一块的，整块的用准备好的答案，零散的一个一个看，问一次只要几百步。一段里第 k 小、哪种最多、有几对逆序对、一样的数一起改，都能做；还能给时间、重量、操作分块，在树上分块。每隔几个取一个的题，用根号分治：小的先算好，大的直接走。有 26 道题，分九次学。要先会第 04 章，第 5 次还要会第 73、102 章，第 7 次第 43、59 章，第 8 次第 39、105 章 |
| 110 | [莫队](110_mo_algorithm/README.md) | class176～179 | ★★ 比赛会考，笔试少见。问很多很多段，左右两半又合不起来：把所有的问先读进来，换一个先后，让窗口少走路，放一个、拿一个都只要一步。有几种数、最多的出现几次、有几对异或起来是 k，都能做；中间还能改数，拿不出去就退回去，放不进来就反过来，树上的一条路也行，放一个很慢的就先记账。有 28 道题，分十一次学。要先会第 34 章，第 6 次还要会第 73 章，第 10、11 次要会第 70 章和第 19 章 |
| 111 | [虚树](111_virtual_tree/README.md) | class180 | ★★ 比赛会考，笔试少见。一棵树不变，问很多次，每次只给几个点，所有的 k 加起来不多：把这几个点，和路碰头的地方，变成一棵很小的树，只在小树上算。最少占领几个城市、两两修通道、炸桥、每个点归最近的管、病毒谁先到、走一圈拿宝物。要先会第 53 章和第 73 章 |
| 112 | [线段树的合并与分裂](112_segment_tree_merge_split/README.md) | class181、182 | ★★ 比赛会考，笔试少见。树上每个点手里都有一份名单，要一路往上交：一份名单一棵线段树，两棵合成一棵，走一步就少一格，几十万次加起来也不慢。子树里比自己大的有几个、一群岛里第 k 小、左右可以换的时候逆序对最少几对、一条路上的点都多一样东西、树形 dp 的两张表合成一张，都能做；还能把一棵拆成两棵，拆了再合。有 10 道题，分四次学。要先会第 70 章的动态开点，第 2 次还要会第 76 章，第 3 次还要会第 53 章 |
| 113 | [点分治和点分树](113_centroid_decomposition/README.md) | class183～185 | ★★ 比赛会考，笔试少见。树上有几条路满足条件，或者最好的路是哪一条：挑一个最中间的点当头，先只管经过它的路，路就变成了两半；算完把它拿掉，剩下的几块各做一遍，十几层就切完了。正好长 k、不超过 k、又管长度又管边数、中位数最大、路上的字母是重复的单词，都能做；选一个点让最远的最近、选一片连着的点、一段编号里最近的两个点，也能这样切。点上的数会改，或者要问一个、答一个，就把切的样子存下来，变成点分树：离 x 不超过 k 步的加起来是多少、补给站放在哪里最省、最远的两个黑点，都只要往上走十几步。有 22 道题，分六次学。要先会第 74 章的重心，第 2、5、6 次还要会树状数组，第 3 次还要会线段树、二分答案、单调队列和哈希，第 4 次还要会树上的背包 |
| 114 | [一步求出最近公共祖先](114_constant_time_lca/README.md) | class186 | ★★ 比赛会考，笔试少见。把树排成一排数，最近公共祖先就是一段里最小的那个，看表里的两格就知道，问几千万次也不慢；只要隔多远，连是谁都不用查。还把五种求法放在一起量，说清楚什么时候用哪一种。只有一道题，用两种办法各做一遍。要先会第 73 章，还有第 72 章的 ST 表、第 53 章的 dfn 序 |
| 115 | [边分治和边分树](115_edge_decomposition/README.md) | class187 | ★★ 比赛里的难题才用，笔试不考。点分治每次拿掉一个点，剩下的块可能很多；剪断一条边，正好只有两块，两边配一配就行。路上的点数乘最小的数、颜色差不多的路全都乘起来，都这样做。把切的样子存下来，就是边分树，能像线段树一样可持久化、两棵合成一棵：一段编号里的点到 x 一共多远、一个式子里有两棵树的最近公共祖先、三棵树上加起来最远的两个点。有 5 道题，分两类。要先会第 113 章的点分治，题目 3 还要会第 99 章，题目 4、5 还要会第 112 章，题目 5 还要会第 114 章 |
| 116 | [欧拉路径](116_euler_path/README.md) | class188 | ★★ 力扣上有几道，比赛里常见。每条边正好走一次：数一数每个点的边，就知道走不走得完、从哪里开始；走不动了才记下来，最后倒过来。首尾要接上的题，都是它：数对、单词、字母对。一串数字，装下所有的密码，也是它。最后变一变：拆成一圈一圈、几条边粘成一条、每条边至少走一次走得最少。有 11 道题，分四次学 |
| 117 | [强连通分量和缩点](117_strongly_connected/README.md) | class189 ~ 190 | ★★ 比赛里很常见，力扣上不多。互相都能走到的点分在一块，就是强连通分量；把一块缩成一个点，图里就没有圈了，再数一数、或者按顺序算一遍，就是答案。至少从几个地方开始、至少加几条边、路可以重复走最多拿多少、随便两个点都有一边能走到，都是它；局域网里不花时间、装软件绕成了圈、分糖果，也要先缩点。先学递归的写法，再学自己开一个栈，几十万个点也不会崩溃。有 19 道题，分七次学 |
| 118 | [割边、边双连通分量和缩点](118_bridges/README.md) | class191 ~ 192 | ★★ 比赛里很常见，力扣上不多。一条边断开了，就有人走不到了，叫割边；断开哪一条都还连着的点，分成一块，缩成一个点，剩下的就是一棵树，以前学过的树上的办法都能用。至少再加几条边就没有割边、每条边只能走一次还能不能拿到东西、怎么改成单行道还能互相走到、不管怎么走都要经过哪些边、敌人会切断一条路有几种安排，都是它。缩完的树不用存，看块的编号，就知道谁在上面。有 14 道题，分六次学 |
| 119 | [割点、点双连通分量和圆方树](119_cut_vertices/README.md) | class193 ~ 194 | ★★ 比赛里很常见，力扣上不多。拿走一个点，就有人走不到了，叫割点；随便拿走哪一个点，剩下的都还连着，这样的点分成一块，割点会在好几块里。拿走一个点最多剩几片、不管怎么走都要经过哪些点、一个一个地夺回来还不能断开、设几个出口塌了哪里都逃得出去、坐成一圈人数要是奇数，都是它。和割边的写法很像，哪里不一样，有一张表放在一起比。后半章讲圆方树：每一块多放一个点，把图变成一棵树。问很多次，从 a 到 b 一定要经过谁、一路上最便宜能碰到多少、拿走一个点有几对走不到、一群人里有没有谁会断开，都能在树上算。有 18 道题，分七次学 |
| 120 | [优化建图](120_graph_build_optimize/README.md) | class195 | ★★ 比赛会考，力扣上不多。一条边要连一整段的点，边多得建不出来：把一段拆成几个格子，只往格子连边，几十条就够，走起来和原来一样。图建好了，照样求最短路、排先后、缩成一块。一段连一段，中间放一个站；有 k 次不花钱、这几个数比剩下的都大、一个炸弹炸了带着一段都炸，都是它。后半章把一段换成树上的一条路：切成链，或者往上数 2 个、4 个、8 个各放一格。有 8 道题，分三次学 |
| 121 | [2-SAT，和更多的优化建图](121_two_sat/README.md) | class196 ~ 198 | ★★ 比赛里很常见，力扣上不多。每样东西只有两种选法，选了这个，就一定要选那个：每句话画成一条边，反过来的一条也连上，再用第 117 章的强连通分量，就知道做不做得到，还能写出一种做法。每个党选一个代表、两两讨厌的不能做同一种任务、分成两队有几种分法，都是它。选法不止两种，就拆成到没到 1、到没到 2；一群里最多选一个，就排成一行，每个多放一格，不用两两连。边还是太多，就借线段树、前缀树、并查集来少连。后半章接着第 120 章，再学几种少连边的办法：点是一个一个来的，就每次都放新的一版；两个数、三个数都要比，就用 CDQ。学会了，再用回 2-SAT 里：分成两份，k 最小是几；能不能分成一模一样的两份。有 19 道题，分六次学 |
| 122 | [基环树](122_unicyclic_graph/README.md) | class199 | ★★ 比赛里很常见，力扣上有几道。n 个点、n 条边连在一起，就是一个环，环上挂着树，叫基环树；每个人都有一个最讨厌的人、最喜欢的人，画出来也是它。两个办法：先把树收到环上，再绕着环走一圈；或者在环上断开一条边，变成一棵树，再想清楚怎么把这条边补回来。挨着的不能都选、最长的一条路、拆一条边让最远的两个点尽量近、边会改还要问最短的路、字典序最小的走法，都是它。有 8 道题，分四次学 |
| 123 | [仙人掌](123_cactus/README.md) | class200 | ★★ 比赛会考，力扣上没有。图里有很多个环，可是每条边最多只在一个环上，叫仙人掌，可以一个环一个环地对付。先深搜一遍，往上爬一圈，把环都找出来。只算一个答案的，从下往上算，碰到环，等环上的点都算好了，再绕一圈；要问很多次的，给每个环放一个方点，变成一棵圆方树，最近公共祖先、虚树、树链剖分就都能接着用。去掉几条边还都连着、挨着的不能都选、边不重复最多走几条、最远的两个点、问很多次隔多远、把一条路上的点都换颜色，都是它。有 8 道题，分四次学 |
| 124 | [Link-Cut Tree（动态树）](124_link_cut_tree/README.md) | class201 ~ 204 | ★★ 比赛会考，力扣上没有。一棵树，边一会儿断开，一会儿连上，来一问就答一问：一条路上的和、最大的数、通不通、最近公共祖先，平均每次都是 O(log n)。也是把树切成很多条链，可是链随时会换，每条链放在一棵 Splay 里。一条路一起加、一起乘、一起染色，一边加边一边维护最小生成树，把环缩成一个点来问割边，问一棵子树有几个点，只用一段编号的边有几块，都能做。有 29 道题，分十次学。要先会第 96、102 章 |
| 125 | [K-D 树](125_kd_tree/README.md) | class205、206 | ★★ 比赛会考，力扣上很少见。平面上有很多点，轮着按横坐标、纵坐标分，分成一棵二叉树，每一片外面套一个框，看一眼框，就能整片丢掉：问一个矩形里的和，最多看 O(√n) 片；问最近的、第 k 远的，平常只看几十片，最坏全都要看。一边加点一边问，太歪了就重新分，或者存成很多棵；一整块一起加、点没了、点搬家了，也都能接着问。还能放进树状数组、线段树里，或者拿来优化建图。有 13 道题，分五次学 |

## 怎么学

按顺序学，后面的章节会用到前面的知识。文件夹名字最前面的三位数字，就是第几章：`001` 是第 1 章，`010` 是第 10 章，文件列表从上往下就是学的顺序。

每道题都这样做：

1. **看讲解**：读这道题的部分，拿纸跟着例子走一遍。
2. **合上，说思路**：能说出"第一步做什么、第二步做什么、为什么是对的"，才算看懂。说不出来就再看一遍。
3. **自己写**：讲解里出现"现在去写"时，停下来自己写，去提交。先不要看 `.cpp`。
4. **卡住了**：想 20 ~ 30 分钟还没有头绪，就回去看讲解里的核心代码；写出来但是不对，先查"出错了怎么查"那张表，再用对数器找出错的数据（第 03 章）。
5. **对照代码**：通过之后再看 `.cpp`，比较和自己写的有什么不同，重点看注释里的"为什么"。
6. **做练习**：每章最后的"练习路线"，先做"必做"，有余力再做"巩固"和"挑战"。提示是折叠的，想过之后再点开。
7. **隔几天再写一次**：不看任何资料，能写出来才是真的会了。

一章不用一天学完。第 04、11、12、13、23、24、30、31、34、35、36、37、39、41、43、45、46、47、49、50、51、52、53、54、55、56、59、61、62、63、64、67、69、70、72、73、75、76、77 章比较重要，值得多花时间。

**同一章里的题，也按类型分好了。** 有 5 道题或者更多的章，开头都有一张表，写着分哪几类、每一类有哪几道题，点一下就能跳过去。比如第 51 章背包，分成 01 背包、分组背包、完全背包、多重背包……

题目多的章，**不用一次学完**，比如第 59 章贪心有 35 道。这些章的表，第一列写着"第几次"，一次学一行。学完一次，先去"练习路线"里，把写着这一次的题做了，再学下一次。

## 怎么运行

每个 `.cpp` 都是独立的完整程序，不依赖其他文件，需要支持 C++17 的 GCC：

```bash
g++ -std=c++17 -O2 -o a 004_binary_search/04_find_peak_element.cpp
```

```bash
./a
```

- 需要输入的程序，文件开头写了输入格式和样例，复制进去就行。
- 写着"输入：无"的，直接运行，会打印演示结果，或者用对数器自己检查自己。

自己写代码调试时，建议加上下面的参数，数组越界、整数溢出会直接报出是哪一行：

```bash
g++ -std=c++17 -g -fsanitize=address,undefined -o a 你的文件.cpp
```

## 怎么提交

| 题目来源 | 怎么提交 |
|---|---|
| 洛谷、牛客的 ACM 模式 | 整个文件直接提交 |
| 力扣、牛客的核心代码模式（普通题） | 复制 `提交区开始` 和 `提交区结束` 之间的函数，粘贴到 `class Solution { public:` 里面 |
| 力扣的设计题（如循环队列、LRU 缓存、前缀树） | 复制提交区里的整个 `struct`，直接替换掉平台给的 `class` |

提交区注释里写了"改名"的，记得把函数名或类名改成平台要求的。

自己写的代码，把全局变量搬进 `class Solution` 时，要注意两件事：

- **全局数组自动是 0，类里面的数组不是**，要写成 `bool used[20] = {};`
- **几百万个元素的大数组**，写成 `static inline int tr[N][26];`，前面的长度写成 `static const int N`，否则编译不过，或者爆栈

## 讲解的标准

每一章按照什么标准来写，见 [WRITING_GUIDE.md](WRITING_GUIDE.md)。后面的知识点会继续照着它写。

## 为什么用英文命名

Windows 上的 MinGW 编译器和 VS Code 调试器，遇到中文路径经常出错，所以文件夹和文件名都用英文，中文名见上面的目录。

## 和原库的对应关系

原库有些题写了两份几乎相同的代码（ACM 风格一份、填函数风格一份，或者 Java 一份、C++ 一份），这里合并成一份，算法没有减少。

<details>
<summary>点开查看每个 Java 文件对应哪个 C++ 文件</summary>

| 原库 | C++ |
|---|---|
| class001/LanguageConversion | 001_warmup/01_language_conversion.cpp |
| class002/Experiment | 001_warmup/02_experiment.cpp |
| class003/BinarySystem | 002_binary/01_binary_system.cpp |
| class004/SelectBubbleInsert | 003_simple_sort/01_select_bubble_insert.cpp |
| class005/Validator | 003_simple_sort/02_validator.cpp |
| class006/Code01_FindNumber | 004_binary_search/01_find_number.cpp |
| class006/Code02_FindLeft | 004_binary_search/02_find_left.cpp |
| class006/Code03_FindRight | 004_binary_search/03_find_right.cpp |
| class006/Code04_FindPeakElement | 004_binary_search/04_find_peak_element.cpp |
| class007/Complexity | 005_complexity/01_complexity.cpp |
| class009/ListReverse | 006_linked_list/01_pass_by_value.cpp、02_list_reverse.cpp |
| class010/MergeTwoLists | 006_linked_list/03_merge_two_lists.cpp |
| class011/AddTwoNumbers | 006_linked_list/04_add_two_numbers.cpp |
| class012/PartitionList | 006_linked_list/05_partition_list.cpp |
| class013/QueueStackAndCircularQueue | 007_queue_stack_deque/01_queue_stack.cpp、02_circular_queue.cpp |
| class014/ConvertQueueAndStack | 007_queue_stack_deque/03_queue_by_stacks.cpp、04_stack_by_queue.cpp |
| class015/GetMinStack | 007_queue_stack_deque/05_min_stack.cpp |
| class016/CircularDeque | 007_queue_stack_deque/06_circular_deque.cpp |
| class017/BinaryTreeTraversalRecursion | 008_binary_tree_traversal/01_traversal_recursion.cpp |
| class018/BinaryTreeTraversalIteration | 008_binary_tree_traversal/02_traversal_iteration.cpp |
| class019/Code01_FillFunction | 009_input_output/01_fill_function.cpp |
| class019/Code02_SpecifyAmount | 009_input_output/02_specify_amount.cpp |
| class019/Code03_StaticSpace | 009_input_output/03_static_space.cpp |
| class019/Code04_ReadByLine | 009_input_output/04_read_by_line.cpp |
| class019/Code05_Kattio | 009_input_output/05_special_input.cpp |
| class019/Code06_FastReaderWriter | 009_input_output/06_fast_reader_writer.cpp |
| class020/GetMaxValue | 010_recursion_master/01_get_max_value.cpp |
| class021/Code01_MergeSort、Code02_MergeSort | 011_merge_sort/01_merge_sort.cpp |
| class022/Code01_SmallSum1、Code01_SmallSum2 | 011_merge_sort/02_small_sum.cpp |
| class022/Code02_ReversePairs | 011_merge_sort/03_reverse_pairs.cpp |
| class023/Code01_QuickSort、Code02_QuickSort | 012_quick_sort/01_quick_sort.cpp |
| class024/RandomizedSelect | 012_quick_sort/02_randomized_select.cpp |
| class025/Code01_HeapSort、Code02_HeapSort | 013_heap/01_heap_sort.cpp |
| class026/Code01_HashSetAndHashMap | 014_hash_ordered_comparator/01_hash_set_and_map.cpp |
| class026/Code02_TreeSetAndTreeMap | 014_hash_ordered_comparator/02_tree_set_and_map.cpp |
| class026/Code03_Comparator | 014_hash_ordered_comparator/03_comparator.cpp |
| class027/Code01_MergeKSortedLists | 015_heap_problems/01_merge_k_sorted_lists.cpp |
| class027/Code02_MaxCover | 015_heap_problems/02_max_cover.cpp、03_meeting_rooms.cpp |
| class027/Code03_MinimumOperationsToHalveArraySum | 015_heap_problems/04_halve_array_sum.cpp |
| class028/Code01_RadixSort、Code02_RadixSort | 016_radix_sort/01_radix_sort.cpp |
| class030/Code01_SwapExclusiveOr | 017_xor/01_swap.cpp |
| class030/Code02_GetMaxWithoutJudge | 017_xor/02_get_max_without_judge.cpp |
| class030/Code03_MissingNumber | 017_xor/03_missing_number.cpp |
| class030/Code04_SingleNumber | 017_xor/04_single_number.cpp |
| class030/Code05_DoubleNumber1、Code05_DoubleNumber2 | 017_xor/05_double_number.cpp |
| class030/Code06_OneKindNumberLessMtimes | 017_xor/06_one_kind_less_m_times.cpp |
| class031/Code01_PowerOfTwo | 018_bit_tricks/01_power_of_two.cpp |
| class031/Code02_PowerOfThree | 018_bit_tricks/02_power_of_three.cpp |
| class031/Code03_Near2power | 018_bit_tricks/03_near_2_power.cpp |
| class031/Code04_LeftToRightAnd | 018_bit_tricks/04_range_bitwise_and.cpp |
| class031/Code05_ReverseBits | 018_bit_tricks/05_reverse_bits.cpp |
| class031/Code06_CountOnesBinarySystem | 018_bit_tricks/06_count_ones.cpp |
| class032/Code01_Bitset | 019_bitset/01_bitset.cpp |
| class032/Code02_DesignBitsetTest | 019_bitset/02_design_bitset.cpp |
| class033/BitOperationAddMinusMultiplyDivide | 020_bit_arithmetic/01_add_minus_multiply_divide.cpp、02_slow_multiply_mod.cpp |
| class034/Code01_IntersectionOfTwoLinkedLists | 021_linked_list_problems/01_intersection.cpp |
| class034/Code02_ReverseNodesInkGroup | 021_linked_list_problems/02_reverse_k_group.cpp |
| class034/Code03_CopyListWithRandomPointer | 021_linked_list_problems/03_copy_random_list.cpp |
| class034/Code04_PalindromeLinkedList | 021_linked_list_problems/04_palindrome_list.cpp |
| class034/Code05_LinkedListCycleII | 021_linked_list_problems/05_linked_list_cycle.cpp |
| class034/Code06_SortList | 021_linked_list_problems/06_sort_list.cpp |
| class035/Code01_SetAllHashMap | 022_data_structure_design/01_set_all_hash_map.cpp |
| class035/Code02_LRU | 022_data_structure_design/02_lru_cache.cpp |
| class035/Code03_InsertDeleteRandom | 022_data_structure_design/03_randomized_set.cpp |
| class035/Code04_InsertDeleteRandomDuplicatesAllowed | 022_data_structure_design/04_randomized_collection.cpp |
| class035/Code05_MedianFinder | 022_data_structure_design/05_median_finder.cpp |
| class035/Code06_MaximumFrequencyStack | 022_data_structure_design/06_freq_stack.cpp |
| class035/Code07_AllO1 | 022_data_structure_design/07_all_one.cpp |
| class036/Code01_LevelOrderTraversal | 023_binary_tree_problems/01_level_order.cpp |
| class036/Code02_ZigzagLevelOrderTraversal | 023_binary_tree_problems/02_zigzag_level_order.cpp |
| class036/Code03_WidthOfBinaryTree1、Code03_WidthOfBinaryTree2 | 023_binary_tree_problems/03_max_width.cpp |
| class036/Code04_DepthOfBinaryTree | 023_binary_tree_problems/04_depth.cpp |
| class036/Code05_PreorderSerializeAndDeserialize | 023_binary_tree_problems/05_preorder_serialize.cpp |
| class036/Code06_LevelorderSerializeAndDeserialize | 023_binary_tree_problems/06_level_serialize.cpp |
| class036/Code07_PreorderInorderBuildBinaryTree | 023_binary_tree_problems/07_build_tree.cpp |
| class036/Code08_CompletenessOfBinaryTree | 023_binary_tree_problems/08_check_complete.cpp |
| class036/Code09_CountCompleteTreeNodes | 023_binary_tree_problems/09_count_complete_nodes.cpp |
| class037/Code01_LowestCommonAncestor | 023_binary_tree_problems/10_lowest_common_ancestor.cpp |
| class037/Code02_LowestCommonAncestorBinarySearch | 023_binary_tree_problems/11_lca_of_bst.cpp |
| class037/Code03_PathSumII | 023_binary_tree_problems/12_path_sum.cpp |
| class037/Code04_BalancedBinaryTree | 023_binary_tree_problems/13_balanced_tree.cpp |
| class037/Code05_ValidateBinarySearchTree | 023_binary_tree_problems/14_validate_bst.cpp |
| class037/Code06_TrimBinarySearchTree | 023_binary_tree_problems/15_trim_bst.cpp |
| class037/Code07_HouseRobberIII | 023_binary_tree_problems/16_house_robber.cpp |
| class038/Code01_Subsequences | 024_classic_recursion/01_subsequences.cpp |
| class038/Code02_Combinations | 024_classic_recursion/02_subsets_with_dup.cpp |
| class038/Code03_Permutations | 024_classic_recursion/03_permutations.cpp |
| class038/Code04_PermutationWithoutRepetition | 024_classic_recursion/04_permutations_unique.cpp |
| class038/Code05_ReverseStackWithRecursive | 024_classic_recursion/05_reverse_stack.cpp |
| class038/Code06_SortStackWithRecursive | 024_classic_recursion/06_sort_stack.cpp |
| class038/Code07_TowerOfHanoi | 024_classic_recursion/07_hanoi.cpp |
| class039/Code01_BasicCalculatorIII | 025_nested_recursion/01_basic_calculator.cpp |
| class039/Code02_DecodeString | 025_nested_recursion/02_decode_string.cpp |
| class039/Code03_NumberOfAtoms | 025_nested_recursion/03_number_of_atoms.cpp |
| class040/NQueens | 026_n_queens/01_n_queens.cpp |
| class041/Code01_GcdAndLcm | 027_gcd_and_mod/01_gcd_and_lcm.cpp |
| class041/Code02_NthMagicalNumber | 027_gcd_and_mod/02_nth_magical_number.cpp |
| class041/Code03_SameMod | 027_gcd_and_mod/03_same_mod.cpp |
| class042/Code01_AppleMinBags1、Code01_AppleMinBags2 | 028_find_pattern/01_apple_min_bags.cpp |
| class042/Code02_EatGrass | 028_find_pattern/02_eat_grass.cpp |
| class042/Code03_IsSumOfConsecutiveNumbers | 028_find_pattern/03_sum_of_consecutive.cpp |
| class042/Code04_RedPalindromeGoodStrings | 028_find_pattern/04_red_good_strings.cpp |
| class043/Code01_KillMonsterEverySkillUseOnce | 029_guess_by_data_size/01_kill_monster.cpp |
| class043/Code02_SuperPalindromes、Code02_SuperPalindromesCPP1、Code02_SuperPalindromesCPP2 | 029_guess_by_data_size/02_super_palindromes.cpp |
| class043/Code03_IsPalindrome | 029_guess_by_data_size/03_is_palindrome.cpp |
| class044/Code01_TrieTree | 030_trie/01_trie_class.cpp |
| class044/Code02_TrieTree | 030_trie/02_trie_array.cpp |
| class045/Code01_CountConsistentKeys | 030_trie/03_consistent_keys.cpp |
| class045/Code02_TwoNumbersMaximumXor | 030_trie/04_max_xor.cpp |
| class045/Code03_WordSearchII | 030_trie/05_word_search_ii.cpp |
| class046/Code01_PrefixSumArray | 031_prefix_sum/01_range_sum.cpp |
| class046/Code02_LongestSubarraySumEqualsAim | 031_prefix_sum/02_longest_sum_k.cpp |
| class046/Code03_NumberOfSubarraySumEqualsAim | 031_prefix_sum/03_count_sum_k.cpp |
| class046/Code04_PositivesEqualsNegtivesLongestSubarray | 031_prefix_sum/04_equal_pos_neg.cpp |
| class046/Code05_LongestWellPerformingInterval | 031_prefix_sum/05_longest_wpi.cpp |
| class046/Code06_MakeSumDivisibleByP | 031_prefix_sum/06_make_sum_divisible.cpp |
| class046/Code07_EvenCountsLongestSubarray | 031_prefix_sum/07_even_vowels.cpp |
| class047/Code01_CorporateFlightBookings | 032_difference_array/01_flight_bookings.cpp |
| class047/Code02_ArithmeticSequenceDifference | 032_difference_array/02_arithmetic_diff.cpp |
| class047/Code03_WaterHeight | 032_difference_array/03_water_height.cpp |
| class048/Code01_PrefixSumMatrix | 033_2d_prefix_and_diff/01_region_sum.cpp |
| class048/Code02_LargestOneBorderedSquare | 033_2d_prefix_and_diff/02_bordered_square.cpp |
| class048/Code03_DiffMatrixLuogu | 033_2d_prefix_and_diff/03_carpet.cpp |
| class048/Code03_DiffMatrixNowcoder | 033_2d_prefix_and_diff/04_add_submatrix.cpp |
| class048/Code04_StampingTheGrid | 033_2d_prefix_and_diff/05_stamping.cpp |
| class048/Code05_StrongestForceField | 033_2d_prefix_and_diff/06_force_field.cpp |
| class049/Code01_MinimumSizeSubarraySum | 034_sliding_window/01_min_length_sum.cpp |
| class049/Code02_LongestSubstringWithoutRepeatingCharacters | 034_sliding_window/02_longest_unique.cpp |
| class049/Code03_MinimumWindowSubstring | 034_sliding_window/03_min_window.cpp |
| class049/Code04_GasStation | 034_sliding_window/07_gas_station.cpp |
| class049/Code05_ReplaceTheSubstringForBalancedString | 034_sliding_window/04_balanced_string.cpp |
| class049/Code06_SubarraysWithKDifferentIntegers | 034_sliding_window/05_k_distinct.cpp |
| class049/Code07_LongestSubstringWithAtLeastKRepeating | 034_sliding_window/06_at_least_k_repeating.cpp |
| class050/Code01_SortArrayByParityII | 035_two_pointers/01_parity_sort.cpp |
| class050/Code02_FindTheDuplicateNumber | 035_two_pointers/02_find_duplicate.cpp |
| class050/Code03_TrappingRainWater | 035_two_pointers/05_trap_rain.cpp |
| class050/Code04_BoatsToSavePeople | 035_two_pointers/03_boats.cpp |
| class050/Code05_ContainerWithMostWater | 035_two_pointers/04_max_container.cpp |
| class050/Code06_Heaters | 035_two_pointers/06_heaters.cpp |
| class050/Code07_FirstMissingPositive | 035_two_pointers/07_first_missing_positive.cpp |
| class051/Code01_KokoEatingBananas | 036_binary_search_answer/01_koko_bananas.cpp |
| class051/Code02_SplitArrayLargestSum | 036_binary_search_answer/02_split_array.cpp |
| class051/Code03_RobotPassThroughBuilding | 036_binary_search_answer/03_robot_jump.cpp |
| class051/Code04_FindKthSmallestPairDistance | 036_binary_search_answer/04_kth_pair_distance.cpp |
| class051/Code05_MaximumRunningTimeOfNComputers | 036_binary_search_answer/05_run_computers.cpp |
| class051/Code06_WaitingTime | 036_binary_search_answer/06_waiting_time.cpp |
| class051/Code06_WaitingTime2 | 036_binary_search_answer/07_complete_trips.cpp |
| class051/Code07_CutOrPoison | 036_binary_search_answer/08_cut_or_poison.cpp |
| class052/Code01_LeftRightLess | 037_monotonic_stack/01_left_right_less.cpp |
| class052/Code02_DailyTemperatures | 037_monotonic_stack/02_daily_temperatures.cpp |
| class052/Code03_SumOfSubarrayMinimums | 037_monotonic_stack/04_sum_of_minimums.cpp |
| class052/Code04_LargestRectangleInHistogram | 037_monotonic_stack/05_largest_rectangle.cpp |
| class052/Code05_MaximalRectangle | 037_monotonic_stack/06_maximal_rectangle.cpp |
| class052/Code06_MonotonicStackLuogu | 037_monotonic_stack/03_next_greater.cpp |
| class053/Code01_MaximumWidthRamp | 037_monotonic_stack/08_max_width_ramp.cpp |
| class053/Code02_RemoveDuplicateLetters | 037_monotonic_stack/09_remove_duplicate_letters.cpp |
| class053/Code03_BigFishEatSmallFish | 037_monotonic_stack/10_big_fish.cpp |
| class053/Code04_CountSubmatricesWithAllOnes | 037_monotonic_stack/07_count_submatrices.cpp |
| class054/Code01_SlidingWindowMaximum | 038_monotonic_queue/01_sliding_window_max.cpp |
| class054/Code02_LongestSubarrayAbsoluteLimit | 038_monotonic_queue/02_longest_abs_limit.cpp |
| class054/Code03_FallingWaterSmallestFlowerPot | 038_monotonic_queue/03_flowerpot.cpp |
| class055/Code01_ShortestSubarrayWithSumAtLeastK | 038_monotonic_queue/04_shortest_sum_k.cpp |
| class055/Code02_MaxValueOfEquation | 038_monotonic_queue/05_max_equation.cpp |
| class055/Code03_MaximumNumberOfTasksYouCanAssign | 038_monotonic_queue/06_assign_tasks.cpp |
| class056/Code01_UnionFindNowCoder | 039_union_find/01_union_find.cpp |
| class056/Code02_UnionFindLuogu | 039_union_find/02_union_find_short.cpp |
| class056/Code03_CouplesHoldingHands | 039_union_find/03_couples.cpp |
| class056/Code04_SimilarStringGroups | 039_union_find/04_similar_strings.cpp |
| class056/Code05_NumberOfIslands | 039_union_find/05_islands.cpp |
| class057/Code01_MostStonesRemovedWithSameRowOrColumn | 039_union_find/06_remove_stones.cpp |
| class057/Code02_FindAllPeopleWithSecret | 039_union_find/07_share_secret.cpp |
| class057/Code03_NumberOfGoodPaths | 039_union_find/08_good_paths.cpp |
| class057/Code04_MinimizeMalwareSpreadII | 039_union_find/09_malware_spread.cpp |
| class058/Code01_NumberOfIslands | 040_flood_fill/01_islands.cpp |
| class058/Code02_SurroundedRegions | 040_flood_fill/02_surrounded_regions.cpp |
| class058/Code03_MakingLargeIsland | 040_flood_fill/03_large_island.cpp |
| class058/Code04_BricksFallingWhenHit | 040_flood_fill/04_bricks.cpp |
| class059/Code01_CreateGraph | 041_topological_sort/01_build_graph.cpp |
| class059/Code02_TopoSortDynamicLeetcode | 041_topological_sort/02_course_order.cpp |
| class059/Code02_TopoSortDynamicNowcoder、Code02_TopoSortStaticNowcoder | 041_topological_sort/03_topo_sort.cpp |
| class059/Code03_TopoSortStaticLuogu | 041_topological_sort/04_smallest_order.cpp |
| class059/Code04_AlienDictionary | 041_topological_sort/05_alien_dictionary.cpp |
| class059/Code05_StampingTheSequence | 041_topological_sort/06_stamping.cpp |
| class060/Code01_FoodLines | 041_topological_sort/07_food_chains.cpp |
| class060/Code02_LoudAndRich | 041_topological_sort/08_loud_and_rich.cpp |
| class060/Code03_ParallelCoursesIII | 041_topological_sort/09_parallel_courses.cpp |
| class060/Code04_MaximumEmployeesToBeInvitedToAMeeting | 041_topological_sort/10_meeting.cpp |
| class061/Code01_Kruskal | 042_minimum_spanning_tree/01_kruskal.cpp |
| class061/Code02_PrimDynamic | 042_minimum_spanning_tree/02_prim.cpp |
| class061/Code02_PrimStatic | 042_minimum_spanning_tree/03_prim_indexed_heap.cpp |
| class061/Code03_Water_Leetcode、Code03_Water_Luogu | 042_minimum_spanning_tree/04_wells.cpp |
| class061/Code04_CheckingExistenceOfEdgeLengthLimit | 042_minimum_spanning_tree/05_limited_paths.cpp |
| class061/Code05_BusyCities | 042_minimum_spanning_tree/06_busy_cities.cpp |
| class062/Code01_AsFarFromLandAsPossible | 043_bfs/01_far_from_land.cpp |
| class062/Code02_StickersToSpellWord | 043_bfs/02_stickers.cpp |
| class062/Code03_MinimumObstacleRemovalToReachCorner | 043_bfs/03_remove_obstacles.cpp |
| class062/Code04_MinimumCostToMakeAtLeastOneValidPath | 043_bfs/04_valid_path.cpp |
| class062/Code05_TrappingRainWaterII | 043_bfs/05_trap_rain_2.cpp |
| class062/Code06_WordLadderII | 043_bfs/06_word_ladder_2.cpp |
| class063/Code01_WordLadder | 044_meet_in_the_middle/01_word_ladder.cpp |
| class063/Code02_SnacksWaysBuyTickets | 044_meet_in_the_middle/02_ticket_plans.cpp |
| class063/Code03_ClosestSubsequenceSum | 044_meet_in_the_middle/03_closest_sum.cpp |
| class063/Code04_PartitionMinimizeDifference | 044_meet_in_the_middle/04_split_array.cpp |
| class064/Code01_DijkstraLeetcode | 045_shortest_path/01_dijkstra.cpp、045_shortest_path/02_dijkstra_indexed_heap.cpp、045_shortest_path/03_network_delay.cpp |
| class064/Code01_DijkstraLuogu | 045_shortest_path/02_dijkstra_indexed_heap.cpp |
| class064/Code02_PathWithMinimumEffort | 045_shortest_path/04_min_effort.cpp |
| class064/Code03_SwimInRisingWater | 045_shortest_path/05_swim.cpp |
| class064/Code04_ShortestPathToGetAllKeys | 045_shortest_path/06_all_keys.cpp |
| class064/Code05_VisitCityMinCost | 045_shortest_path/07_electric_car.cpp |
| class064/Code06_FlightPath1 | 045_shortest_path/08_flight_path.cpp |
| class064/Code06_FlightPath2 | 045_shortest_path/08_flight_path.cpp |
| class065/Code01_AStarAlgorithm | 045_shortest_path/12_a_star.cpp |
| class065/Code02_Floyd | 045_shortest_path/09_floyd.cpp |
| class065/Code03_BellmanFord | 045_shortest_path/10_cheapest_flights.cpp |
| class065/Code04_SPFA | 045_shortest_path/11_negative_cycle.cpp |
| class066/Code01_FibonacciNumber | 046_dp_1d/01_fibonacci.cpp |
| class066/Code02_MinimumCostForTickets | 046_dp_1d/02_ticket_cost.cpp |
| class066/Code03_DecodeWays | 046_dp_1d/03_decode_ways.cpp |
| class066/Code04_DecodeWaysII | 046_dp_1d/04_decode_ways_2.cpp |
| class066/Code05_UglyNumberII | 046_dp_1d/05_ugly_number.cpp |
| class066/Code06_LongestValidParentheses | 046_dp_1d/06_longest_parentheses.cpp |
| class066/Code07_UniqueSubstringsWraparoundString | 046_dp_1d/07_wraparound_substrings.cpp |
| class066/Code08_DistinctSubsequencesII | 046_dp_1d/08_distinct_subsequences_2.cpp |
| class067/Code01_MinimumPathSum | 047_dp_2d/01_min_path_sum.cpp |
| class067/Code02_WordSearch | 047_dp_2d/02_word_search.cpp |
| class067/Code03_LongestCommonSubsequence | 047_dp_2d/03_lcs.cpp |
| class067/Code04_LongestPalindromicSubsequence | 047_dp_2d/04_longest_palindrome_subsequence.cpp |
| class067/Code05_NodenHeightNotLargerThanm | 047_dp_2d/05_count_trees.cpp |
| class067/Code06_LongestIncreasingPath | 047_dp_2d/06_longest_increasing_path.cpp |
| class068/Code01_DistinctSubsequences | 047_dp_2d/07_distinct_subsequences.cpp |
| class068/Code02_EditDistance | 047_dp_2d/08_edit_distance.cpp |
| class068/Code03_InterleavingString | 047_dp_2d/09_interleaving_string.cpp |
| class068/Code04_FillCellsUseAllColorsWays | 047_dp_2d/10_use_all_colors.cpp |
| class068/Code04_OnlineJudge | 047_dp_2d/10_use_all_colors.cpp |
| class068/Code05_MinimumDeleteBecomeSubstring | 047_dp_2d/11_delete_to_substring.cpp |
| class069/Code01_OnesAndZeroes | 048_dp_3d/01_ones_and_zeroes.cpp |
| class069/Code02_ProfitableSchemes | 048_dp_3d/02_profitable_schemes.cpp |
| class069/Code03_KnightProbabilityInChessboard | 048_dp_3d/03_knight_probability.cpp |
| class069/Code04_PathsDivisibleByK | 048_dp_3d/04_paths_divisible_by_k.cpp |
| class069/Code05_ScrambleString | 048_dp_3d/05_scramble_string.cpp |
| class070/Code01_MaximumSubarray | 049_max_subarray/01_max_subarray.cpp |
| class070/Code02_HouseRobber | 049_max_subarray/05_house_robber.cpp |
| class070/Code03_MaximumSumCircularSubarray | 049_max_subarray/02_circular_subarray.cpp |
| class070/Code04_HouseRobberII | 049_max_subarray/06_house_robber_2.cpp |
| class070/Code05_HouseRobberIV | 049_max_subarray/07_house_robber_4.cpp |
| class070/Code06_MaximumSubmatrix | 049_max_subarray/03_max_submatrix.cpp |
| class071/Code01_MaximumProductSubarray | 049_max_subarray/04_max_product.cpp |
| class071/Code02_MaxSumDividedBy7 | 049_max_subarray/11_sum_divisible_by_7.cpp |
| class071/Code03_MagicScrollProbelm | 049_max_subarray/10_magic_scroll.cpp |
| class071/Code04_MaximumSum3UnoverlappingSubarrays | 049_max_subarray/08_three_subarrays.cpp |
| class071/Code05_ReverseArraySubarrayMaxSum | 049_max_subarray/09_reverse_once.cpp |
| class071/Code06_DeleteOneNumberLengthKMaxSum | 049_max_subarray/12_delete_one_length_k.cpp |
| class072/Code01_LongestIncreasingSubsequence | 050_lis/01_lis.cpp |
| class072/Code02_RussianDollEnvelopes | 050_lis/02_russian_dolls.cpp |
| class072/Code03_MinimumOperationsToMakeArraykIncreasing | 050_lis/03_k_increasing.cpp |
| class072/Code04_MaximumLengthOfPairChain | 050_lis/04_pair_chain.cpp |
| class072/Code05_LongestNoDecreaseModifyKSubarray | 050_lis/05_modify_k.cpp |
| class073/Code01_01Knapsack | 051_knapsack/01_knapsack.cpp |
| class073/Code02_BuyGoodsHaveDiscount | 051_knapsack/02_discount_games.cpp |
| class073/Code03_TargetSum | 051_knapsack/03_target_sum.cpp |
| class073/Code04_LastStoneWeightII | 051_knapsack/04_last_stone.cpp |
| class073/Code05_DependentKnapsack | 051_knapsack/05_dependent_knapsack.cpp |
| class073/Code06_TopKMinimumSubsequenceSum | 051_knapsack/06_smallest_k_sums.cpp |
| class073/Code07_FindKthSum | 051_knapsack/07_kth_largest_sum.cpp |
| class074/Code01_PartitionedKnapsack | 051_knapsack/08_group_knapsack.cpp |
| class074/Code02_MaximumValueOfKcoinsFromPiles | 051_knapsack/09_coins_from_piles.cpp |
| class074/Code03_UnboundedKnapsack | 051_knapsack/10_unbounded_knapsack.cpp |
| class074/Code04_RegularExpressionMatching | 051_knapsack/11_regex_match.cpp |
| class074/Code05_WildcardMatching | 051_knapsack/12_wildcard_match.cpp |
| class074/Code06_BuyingHayMinimumCost | 051_knapsack/13_buy_hay.cpp |
| class075/Code01_BoundedKnapsack | 051_knapsack/14_bounded_brute.cpp |
| class075/Code02_BoundedKnapsackWithBinarySplitting | 051_knapsack/15_binary_split.cpp |
| class075/Code03_CherryBlossomViewing | 051_knapsack/16_cherry_blossom.cpp |
| class075/Code04_BoundedKnapsackWithMonotonicQueue | 051_knapsack/17_monotonic_queue.cpp |
| class075/Code05_MixedKnapsack | 051_knapsack/18_coins.cpp |
| class076/Code01_MinimumInsertionToPalindrome | 052_interval_dp/01_palindrome_insert.cpp |
| class076/Code02_PredictTheWinner | 052_interval_dp/02_predict_winner.cpp |
| class076/Code03_MinimumScoreTriangulationOfPolygon | 052_interval_dp/04_triangulation.cpp |
| class076/Code04_MinimumCostToCutAStick | 052_interval_dp/05_cut_stick.cpp |
| class076/Code05_BurstBalloons | 052_interval_dp/06_burst_balloons.cpp |
| class076/Code06_BooleanEvaluation | 052_interval_dp/07_boolean_evaluation.cpp |
| class077/Code01_MinimumInsertionsToMatch | 052_interval_dp/08_brackets.cpp |
| class077/Code02_Coloring | 052_interval_dp/09_strange_printer.cpp |
| class077/Code03_HeightAndChoir | 052_interval_dp/03_choir.cpp |
| class077/Code04_RemoveBoxes | 052_interval_dp/11_remove_boxes.cpp |
| class077/Code05_MinimumCostToMergeStones | 052_interval_dp/10_merge_stones.cpp |
| class077/Code06_CountDifferentPalindromicSubsequences | 052_interval_dp/12_distinct_palindromes.cpp |
| class078/Code01_LargestBstSubtree | 053_tree_dp/01_largest_bst.cpp |
| class078/Code01_LargestBstSubtreeNowcoder | 053_tree_dp/01_largest_bst.cpp |
| class078/Code02_MaximumSumBst | 053_tree_dp/02_max_sum_bst.cpp |
| class078/Code03_DiameterOfBinaryTree | 053_tree_dp/03_diameter.cpp |
| class078/Code04_DistributeCoins | 053_tree_dp/04_distribute_coins.cpp |
| class078/Code05_Dancing | 053_tree_dp/05_dancing.cpp |
| class078/Code06_BinaryTreeCameras | 053_tree_dp/06_cameras.cpp |
| class078/Code07_PathSumIII | 053_tree_dp/07_path_sum.cpp |
| class079/Code01_MinimumFuelCost | 053_tree_dp/08_fuel_cost.cpp |
| class079/Code02_LongestPathWithDifferentAdjacent | 053_tree_dp/09_different_adjacent.cpp |
| class079/Code03_HeightRemovalQueries | 053_tree_dp/10_removal_queries.cpp |
| class079/Code04_MinimumScoreAfterRemovals | 053_tree_dp/11_three_components.cpp |
| class079/Code05_CourseSelection1 | 053_tree_dp/12_course_selection.cpp |
| class079/Code05_CourseSelection2 | 053_tree_dp/13_course_selection_dfn.cpp |
| class080/Code01_CanIWin | 054_bitmask_dp/01_can_i_win.cpp |
| class080/Code02_MatchsticksToSquare | 054_bitmask_dp/02_matchsticks.cpp |
| class080/Code03_PartitionToKEqualSumSubsets | 054_bitmask_dp/03_partition_k.cpp |
| class080/Code04_TSP1 | 054_bitmask_dp/04_tsp.cpp |
| class080/Code04_TSP2 | 054_bitmask_dp/05_tsp_half_memory.cpp |
| class081/Code01_NumberOfWaysWearDifferentHats | 054_bitmask_dp/06_hats.cpp |
| class081/Code02_OptimalAccountBalancing | 054_bitmask_dp/07_account_balancing.cpp |
| class081/Code03_TheNumberOfGoodSubsets | 054_bitmask_dp/08_good_subsets.cpp |
| class081/Code04_DistributeRepeatingIntegers | 054_bitmask_dp/09_distribute_integers.cpp |
| class082/Code01_Stock1 | 055_dp_optimize_enumeration/01_stock_once.cpp |
| class082/Code02_Stock2 | 055_dp_optimize_enumeration/02_stock_unlimited.cpp |
| class082/Code03_Stock3 | 055_dp_optimize_enumeration/03_stock_twice.cpp |
| class082/Code04_Stock4 | 055_dp_optimize_enumeration/04_stock_k_times.cpp |
| class082/Code05_Stack5 | 055_dp_optimize_enumeration/05_stock_fee.cpp |
| class082/Code06_Stack6 | 055_dp_optimize_enumeration/06_stock_cooldown.cpp |
| class082/Code07_DiSequence | 055_dp_optimize_enumeration/07_di_sequence.cpp |
| class083/Code01_MaximumProfitInJobScheduling | 055_dp_optimize_enumeration/08_job_scheduling.cpp |
| class083/Code02_KInversePairsArray | 055_dp_optimize_enumeration/09_k_inverse_pairs.cpp |
| class083/Code03_FreedomTrail | 055_dp_optimize_enumeration/10_freedom_trail.cpp |
| class083/Code04_LongestSubarraySumNoMoreK | 055_dp_optimize_enumeration/11_longest_subarray.cpp |
| class083/Code04_LongestSubarraySumNoMoreK | 055_dp_optimize_enumeration/12_longest_subarray_linear.cpp |
| class084/Code01_CountNumbersWithUniqueDigits | 056_digit_dp/01_unique_digits.cpp |
| class084/Code02_NumbersAtMostGivenDigitSet | 056_digit_dp/03_given_digit_set.cpp |
| class084/Code03_CountOfIntegers | 056_digit_dp/02_count_of_integers.cpp |
| class084/Code04_CountSpecialIntegers | 056_digit_dp/04_special_integers.cpp |
| class084/Code04_NumbersWithRepeatedDigits | 056_digit_dp/05_repeated_digits.cpp |
| class085/Code01_WindyNumber | 056_digit_dp/06_windy.cpp |
| class085/Code02_MengNumber | 056_digit_dp/07_meng.cpp |
| class085/Code03_IntegersWithoutConsecutiveOnes | 056_digit_dp/08_no_consecutive_ones.cpp |
| class085/Code04_DigitCount1 | 056_digit_dp/09_digit_count.cpp |
| class085/Code04_DigitCount2 | 056_digit_dp/09_digit_count.cpp |
| class085/Code04_DigitCount3 | 056_digit_dp/10_digit_one.cpp |
| class085/FollowUpWindy | 056_digit_dp/06_windy.cpp |
| class086/Code01_LCS | 057_restore_choice/01_lcs.cpp |
| class086/Code02_SmallestSufficientTeam | 057_restore_choice/02_sufficient_team.cpp |
| class086/Code03_LIS | 057_restore_choice/03_lis_smallest.cpp |
| class086/Code04_Diving1 | 057_restore_choice/04_diving.cpp |
| class086/Code04_Diving2 | 057_restore_choice/04_diving.cpp |
| class087/Code01_BuyMonster | 058_dp_by_data_size/01_buy_monster.cpp |
| class087/Code02_PickNumbersClosedSum | 058_dp_by_data_size/02_pick_numbers.cpp |
| class087/Code03_PermutationLCS | 058_dp_by_data_size/03_permutation_lcs.cpp |
| class087/Code04_MakeArrayStrictlyIncreasing | 058_dp_by_data_size/04_make_increasing.cpp |
| class089/Code01_LargestNumber | 059_greedy/01_largest_number.cpp |
| class089/Code02_TwoCityScheduling | 059_greedy/02_two_city.cpp |
| class089/Code03_MinimumNumberEatOranges | 059_greedy/10_eat_oranges.cpp |
| class089/Code04_MeetingRoomsII | 059_greedy/03_meeting_rooms.cpp |
| class089/Code05_CourseScheduleIII | 059_greedy/07_course_schedule.cpp |
| class089/Code06_MinimumCostToConnectSticks1 | 059_greedy/09_merge_sticks.cpp |
| class089/Code06_MinimumCostToConnectSticks2 | 059_greedy/09_merge_sticks.cpp |
| class090/Code01_CuttingBamboo | 059_greedy/11_cut_bamboo.cpp |
| class090/Code02_MaximumProduct | 059_greedy/12_split_k.cpp |
| class090/Code03_MeetingMonopoly1 | 059_greedy/04_no_overlap.cpp |
| class090/Code03_MeetingMonopoly2 | 059_greedy/05_contests.cpp |
| class090/Code04_MeetingOneDay | 059_greedy/06_one_day_events.cpp |
| class090/Code05_IPO | 059_greedy/08_ipo.cpp |
| class090/Code06_AbsoluteValueAddToArray | 059_greedy/13_add_differences.cpp |
| class091/Code01_ShortestUnsortedContinuousSubarray | 059_greedy/14_shortest_unsorted.cpp |
| class091/Code02_SmallestRange | 059_greedy/24_smallest_range.cpp |
| class091/Code03_GroupBuyTickets1 | 059_greedy/23_group_tickets.cpp |
| class091/Code03_GroupBuyTickets2 | 059_greedy/23_group_tickets.cpp |
| class091/Code04_SplitMinimumAverageSum | 059_greedy/18_min_average_sum.cpp |
| class091/Code05_MinimalBatteryPower | 059_greedy/20_initial_energy.cpp |
| class091/Code06_LongestSameZerosOnes | 059_greedy/17_same_zeros_ones.cpp |
| class092/Code01_MinimizeDeviation | 059_greedy/25_min_deviation.cpp |
| class092/Code02_RabbitsInForest | 059_greedy/15_rabbits.cpp |
| class092/Code03_MinimumOperationsMakeSimilar | 059_greedy/19_make_similar.cpp |
| class092/Code04_Quiz | 059_greedy/21_quiz.cpp |
| class092/Code05_DivideArrayIncreasingSequences | 059_greedy/16_increasing_sequences.cpp |
| class092/Code06_MinimumNumberRefuelingStops | 059_greedy/22_refueling.cpp |
| class093/Code01_JumpGameII | 059_greedy/29_jump_game.cpp |
| class093/Code02_MinimumTaps | 059_greedy/30_water_garden.cpp |
| class093/Code03_StringTransforms | 059_greedy/33_string_transform.cpp |
| class093/Code04_CrossRiver | 059_greedy/31_cross_river.cpp |
| class093/Code05_SuperWashingMachines | 059_greedy/32_washing_machines.cpp |
| class094/Code01_EliminateMaximumMonsters | 059_greedy/26_monsters.cpp |
| class094/Code02_LargestPalindromicNumber | 059_greedy/27_largest_palindrome.cpp |
| class094/Code03_MaximumAveragePassRatio | 059_greedy/28_pass_ratio.cpp |
| class094/Code04_MinimumCostToHireWorkers | 059_greedy/34_hire_workers.cpp |
| class094/Code05_CuttingTree | 059_greedy/35_cutting_trees.cpp |
| class094/Code06_CookingPlan | 059_greedy/36_cooking_plan.cpp |
| class095/Code01_BashGame | 060_game_theory/01_bash_game.cpp |
| class095/Code02_PrimePowerStones | 060_game_theory/02_prime_power_stones.cpp |
| class095/Code03_NimGame | 060_game_theory/03_nim.cpp |
| class095/Code04_AntiNimGame | 060_game_theory/04_anti_nim.cpp |
| class095/Code05_FibonacciGame | 060_game_theory/09_fibonacci_game.cpp |
| class095/Code06_WythoffGame | 060_game_theory/10_wythoff_game.cpp |
| class096/Code01_BashGameSG | 060_game_theory/05_two_piles.cpp |
| class096/Code02_NimGameSG | 060_game_theory/05_two_piles.cpp |
| class096/Code03_TwoStonesBashGame | 060_game_theory/05_two_piles.cpp |
| class096/Code04_ThreeStonesPickFibonacci | 060_game_theory/06_three_piles_fibonacci.cpp |
| class096/Code05_EDGame1 | 060_game_theory/07_ed_game.cpp |
| class096/Code05_EDGame2 | 060_game_theory/07_ed_game.cpp |
| class096/Code06_SplitGame | 060_game_theory/08_split_game.cpp |
| class097/Code01_SmallNumberIsPrime | 061_primes/01_is_prime.cpp |
| class097/Code02_InputLong | 061_primes/05_miller_rabin.cpp |
| class097/Code02_LargeNumberIsPrime1 | 061_primes/05_miller_rabin.cpp |
| class097/Code02_LargeNumberIsPrime2 | 061_primes/05_miller_rabin.cpp |
| class097/Code02_LargeNumberIsPrime3 | 061_primes/05_miller_rabin.cpp |
| class097/Code02_LargeNumberIsPrime4 | 061_primes/05_miller_rabin.cpp |
| class097/Code03_PrimeFactors | 061_primes/02_prime_factors.cpp |
| class097/Code03_PrimeFactors | 061_primes/03_largest_component.cpp |
| class097/Code04_EhrlichAndEuler | 061_primes/04_count_primes.cpp |
| class098/Code01_QuickPower | 062_matrix_power/01_quick_power.cpp |
| class098/Code02_BigShow | 062_matrix_power/02_matrix_power.cpp |
| class098/Code02_FibonacciNumber | 062_matrix_power/03_fibonacci.cpp |
| class098/Code03_ClimbingStairs | 062_matrix_power/03_fibonacci.cpp |
| class098/Code04_TribonacciNumber | 062_matrix_power/04_tribonacci.cpp |
| class098/Code05_DominoTromino | 062_matrix_power/05_domino_tromino.cpp |
| class098/Code06_CountVowelsPermutation | 062_matrix_power/06_count_vowels.cpp |
| class098/Code07_StudentAttendanceRecordII | 062_matrix_power/07_attendance_record.cpp |
| class099/Code01_InverseSingle | 063_inverse_and_inclusion_exclusion/01_inverse.cpp |
| class099/Code02_InverseSerial | 063_inverse_and_inclusion_exclusion/02_inverse_1_to_n.cpp |
| class099/Code03_InverseFactorial | 063_inverse_and_inclusion_exclusion/03_combination.cpp |
| class099/Code04_NumberOfSubsetGcdK | 063_inverse_and_inclusion_exclusion/06_coprime_subsequences.cpp |
| class099/Code05_NumberOfBuyWay | 063_inverse_and_inclusion_exclusion/04_coin_shopping.cpp |
| class099/Code06_NumberOfMusicPlaylists | 063_inverse_and_inclusion_exclusion/05_music_playlists.cpp |
| class100/Code01_KMP | 064_kmp/01_kmp.cpp |
| class100/Code02_SubtreeOfAnotherTree | 064_kmp/02_subtree.cpp |
| class101/Code01_RepeatMinimumLength | 064_kmp/03_shortest_period.cpp |
| class101/Code02_DeleteAgainAndAgain | 064_kmp/04_censoring.cpp |
| class101/Code03_LinkedListInBinaryTree | 064_kmp/05_linked_list_in_tree.cpp |
| class101/Code04_FindAllGoodStrings | 064_kmp/06_good_strings.cpp |
| class102/Code01_ACAM | 065_ac_automaton/01_ac_automaton.cpp |
| class102/Code02_Counting | 065_ac_automaton/02_lucky_numbers.cpp |
| class103/Code01_Manacher | 066_manacher_and_z/01_manacher.cpp |
| class103/Code02_ExpandKMP | 066_manacher_and_z/07_z_function.cpp |
| class103/Code03_MinimumTimeToInitialStateII | 066_manacher_and_z/08_revert_word.cpp |
| class104/Code01_LongestPalindromeSubstring | 066_manacher_and_z/02_longest_palindrome.cpp |
| class104/Code02_NumberOfPalindromeSubstrings | 066_manacher_and_z/03_count_palindromes.cpp |
| class104/Code03_SplitMaximumPalindromes | 066_manacher_and_z/04_split_palindromes.cpp |
| class104/Code04_TopKOddLengthProduct | 066_manacher_and_z/05_top_k_odd.cpp |
| class104/Code05_LongestDoublePalindrome | 066_manacher_and_z/06_double_palindrome.cpp |
| class105/Code01_DifferentStrings | 067_hash/01_different_strings.cpp |
| class105/Code02_NumberOfUniqueString | 067_hash/02_equal_frequency.cpp |
| class105/Code03_SubstringHash | 067_hash/03_substring_hash.cpp |
| class105/Code04_RepeatedStringMatch | 067_hash/04_repeated_match.cpp |
| class105/Code05_ConcatenationAllWords | 067_hash/05_concatenation.cpp |
| class105/Code06_DNA | 067_hash/06_dna.cpp |
| class106/HashFunction | 067_hash/07_hash_function.cpp |
| class106 的讲义 | 067_hash/08_split_count.cpp |
| class106 的讲义 | 067_hash/09_hash_map.cpp |
| class106 的讲义 | 067_hash/10_bloom_filter.cpp |
| class106 的讲义 | 067_hash/11_consistent_hash.cpp |
| class107/Code01_ReservoirSampling | 068_interview_puzzles/01_reservoir.cpp |
| class107/Code07_PrisonersEscapeGame | 068_interview_puzzles/08_prisoners.cpp |
| class107 的讲义 | 068_interview_puzzles/02_bitmap.cpp |
| class107 的讲义 | 068_interview_puzzles/03_small_memory.cpp |
| class107 的讲义 | 068_interview_puzzles/04_external_sort.cpp |
| class107 的讲义 | 068_interview_puzzles/05_hot_words.cpp |
| class107 的讲义 | 068_interview_puzzles/06_multi_thread.cpp |
| class107 的讲义 | 068_interview_puzzles/07_uuid.cpp |
| class108/Code01_IndexTreeSingleAddIntervalQuery | 069_binary_indexed_tree/01_point_add_range_sum.cpp |
| class108/Code02_IndexTreeIntervalAddSingleQuery | 069_binary_indexed_tree/02_range_add_point_query.cpp |
| class108/Code03_IndexTreeIntervalAddIntervalQuery | 069_binary_indexed_tree/03_range_add_range_sum.cpp |
| class108/Code04_TwoDimensionSingleAddIntervalQuery | 069_binary_indexed_tree/04_2d_point_add_range_sum.cpp |
| class108/Code05_TwoDimensionIntervalAddIntervalQuery1 | 069_binary_indexed_tree/05_2d_range_add_range_sum.cpp |
| class108/Code05_TwoDimensionIntervalAddIntervalQuery2 | 069_binary_indexed_tree/05_2d_range_add_range_sum.cpp |
| class109/Code01_NumberOfReversePair1 | 069_binary_indexed_tree/06_inversions.cpp |
| class109/Code01_NumberOfReversePair2 | 069_binary_indexed_tree/06_inversions.cpp |
| class109/Code02_IncreasingTriples | 069_binary_indexed_tree/07_increasing_triples.cpp |
| class109/Code03_NumberOfLIS | 069_binary_indexed_tree/08_number_of_lis.cpp |
| class109/Code04_DifferentColors | 069_binary_indexed_tree/09_different_colors.cpp |
| class109/Code05_MinimumNumberOfMovesToMakePalindrome | 069_binary_indexed_tree/10_palindrome_moves.cpp |
| class110/Code01_SegmentTreeAddQuerySum | 070_segment_tree/02_range_add_range_sum.cpp |
| class110/Code02_SegmentTreeUpdateQuerySum | 070_segment_tree/03_range_set_range_sum.cpp |
| class110/Code03_SegmentTreeAddQueryMax | 070_segment_tree/04_range_add_range_max.cpp |
| class110/Code04_SegmentTreeUpdateQueryMax | 070_segment_tree/05_range_set_range_max.cpp |
| class110/Code05_SegmentTreeUpdateAddQuerySum | 070_segment_tree/06_range_set_add_range_sum.cpp |
| class110/Code06_SegmentTreeUpdateAddQueryMax | 070_segment_tree/07_range_set_add_range_max.cpp |
| class110/HowManySpace | 070_segment_tree/32_how_many_space.cpp |
| class110 的讲义 | 070_segment_tree/01_point_set_range_max.cpp |
| class111/Code01_FallingSquares | 070_segment_tree/13_falling_squares.cpp |
| class111/Code02_VasesAndFlowers | 070_segment_tree/20_vases_and_flowers.cpp |
| class111/Code03_SquareRoot | 070_segment_tree/26_range_square_root.cpp |
| class111/Code04_QueryModUpdate | 070_segment_tree/27_range_mod.cpp |
| class111/Code05_Posters1 | 070_segment_tree/14_posters.cpp |
| class111/Code05_Posters2 | 070_segment_tree/14_posters.cpp |
| class112/Code01_Switch | 070_segment_tree/08_switch_lights.cpp |
| class112/Code02_Bombs | 070_segment_tree/09_count_mines.cpp |
| class112/Code03_BoringSequence | 070_segment_tree/10_add_arithmetic_sequence.cpp |
| class112/Code04_DoubleString | 070_segment_tree/11_mean_and_variance.cpp |
| class112/Code04_MeanVariance1 | 070_segment_tree/11_mean_and_variance.cpp |
| class112/Code04_MeanVariance2 | 070_segment_tree/11_mean_and_variance.cpp |
| class112/ExtraQuestion | 070_segment_tree/12_color_board.cpp |
| class113/Code01_SequenceOperation | 070_segment_tree/17_sequence_operations.cpp |
| class113/Code02_LongestAlternateSubstring | 070_segment_tree/18_alternating_lr.cpp |
| class113/Code03_TunnelWarfare | 070_segment_tree/19_tunnel_houses.cpp |
| class113/Code04_Hotel | 070_segment_tree/21_hotel.cpp |
| class114/Code01_DynamicSegmentTree | 070_segment_tree/15_dynamic_nodes.cpp |
| class114/Code02_CountIntervals | 070_segment_tree/16_count_intervals.cpp |
| class114/Code03_SegmentTreeSetminQueryMaxSum1 | 070_segment_tree/28_range_chmin.cpp |
| class114/Code03_SegmentTreeSetminQueryMaxSum2 | 070_segment_tree/28_range_chmin.cpp |
| class114/Code04_SegmentTreeAddSetminQueryMaxSum | 070_segment_tree/29_range_add_chmin.cpp |
| class114/Code05_MaximumMinimumHistory1 | 070_segment_tree/30_history_max.cpp |
| class114/Code05_MaximumMinimumHistory2 | 070_segment_tree/30_history_max.cpp |
| class114/Code06_FakestPlayer1 | 070_segment_tree/31_range_chmin_chmax.cpp |
| class114/Code06_FakestPlayer2 | 070_segment_tree/31_range_chmin_chmax.cpp |
| class115/Code01_MinimumIntervalQuery1 | 070_segment_tree/22_minimum_interval.cpp |
| class115/Code01_MinimumIntervalQuery2 | 070_segment_tree/22_minimum_interval.cpp |
| class115/Code02_SkylineLeetcode1 | 070_segment_tree/23_skyline.cpp |
| class115/Code02_SkylineLeetcode2 | 070_segment_tree/23_skyline.cpp |
| class115/Code02_SkylineLuogu | 070_segment_tree/23_skyline.cpp |
| class115/Code03_AreaSum | 070_segment_tree/24_rectangle_area.cpp |
| class115/Code04_PerimeterSum | 070_segment_tree/25_rectangle_perimeter.cpp |
| class116/Code01_WaterKing | 071_moore_voting/01_majority_element.cpp |
| class116/Code04_SplitSameWaterKing | 071_moore_voting/03_split_same_majority.cpp |
| class116/Code05_MoreThanNK | 071_moore_voting/04_more_than_n_over_k.cpp |
| class116/Code06_FindSeaKing | 071_moore_voting/06_majority_in_range.cpp |
| class116 的讲义 | 071_moore_voting/02_face_down_ballots.cpp |
| class116 的讲义 | 071_moore_voting/05_vote_in_parts.cpp |
| class117/Code01_FlagPlan | 072_doubling_and_sparse_table/02_flag_plan.cpp |
| class117/Code02_SparseTableMaximumMinimum | 072_doubling_and_sparse_table/03_range_max_minus_min.cpp |
| class117/Code03_SparseTableGCD | 072_doubling_and_sparse_table/04_range_gcd.cpp |
| class117/Code04_FrequentValues1 | 072_doubling_and_sparse_table/05_most_frequent_count.cpp |
| class117/Code04_FrequentValues2 | 072_doubling_and_sparse_table/05_most_frequent_count.cpp |
| class117/TwoSmallQuestions | 072_doubling_and_sparse_table/06_two_small_questions.cpp |
| class117 的讲义 | 072_doubling_and_sparse_table/01_fewest_segments.cpp |
| class118/Code01_KthAncestor | 073_lowest_common_ancestor/01_kth_ancestor.cpp |
| class118/Code02_Multiply1 | 073_lowest_common_ancestor/03_lca_doubling.cpp |
| class118/Code02_Multiply2 | 073_lowest_common_ancestor/03_lca_doubling.cpp |
| class118/Code03_Tarjan1 | 073_lowest_common_ancestor/04_lca_offline.cpp |
| class118/Code03_Tarjan2 | 073_lowest_common_ancestor/04_lca_offline.cpp |
| class119/Code01_EmergencyAssembly1 | 073_lowest_common_ancestor/05_three_people.cpp |
| class119/Code01_EmergencyAssembly2 | 073_lowest_common_ancestor/05_three_people.cpp |
| class119/Code02_Trucking | 073_lowest_common_ancestor/07_trucking.cpp |
| class119/Code03_QueryPathMinimumChangesToSame | 073_lowest_common_ancestor/06_same_weight.cpp |
| class119/Code04_PassingBallMaximizeValue | 073_lowest_common_ancestor/02_pass_ball.cpp |
| class119/Code05_PathPalindrome | 073_lowest_common_ancestor/08_path_palindrome.cpp |
| class120/Code01_BalancingAct1 | 074_tree_centroid/01_balancing_act.cpp |
| class120/Code01_BalancingAct2 | 074_tree_centroid/01_balancing_act.cpp |
| class120/Code02_Godfather1 | 074_tree_centroid/02_godfather.cpp |
| class120/Code02_Godfather2 | 074_tree_centroid/02_godfather.cpp |
| class120/Code03_GreatCowGathering1 | 074_tree_centroid/03_cow_gathering.cpp |
| class120/Code03_GreatCowGathering1 | 074_tree_centroid/04_cow_gathering_short.cpp |
| class120/Code03_GreatCowGathering2 | 074_tree_centroid/03_cow_gathering.cpp |
| class120/Code03_GreatCowGathering2 | 074_tree_centroid/04_cow_gathering_short.cpp |
| class120/Code04_LinkCutCentroids | 074_tree_centroid/05_only_one_centroid.cpp |
| class121/Code01_Diameter1 | 075_tree_diameter/01_two_walks.cpp |
| class121/Code01_Diameter2 | 075_tree_diameter/02_negative_edges.cpp |
| class121/Code01_Diameter3 | 075_tree_diameter/02_negative_edges.cpp |
| class121/Code02_DiameterAndCommonEdges1 | 075_tree_diameter/05_common_part.cpp |
| class121/Code02_DiameterAndCommonEdges2 | 075_tree_diameter/05_common_part.cpp |
| class121/Code03_BuildPark | 075_tree_diameter/04_build_park.cpp |
| class121/Code04_Patrol | 075_tree_diameter/03_patrol.cpp |
| class121/Code05_FireFighting1 | 075_tree_diameter/06_fire_station.cpp |
| class121/Code05_FireFighting2 | 075_tree_diameter/06_fire_station.cpp |
| class122/Code01_MaxFlow1 | 076_tree_difference/01_max_flow.cpp |
| class122/Code01_MaxFlow2 | 076_tree_difference/01_max_flow.cpp |
| class122/Code02_SquirrelHome1 | 076_tree_difference/02_squirrel.cpp |
| class122/Code02_SquirrelHome2 | 076_tree_difference/02_squirrel.cpp |
| class122/Code03_MinimizePriceOfTrips1 | 076_tree_difference/03_trip_price.cpp |
| class122/Code03_MinimizePriceOfTrips2 | 076_tree_difference/03_trip_price.cpp |
| class122/Code04_Network | 076_tree_difference/04_network.cpp |
| class122/Code05_TransportPlan1 | 076_tree_difference/05_transport.cpp |
| class122/Code05_TransportPlan2 | 076_tree_difference/05_transport.cpp |
| class122/Code05_TransportPlan3 | 076_tree_difference/05_transport.cpp |
| class123/Code01_MaximizeSumOfDeeps1 | 077_rerooting/01_station.cpp |
| class123/Code01_MaximizeSumOfDeeps2 | 077_rerooting/01_station.cpp |
| class123/Code02_TreePainting | 077_rerooting/02_tree_painting.cpp |
| class123/Code03_ChooseCapital | 077_rerooting/03_capital.cpp |
| class123/Code04_MaximizeFlow1 | 077_rerooting/04_best_source.cpp |
| class123/Code04_MaximizeFlow2 | 077_rerooting/04_best_source.cpp |
| class123/Code05_SumOfNearby1 | 077_rerooting/05_nearby_cows.cpp |
| class123/Code05_SumOfNearby2 | 077_rerooting/05_nearby_cows.cpp |
| class123/Code06_Centroids | 077_rerooting/06_centroids.cpp |
| class123/Code07_Kamp | 077_rerooting/07_kamp.cpp |
| class124/Code01_MorrisPreorderInorder | 078_morris_traversal/01_preorder_inorder.cpp |
| class124/Code02_MorrisPostorder | 078_morris_traversal/02_postorder.cpp |
| class124/Code03_MorrisCheckBST | 078_morris_traversal/03_validate_bst.cpp |
| class124/Code04_MorrisMinimumDepth | 078_morris_traversal/04_min_depth.cpp |
| class124/Code05_MorrisLCS | 078_morris_traversal/05_lowest_common_ancestor.cpp |
| class125/Code01_CornFields1 | 079_broken_profile_dp/01_corn_fields_by_row.cpp |
| class125/Code01_CornFields2 | 079_broken_profile_dp/02_corn_fields.cpp |
| class125/Code01_CornFields3 | 079_broken_profile_dp/02_corn_fields.cpp |
| class125/Code02_PavingTile1 | 079_broken_profile_dp/03_tiling.cpp |
| class125/Code02_PavingTile2 | 079_broken_profile_dp/03_tiling.cpp |
| class125/Code03_AdjacentDifferent1 | 079_broken_profile_dp/06_four_colors.cpp |
| class125/Code03_AdjacentDifferent2 | 079_broken_profile_dp/06_four_colors.cpp |
| class125/Code04_KingsFighting1 | 079_broken_profile_dp/04_kings.cpp |
| class125/Code04_KingsFighting2 | 079_broken_profile_dp/04_kings.cpp |
| class126/Code01_GridHappiness | 079_broken_profile_dp/07_grid_happiness.cpp |
| class126/Code02_GridPainting | 079_broken_profile_dp/05_three_colors.cpp |
| class126/Code03_TspTwice | 079_broken_profile_dp/08_visit_twice.cpp |
| class127/Code01_CherryPickup | 080_dp_better_state/08_cherry_pickup.cpp |
| class127/Code02_FrogToSchool | 080_dp_better_state/09_frog_to_school.cpp |
| class127/Code03_MultiplyPositiveNegative1 | 080_dp_better_state/01_product_signs.cpp |
| class127/Code03_MultiplyPositiveNegative2 | 080_dp_better_state/01_product_signs.cpp |
| class127/Code04_LongestAddNotZero | 080_dp_better_state/02_and_not_zero.cpp |
| class127/Code05_WaysOfArrangePlates | 080_dp_better_state/03_arrange_plates.cpp |
| class127/Code06_FrogCrossRiver | 080_dp_better_state/10_cross_river.cpp |
| class128/Code01_ApplesPlates | 080_dp_better_state/06_apples_and_plates.cpp |
| class128/Code01_SplitNumber | 080_dp_better_state/07_split_number.cpp |
| class128/Code02_BestDeploy1 | 080_dp_better_state/04_deploy_machines.cpp |
| class128/Code02_BestDeploy2 | 080_dp_better_state/04_deploy_machines.cpp |
| class128/Code03_AddLimitLcs | 080_dp_better_state/11_long_and_short_lcs.cpp |
| class128/Code04_EggDrop | 080_dp_better_state/12_egg_drop.cpp |
| class128/Code05_MaximizeMedian1 | 080_dp_better_state/13_average_and_median.cpp |
| class128/Code05_MaximizeMedian2 | 080_dp_better_state/13_average_and_median.cpp |
| class128/Code06_MarblesInBags | 080_dp_better_state/05_marbles_in_bags.cpp |
| class129/Code01_MaximumNumberOfEvents | 081_doubling_dp/01_attend_k_events.cpp |
| class129/Code02_RanAway | 081_doubling_dp/02_run_to_work.cpp |
| class129/Code03_CountRepetitions | 081_doubling_dp/03_count_repetitions.cpp |
| class129/Code04_FindNear | 081_doubling_dp/04_nearest_two.cpp |
| class129/Code05_RoadTrip | 081_doubling_dp/05_road_trip.cpp |
| class130/Code01_JumpRight | 082_dp_monotonic/01_jump.cpp |
| class130/Code02_CollectDown | 082_dp_monotonic/02_collect_power.cpp |
| class130/Code03_ChooseLimitMaximumSum | 082_dp_monotonic/03_mowing.cpp |
| class130/Code04_PaintingMaximumScore | 082_dp_monotonic/04_paint_boards.cpp |
| class130/Code05_MinimumTotalDistanceTraveled | 082_dp_monotonic/05_repair_robots.cpp |
| class130/Code06_SumOfTotalStrength | 082_dp_monotonic/07_wizard_strength.cpp |
| class130/Code07_MaximumOrderSum | 082_dp_monotonic/08_increasing_sum.cpp |
| class130/Code08_DeliveringBoxes | 082_dp_monotonic/06_deliver_boxes.cpp |
| class131/Code01_CountOfRangeSum1 | 083_dp_tree_structures/01_count_range_sum.cpp |
| class131/Code01_CountOfRangeSum2 | 083_dp_tree_structures/01_count_range_sum.cpp |
| class131/Code02_MaximumBalancedSubsequence | 083_dp_tree_structures/02_balanced_subsequence.cpp |
| class131/Code03_CornField | 083_dp_tree_structures/03_corn_field.cpp |
| class131/Code04_LongestIdealString | 083_dp_tree_structures/04_ideal_subsequence.cpp |
| class131/Code05_TheBakery | 083_dp_tree_structures/05_bakery.cpp |
| class131/Code06_StationLocation | 083_dp_tree_structures/06_base_station.cpp |
| class132/Code01_MeetingRestK | 084_dp_precompute/01_meeting_rest.cpp |
| class132/Code02_SoldierPosition1 | 084_dp_precompute/02_artillery.cpp |
| class132/Code02_SoldierPosition2 | 084_dp_precompute/02_artillery.cpp |
| class132/Code03_WaysOfRevert1 | 084_dp_precompute/03_restore_array.cpp |
| class132/Code03_WaysOfRevert2 | 084_dp_precompute/03_restore_array.cpp |
| class132/Code04_PaintHouseIII | 084_dp_precompute/04_paint_house.cpp |
| class132/Code05_DiggingBricks1 | 084_dp_precompute/05_knock_bricks.cpp |
| class132/Code05_DiggingBricks2 | 084_dp_precompute/05_knock_bricks.cpp |
| class133/Code01_GaussAdd | 085_gaussian_elimination/01_gauss.cpp |
| class133/Code02_GaussAdd | 085_gaussian_elimination/02_no_or_many.cpp |
| class133/Code03_SphereCenter | 085_gaussian_elimination/03_sphere_center.cpp |
| class133/Code04_FindMaxWeighing | 085_gaussian_elimination/09_one_wrong_weighing.cpp |
| class133/Code04_FindMaxWeighing2 | 085_gaussian_elimination/09_one_wrong_weighing.cpp |
| class133/ShowDetails | 085_gaussian_elimination/02_no_or_many.cpp |
| class134/Code01_GaussEor | 085_gaussian_elimination/05_square_product.cpp |
| class134/Code02_MinimumOperations | 085_gaussian_elimination/06_light_all.cpp |
| class134/Code03_AlienInsectLegs | 085_gaussian_elimination/04_alien_insects.cpp |
| class134/ShowDetails | 085_gaussian_elimination/05_square_product.cpp |
| class135/Code01_GamblerBo | 085_gaussian_elimination/08_clear_grid.cpp |
| class135/Code02_WidgetFactory | 085_gaussian_elimination/07_widget_factory.cpp |
| class135/ShowDetails | 085_gaussian_elimination/07_widget_factory.cpp |
| class136/Code01_MaximumXor | 086_linear_basis/01_max_xor.cpp |
| class136/Code02_KthXor | 086_linear_basis/03_kth_xor.cpp |
| class136/Code02_XOR | 086_linear_basis/03_kth_xor.cpp |
| class136/Code03_Elements | 086_linear_basis/04_ores.cpp |
| class136/Code04_Lanterns | 086_linear_basis/02_lanterns.cpp |
| class136/ShowDetails | 086_linear_basis/01_max_xor.cpp |
| class137/Code01_BuyEquipment | 086_linear_basis/05_equipment.cpp |
| class137/Code02_BucketMaximumXor | 086_linear_basis/07_buckets.cpp |
| class137/Code03_LuckyNumber1 | 086_linear_basis/08_tree_path.cpp |
| class137/Code03_LuckyNumber2 | 086_linear_basis/08_tree_path.cpp |
| class137/Code04_MaximumXorOfPath1 | 086_linear_basis/06_max_xor_walk.cpp |
| class137/Code04_MaximumXorOfPath2 | 086_linear_basis/06_max_xor_walk.cpp |
| class138/Code01_DroppingTests | 087_fractional_programming/01_dropping_tests.cpp |
| class138/Code02_TalentShow | 087_fractional_programming/02_talent_show.cpp |
| class138/Code03_DesertKing | 087_fractional_programming/03_desert_king.cpp |
| class138/Code03_Earthquake | 087_fractional_programming/06_earthquake.cpp |
| class138/Code04_MinimumAverageCircle | 087_fractional_programming/04_min_mean_cycle.cpp |
| class138/Code05_BestTeam | 087_fractional_programming/05_best_team.cpp |
| class138/Other1 | 087_fractional_programming/01_dropping_tests.cpp |
| class138/Other2 | 087_fractional_programming/02_talent_show.cpp |
| class138/Other3 | 087_fractional_programming/03_desert_king.cpp |
| class138/Other4 | 087_fractional_programming/04_min_mean_cycle.cpp |
| class138/Other5 | 087_fractional_programming/05_best_team.cpp |
| class139/Code01_BezoutLemma | 088_exgcd/01_bezout.cpp |
| class139/Code02_Pagodas | 088_exgcd/02_pagodas.cpp |
| class139/Code03_UniformGenerator | 088_exgcd/03_uniform_generator.cpp |
| class139/Code04_CongruenceEquation | 088_exgcd/06_congruence.cpp |
| class139/Code05_ShuffleCards | 088_exgcd/07_shuffle_cards.cpp |
| class139/Exgcd | 088_exgcd/06_congruence.cpp |
| class140/Code01_DiophantineEquation1 | 088_exgcd/08_diophantine.cpp |
| class140/Code01_DiophantineEquation2 | 088_exgcd/08_diophantine.cpp |
| class140/Code02_FrogsMeeting | 088_exgcd/09_frogs_meeting.cpp |
| class140/Code03_HowManyPoints | 088_exgcd/04_lattice_points.cpp |
| class140/Code04_Area | 088_exgcd/05_area.cpp |
| class140/Code05_LargestUnattainable | 088_exgcd/10_largest_unattainable.cpp |
| class141/Code01_CRT | 089_crt/01_crt.cpp |
| class141/Code02_EXCRT | 089_crt/03_excrt.cpp |
| class141/Code03_GuessNumber | 089_crt/02_guess_number.cpp |
| class141/Code04_DragonSlayer | 089_crt/04_dragon_slayer.cpp |
| class142/Code01_DifferenceConstraints1 | 090_difference_constraints/01_difference_constraints.cpp |
| class142/Code01_DifferenceConstraints2 | 090_difference_constraints/01_difference_constraints.cpp |
| class142/Code02_KsFarm | 090_difference_constraints/02_farm.cpp |
| class142/Code03_LayoutCow | 090_difference_constraints/03_cow_layout.cpp |
| class142/Code04_Measurer1 | 090_difference_constraints/05_measurer.cpp |
| class142/Code04_Measurer2 | 090_difference_constraints/05_measurer.cpp |
| class142/Code05_Balance | 090_difference_constraints/04_balance.cpp |
| class143/Code01_Elevator | 091_congruence_shortest_path/01_elevator.cpp |
| class143/Code02_CattleFence | 091_congruence_shortest_path/03_cattle_fence.cpp |
| class143/Code03_SmallMultiple | 091_congruence_shortest_path/04_small_multiple.cpp |
| class143/Code04_MomoEquation1 | 091_congruence_shortest_path/02_count_sums.cpp |
| class143/Code04_MomoEquation2 | 091_congruence_shortest_path/02_count_sums.cpp |
| class143/Code04_MomoEquation3 | 091_congruence_shortest_path/02_count_sums.cpp |
| class143/Code05_Knapsack | 091_congruence_shortest_path/05_exact_knapsack.cpp |
| class144/Code01_PascalTriangle | 092_binomial_theorem/01_pascal_triangle.cpp |
| class144/Code02_CalculateCoefficients | 092_binomial_theorem/02_expand_coefficient.cpp |
| class144/Code03_CombinationNumber | 092_binomial_theorem/03_count_multiples.cpp |
| class144/Code04_SplitWays1 | 092_binomial_theorem/04_monotonic_pairs.cpp |
| class144/Code04_SplitWays2 | 092_binomial_theorem/04_monotonic_pairs.cpp |
| class145/Code01_Derangement | 093_binomial_inversion/01_derangement.cpp |
| class145/Code02_SetCounting | 093_binomial_inversion/03_common_exactly_k.cpp |
| class145/Code03_DistributeSpecialties | 093_binomial_inversion/02_everyone_gets_one.cpp |
| class145/Code04_NothingFear | 093_binomial_inversion/04_candies_and_pills.cpp |
| class145/Code05_Game1 | 093_binomial_inversion/05_tree_game.cpp |
| class145/Code05_Game2 | 093_binomial_inversion/05_tree_game.cpp |
| class146/Code01_CantorExpansion | 094_cantor_josephus_shuffle/01_permutation_rank.cpp |
| class146/Code02_InverseCantorExpansion | 094_cantor_josephus_shuffle/02_permutation_add.cpp |
| class146/Code03_Joseph | 094_cantor_josephus_shuffle/03_josephus.cpp |
| class146/Code04_JosephFollowUp | 094_cantor_josephus_shuffle/04_josephus_changing.cpp |
| class146/Code05_PerfectShuffle | 094_cantor_josephus_shuffle/05_perfect_shuffle.cpp |
| class146/Code06_WiggleSortII | 094_cantor_josephus_shuffle/06_wiggle_sort.cpp |
| class147/Code01_Catalan | 095_catalan/01_stack_orders.cpp |
| class147/Code02_CircleLine | 095_catalan/05_circle_lines.cpp |
| class147/Code03_RedMore | 095_catalan/02_red_and_black.cpp |
| class147/Code04_UniqueTrees | 095_catalan/04_count_trees.cpp |
| class147/Code05_FunnySequence | 095_catalan/09_funny_sequence.cpp |
| class147/Code06_GenerateString | 095_catalan/03_ones_not_less.cpp |
| class147/Code07_Skyline | 095_catalan/08_skyline.cpp |
| class147/Code08_TreehouseLadder | 095_catalan/06_staircase.cpp |
| class147/Code09_LeafExpectation | 095_catalan/07_average_leaves.cpp |
| class148/Code01_AVL1 | 096_balanced_tree/01_avl.cpp |
| class148/Code01_AVL2 | 096_balanced_tree/01_avl.cpp |
| class148/Code02_ReconstructionQueue | 096_balanced_tree/03_queue_by_height.cpp |
| class148/FollowUp1 | 096_balanced_tree/02_avl_online.cpp |
| class148/FollowUp2 | 096_balanced_tree/02_avl_online.cpp |
| class149/SkipList1 | 096_balanced_tree/04_skip_list.cpp |
| class149/SkipList2 | 096_balanced_tree/04_skip_list.cpp |
| class150/Better1 | 096_balanced_tree/07_scapegoat_online.cpp |
| class150/Better2 | 096_balanced_tree/07_scapegoat_online.cpp |
| class150/Code01_ShowDetails | 096_balanced_tree/06_scapegoat_alpha.cpp |
| class150/Code02_ScapeGoat1 | 096_balanced_tree/05_scapegoat.cpp |
| class150/Code02_ScapeGoat2 | 096_balanced_tree/05_scapegoat.cpp |
| class151/Code01_DescartesTree1 | 096_balanced_tree/08_cartesian_tree.cpp |
| class151/Code01_DescartesTree2 | 096_balanced_tree/08_cartesian_tree.cpp |
| class151/Code02_Treap1 | 096_balanced_tree/13_treap.cpp |
| class151/Code02_Treap2 | 096_balanced_tree/13_treap.cpp |
| class151/Code03_TreeOrder | 096_balanced_tree/09_tree_order.cpp |
| class151/Code04_CountingProblem | 096_balanced_tree/10_same_max_position.cpp |
| class151/Code05_Periodni | 096_balanced_tree/12_put_numbers.cpp |
| class151/Code06_RemovingBlocks | 096_balanced_tree/11_removing_blocks.cpp |
| class151/FollowUp1 | 096_balanced_tree/14_treap_online.cpp |
| class151/FollowUp2 | 096_balanced_tree/14_treap_online.cpp |
| class152/Code01_FHQTreapWithCount1 | 096_balanced_tree/16_fhq_treap_count.cpp |
| class152/Code01_FHQTreapWithCount2 | 096_balanced_tree/16_fhq_treap_count.cpp |
| class152/Code02_FHQTreapWithoutCount1 | 096_balanced_tree/15_fhq_treap.cpp |
| class152/Code02_FHQTreapWithoutCount2 | 096_balanced_tree/15_fhq_treap.cpp |
| class152/Code03_TextEditor1 | 096_balanced_tree/18_text_editor.cpp |
| class152/Code03_TextEditor2 | 096_balanced_tree/18_text_editor.cpp |
| class152/Code03_TextEditor3 | 096_balanced_tree/18_text_editor.cpp |
| class152/Code04_LiteraryTree1 | 096_balanced_tree/19_reverse_range.cpp |
| class152/Code04_LiteraryTree2 | 096_balanced_tree/19_reverse_range.cpp |
| class152/Code05_PersistentFHQTreap1 | 096_balanced_tree/20_persistent_treap.cpp |
| class152/Code05_PersistentFHQTreap2 | 096_balanced_tree/20_persistent_treap.cpp |
| class152/Code06_PersistentLiteraryTree1 | 096_balanced_tree/21_persistent_reverse.cpp |
| class152/Code06_PersistentLiteraryTree2 | 096_balanced_tree/21_persistent_reverse.cpp |
| class152/FollowUp1 | 096_balanced_tree/17_fhq_online.cpp |
| class152/FollowUp2 | 096_balanced_tree/17_fhq_online.cpp |
| class153/Code01_Splay1 | 096_balanced_tree/22_splay.cpp |
| class153/Code01_Splay2 | 096_balanced_tree/22_splay.cpp |
| class153/Code02_FrustratedCashier1 | 096_balanced_tree/25_cashier.cpp |
| class153/Code02_FrustratedCashier2 | 096_balanced_tree/25_cashier.cpp |
| class153/Code03_LiteraryTree1 | 096_balanced_tree/26_reverse_splay.cpp |
| class153/Code03_LiteraryTree2 | 096_balanced_tree/26_reverse_splay.cpp |
| class153/Code04_Bookcase1 | 096_balanced_tree/27_bookcase.cpp |
| class153/Code04_Bookcase2 | 096_balanced_tree/27_bookcase.cpp |
| class153/Code05_MaintainSequence1 | 096_balanced_tree/28_maintain_sequence.cpp |
| class153/Code05_MaintainSequence2 | 096_balanced_tree/28_maintain_sequence.cpp |
| class153/FollowUp1 | 096_balanced_tree/24_splay_online.cpp |
| class153/FollowUp2 | 096_balanced_tree/24_splay_online.cpp |
| class153/ShowDetail | 096_balanced_tree/23_splay_chain.cpp |
| class154/Code01_LeftistTree1 | 097_leftist_tree/01_leftist_tree.cpp |
| class154/Code01_LeftistTree2 | 097_leftist_tree/01_leftist_tree.cpp |
| class154/Code01_LeftistTree3 | 097_leftist_tree/02_roman_game.cpp |
| class154/Code01_LeftistTree4 | 097_leftist_tree/02_roman_game.cpp |
| class154/Code02_Convict1 | 097_leftist_tree/05_convict.cpp |
| class154/Code02_Convict2 | 097_leftist_tree/05_convict.cpp |
| class154/Code03_MonkeyKing1 | 097_leftist_tree/03_monkey_king.cpp |
| class154/Code03_MonkeyKing2 | 097_leftist_tree/03_monkey_king.cpp |
| class154/Code04_Dispatch1 | 097_leftist_tree/06_dispatch.cpp |
| class154/Code04_Dispatch2 | 097_leftist_tree/06_dispatch.cpp |
| class154/Code05_NumberSequence1 | 097_leftist_tree/07_number_sequence.cpp |
| class154/Code05_NumberSequence2 | 097_leftist_tree/07_number_sequence.cpp |
| class154/FollowUp1 | 097_leftist_tree/04_mergeable_heap2.cpp |
| class154/FollowUp2 | 097_leftist_tree/04_mergeable_heap2.cpp |
| class155/Code01_CityCapture1 | 097_leftist_tree/08_city_capture.cpp |
| class155/Code01_CityCapture2 | 097_leftist_tree/08_city_capture.cpp |
| class155/Code02_TrickyOperation1 | 097_leftist_tree/09_tricky_operation.cpp |
| class155/Code02_TrickyOperation2 | 097_leftist_tree/09_tricky_operation.cpp |
| class155/Code03_PersistentLeftistTree1 | 097_leftist_tree/10_persistent_leftist_tree.cpp |
| class155/Code03_PersistentLeftistTree2 | 097_leftist_tree/10_persistent_leftist_tree.cpp |
| class155/Code04_Blocks1 | 097_leftist_tree/11_blocks.cpp |
| class155/Code04_Blocks2 | 097_leftist_tree/11_blocks.cpp |
| class155/Code05_KShortestPath1 | 097_leftist_tree/12_k_shortest_path.cpp |
| class155/Code05_KShortestPath2 | 097_leftist_tree/12_k_shortest_path.cpp |
| class156/Code01_DerivePartialSums | 098_weighted_union_find/01_partial_sums.cpp |
| class156/Code02_CunningMerchant | 098_weighted_union_find/02_cunning_merchant.cpp |
| class156/Code03_WrongAnswers | 098_weighted_union_find/03_wrong_answers.cpp |
| class156/Code04_LegendOfHeroes | 098_weighted_union_find/04_galaxy_heroes.cpp |
| class156/Code05_EvaluateDivision | 098_weighted_union_find/05_evaluate_division.cpp |
| class156/Code06_JudgeFoodChain | 098_weighted_union_find/06_food_chain.cpp |
| class156/Code07_DetainCriminals | 098_weighted_union_find/07_prisoners.cpp |
| class156/Code08_Gangster | 098_weighted_union_find/08_gangs.cpp |
| class156/Code09_ExclusiveOR | 098_weighted_union_find/09_exclusive_or.cpp |
| class157/Code01_PointPersistent1 | 099_persistent_segment_tree/01_persistent_array.cpp |
| class157/Code01_PointPersistent2 | 099_persistent_segment_tree/01_persistent_array.cpp |
| class157/Code02_PointPersistent1 | 099_persistent_segment_tree/02_range_kth.cpp |
| class157/Code02_PointPersistent2 | 099_persistent_segment_tree/02_range_kth.cpp |
| class157/Code03_RangePersistentClassic1 | 099_persistent_segment_tree/03_to_the_moon.cpp |
| class157/Code03_RangePersistentClassic2 | 099_persistent_segment_tree/03_to_the_moon.cpp |
| class157/Code04_TagPermanentization1 | 099_persistent_segment_tree/04_permanent_tag.cpp |
| class157/Code04_TagPermanentization2 | 099_persistent_segment_tree/04_permanent_tag.cpp |
| class157/Code05_RangePersistentLessSpace1 | 099_persistent_segment_tree/05_less_space.cpp |
| class157/Code05_RangePersistentLessSpace2 | 099_persistent_segment_tree/05_less_space.cpp |
| class158/Code01_FirstTimeSequence1 | 099_persistent_segment_tree/06_first_positions.cpp |
| class158/Code01_FirstTimeSequence2 | 099_persistent_segment_tree/06_first_positions.cpp |
| class158/Code02_MissingSmallest1 | 099_persistent_segment_tree/07_missing_smallest.cpp |
| class158/Code02_MissingSmallest2 | 099_persistent_segment_tree/07_missing_smallest.cpp |
| class158/Code03_LargestUpMedian1 | 099_persistent_segment_tree/08_largest_median.cpp |
| class158/Code03_LargestUpMedian2 | 099_persistent_segment_tree/08_largest_median.cpp |
| class158/Code04_CountOnTree1 | 099_persistent_segment_tree/09_kth_on_path.cpp |
| class158/Code04_CountOnTree2 | 099_persistent_segment_tree/09_kth_on_path.cpp |
| class158/Code05_MoreImpressive1 | 099_persistent_segment_tree/10_more_impressive.cpp |
| class158/Code05_MoreImpressive2 | 099_persistent_segment_tree/10_more_impressive.cpp |
| class159/Code01_MaxXor1 | 100_persistent_trie/01_max_xor_sum.cpp |
| class159/Code01_MaxXor2 | 100_persistent_trie/01_max_xor_sum.cpp |
| class159/Code02_StringTree1 | 100_persistent_trie/04_string_tree.cpp |
| class159/Code02_StringTree2 | 100_persistent_trie/04_string_tree.cpp |
| class159/Code03_PathDfnXor1 | 100_persistent_trie/05_tree_xor.cpp |
| class159/Code03_PathDfnXor2 | 100_persistent_trie/05_tree_xor.cpp |
| class159/Code04_Yummy1 | 100_persistent_trie/02_tasty_dish.cpp |
| class159/Code04_Yummy2 | 100_persistent_trie/02_tasty_dish.cpp |
| class159/Code05_ALO1 | 100_persistent_trie/03_second_largest.cpp |
| class159/Code05_ALO2 | 100_persistent_trie/03_second_largest.cpp |
| class159/Code06_XorOperation1 | 100_persistent_trie/06_kth_xor.cpp |
| class159/Code06_XorOperation2 | 100_persistent_trie/06_kth_xor.cpp |
| class159/Code07_Friends1 | 100_persistent_trie/07_top_xor_sum.cpp |
| class159/Code07_Friends2 | 100_persistent_trie/07_top_xor_sum.cpp |
| class160/Code01_SegmentWithSegment1 | 101_tree_in_tree/01_luck_and_love.cpp |
| class160/Code01_SegmentWithSegment2 | 101_tree_in_tree/01_luck_and_love.cpp |
| class160/Code02_QueryKthMaximum1 | 101_tree_in_tree/07_kth_largest.cpp |
| class160/Code02_QueryKthMaximum2 | 101_tree_in_tree/07_kth_largest.cpp |
| class160/Code03_SegmentWithBalanced1 | 101_tree_in_tree/04_inner_treap.cpp |
| class160/Code03_SegmentWithBalanced2 | 101_tree_in_tree/04_inner_treap.cpp |
| class160/Code04_IndexWithSegment1 | 101_tree_in_tree/03_five_operations.cpp |
| class160/Code04_IndexWithSegment2 | 101_tree_in_tree/03_five_operations.cpp |
| class160/Code05_DynamicRankings1 | 101_tree_in_tree/02_kth_with_changes.cpp |
| class160/Code05_DynamicRankings2 | 101_tree_in_tree/02_kth_with_changes.cpp |
| class160/Code06_LineUp1 | 101_tree_in_tree/05_line_up.cpp |
| class160/Code06_LineUp2 | 101_tree_in_tree/05_line_up.cpp |
| class160/Code07_NetworkManagement1 | 101_tree_in_tree/06_network.cpp |
| class160/Code07_NetworkManagement2 | 101_tree_in_tree/06_network.cpp |
| class161/Code01_HLD1 | 102_heavy_light/01_path_and_subtree.cpp |
| class161/Code01_HLD2 | 102_heavy_light/01_path_and_subtree.cpp |
| class161/Code02_LCA1 | 102_heavy_light/02_lca_by_chains.cpp |
| class161/Code02_LCA2 | 102_heavy_light/02_lca_by_chains.cpp |
| class161/Code03_PathMaxAndSum1 | 102_heavy_light/03_tree_statistics.cpp |
| class161/Code03_PathMaxAndSum2 | 102_heavy_light/03_tree_statistics.cpp |
| class161/Code04_PackageManager1 | 102_heavy_light/04_package_manager.cpp |
| class161/Code04_PackageManager2 | 102_heavy_light/04_package_manager.cpp |
| class161/Code05_Coloring1 | 102_heavy_light/05_coloring.cpp |
| class161/Code05_Coloring2 | 102_heavy_light/05_coloring.cpp |
| class161/Code06_Tourism1 | 102_heavy_light/06_gem_trip.cpp |
| class161/Code06_Tourism2 | 102_heavy_light/06_gem_trip.cpp |
| class161/Code07_FarAway1 | 102_heavy_light/07_far_away_kingdom.cpp |
| class161/Code07_FarAway2 | 102_heavy_light/07_far_away_kingdom.cpp |
| class162/Code01_GrassPlanting1 | 102_heavy_light/08_grass_planting.cpp |
| class162/Code01_GrassPlanting2 | 102_heavy_light/08_grass_planting.cpp |
| class162/Code02_NationalTour1 | 102_heavy_light/09_bridges.cpp |
| class162/Code02_NationalTour2 | 102_heavy_light/09_bridges.cpp |
| class162/Code03_UnderMoon1 | 102_heavy_light/10_fruit_tree.cpp |
| class162/Code03_UnderMoon2 | 102_heavy_light/10_fruit_tree.cpp |
| class162/Code04_TreeKthAncestor1 | 102_heavy_light/11_kth_ancestor.cpp |
| class162/Code04_TreeKthAncestor2 | 102_heavy_light/11_kth_ancestor.cpp |
| class162/Code05_Walkthrough1 | 102_heavy_light/12_walkthrough.cpp |
| class162/Code05_Walkthrough2 | 102_heavy_light/12_walkthrough.cpp |
| class162/Code06_DominantIndices1 | 102_heavy_light/13_dominant_indices.cpp |
| class162/Code06_DominantIndices2 | 102_heavy_light/13_dominant_indices.cpp |
| class162/Code07_HotHotels1 | 102_heavy_light/14_hot_hotels.cpp |
| class162/Code07_HotHotels2 | 102_heavy_light/14_hot_hotels.cpp |
| class163/Code01_DsuOnTree1 | 103_dsu_on_tree/08_subtree_colors_recursive.cpp |
| class163/Code01_DsuOnTree2 | 103_dsu_on_tree/01_subtree_colors.cpp |
| class163/Code01_DsuOnTree3 | 103_dsu_on_tree/01_subtree_colors.cpp |
| class163/Code02_ColorBanlance1 | 103_dsu_on_tree/02_balanced_colors.cpp |
| class163/Code02_ColorBanlance2 | 103_dsu_on_tree/02_balanced_colors.cpp |
| class163/Code02_ColorBanlance3 | 103_dsu_on_tree/02_balanced_colors.cpp |
| class163/Code03_LomsatGelral1 | 103_dsu_on_tree/03_dominant_colors.cpp |
| class163/Code03_LomsatGelral2 | 103_dsu_on_tree/03_dominant_colors.cpp |
| class163/Code04_DifferntName1 | 103_dsu_on_tree/04_names_at_depth.cpp |
| class163/Code04_DifferntName2 | 103_dsu_on_tree/04_names_at_depth.cpp |
| class163/Code05_BloodCousins1 | 103_dsu_on_tree/05_cousins.cpp |
| class163/Code05_BloodCousins2 | 103_dsu_on_tree/05_cousins.cpp |
| class163/Code06_RearrangePalindrome1 | 103_dsu_on_tree/06_palindrome_paths.cpp |
| class163/Code06_RearrangePalindrome2 | 103_dsu_on_tree/06_palindrome_paths.cpp |
| class163/Code07_Forest1 | 103_dsu_on_tree/07_growing_forest.cpp |
| class163/Code07_Forest2 | 103_dsu_on_tree/07_growing_forest.cpp |
| class164/Code01_KruskalRebuild1 | 104_kruskal_tree/01_safest_route.cpp |
| class164/Code01_KruskalRebuild2 | 104_kruskal_tree/01_safest_route.cpp |
| class164/Code02_Training1 | 104_kruskal_tree/03_military_training.cpp |
| class164/Code02_Training2 | 104_kruskal_tree/03_military_training.cpp |
| class164/Code03_StampRally1 | 104_kruskal_tree/04_stamp_rally.cpp |
| class164/Code03_StampRally2 | 104_kruskal_tree/04_stamp_rally.cpp |
| class164/Code04_Journey1 | 104_kruskal_tree/05_way_home.cpp |
| class164/Code04_Journey2 | 104_kruskal_tree/05_way_home.cpp |
| class164/Code05_UntilConnect1 | 104_kruskal_tree/02_connect_range.cpp |
| class164/Code05_UntilConnect2 | 104_kruskal_tree/02_connect_range.cpp |
| class164/Code06_GraphQueries1 | 104_kruskal_tree/06_graph_queries.cpp |
| class164/Code06_GraphQueries2 | 104_kruskal_tree/06_graph_queries.cpp |
| class164/Code07_Peaks1 | 104_kruskal_tree/07_peaks.cpp |
| class164/Code07_Peaks2 | 104_kruskal_tree/07_peaks.cpp |
| class165/Code01_PersistentUnionFind1 | 105_rollback_union_find/04_persistent_union_find.cpp |
| class165/Code01_PersistentUnionFind1 | 105_rollback_union_find/05_version_tree.cpp |
| class165/Code01_PersistentUnionFind2 | 105_rollback_union_find/04_persistent_union_find.cpp |
| class165/Code02_UndoUnionFind1 | 105_rollback_union_find/01_ball_collector.cpp |
| class165/Code02_UndoUnionFind2 | 105_rollback_union_find/01_ball_collector.cpp |
| class165/Code03_Envy1 | 105_rollback_union_find/02_envy.cpp |
| class165/Code03_Envy2 | 105_rollback_union_find/02_envy.cpp |
| class165/Code04_TeamBuilding1 | 105_rollback_union_find/03_team_building.cpp |
| class165/Code04_TeamBuilding2 | 105_rollback_union_find/03_team_building.cpp |
| class166/Code01_SegmentTreeDivideConquer1 | 106_segment_tree_divide_conquer/01_dynamic_connectivity.cpp |
| class166/Code01_SegmentTreeDivideConquer2 | 106_segment_tree_divide_conquer/01_dynamic_connectivity.cpp |
| class166/Code02_CheckBipartiteGraph1 | 106_segment_tree_divide_conquer/02_two_teams.cpp |
| class166/Code02_CheckBipartiteGraph2 | 106_segment_tree_divide_conquer/02_two_teams.cpp |
| class166/Code03_MinimumMexTree1 | 106_segment_tree_divide_conquer/06_min_mex_tree.cpp |
| class166/Code03_MinimumMexTree2 | 106_segment_tree_divide_conquer/06_min_mex_tree.cpp |
| class166/Code04_UniqueOccurrences1 | 106_segment_tree_divide_conquer/05_unique_colors.cpp |
| class166/Code04_UniqueOccurrences2 | 106_segment_tree_divide_conquer/05_unique_colors.cpp |
| class166/Code05_GreatIntegration1 | 106_segment_tree_divide_conquer/04_edge_load.cpp |
| class166/Code05_GreatIntegration2 | 106_segment_tree_divide_conquer/04_edge_load.cpp |
| class166/Code06_ConnectedGraph1 | 106_segment_tree_divide_conquer/03_remove_few_edges.cpp |
| class166/Code06_ConnectedGraph2 | 106_segment_tree_divide_conquer/03_remove_few_edges.cpp |
| class166/Code07_PaintingEdges1 | 106_segment_tree_divide_conquer/07_painting_edges.cpp |
| class166/Code07_PaintingEdges2 | 106_segment_tree_divide_conquer/07_painting_edges.cpp |
| class167/Code01_MuseumRobbery1 | 106_segment_tree_divide_conquer/08_museum_robbery.cpp |
| class167/Code01_MuseumRobbery2 | 106_segment_tree_divide_conquer/08_museum_robbery.cpp |
| class167/Code02_BlueMoon1 | 106_segment_tree_divide_conquer/09_deque_knapsack.cpp |
| class167/Code02_BlueMoon2 | 106_segment_tree_divide_conquer/09_deque_knapsack.cpp |
| class167/Code03_AdditionOnSegments1 | 106_segment_tree_divide_conquer/10_possible_maximums.cpp |
| class167/Code03_AdditionOnSegments2 | 106_segment_tree_divide_conquer/10_possible_maximums.cpp |
| class167/Code04_ShortestPathQueries1 | 106_segment_tree_divide_conquer/11_xor_shortest_path.cpp |
| class167/Code04_ShortestPathQueries2 | 106_segment_tree_divide_conquer/11_xor_shortest_path.cpp |
| class167/Code05_EightVerticalHorizontal1 | 106_segment_tree_divide_conquer/12_xor_round_trip.cpp |
| class167/Code05_EightVerticalHorizontal2 | 106_segment_tree_divide_conquer/12_xor_round_trip.cpp |
| class167/Code06_MarsStore1 | 106_segment_tree_divide_conquer/13_mars_store.cpp |
| class167/Code06_MarsStore2 | 106_segment_tree_divide_conquer/13_mars_store.cpp |
| class167/Code07_MinimumXor1 | 106_segment_tree_divide_conquer/14_min_xor_pair.cpp |
| class167/Code07_MinimumXor2 | 106_segment_tree_divide_conquer/14_min_xor_pair.cpp |
| class168/Code01_RangeKth1 | 107_parallel_binary_search/01_range_kth.cpp |
| class168/Code01_RangeKth2 | 107_parallel_binary_search/01_range_kth.cpp |
| class168/Code01_RangeKth3 | 107_parallel_binary_search/01_range_kth.cpp |
| class168/Code01_RangeKth4 | 107_parallel_binary_search/01_range_kth.cpp |
| class168/Code02_MatrixKth1 | 107_parallel_binary_search/02_matrix_kth.cpp |
| class168/Code02_MatrixKth2 | 107_parallel_binary_search/02_matrix_kth.cpp |
| class168/Code02_MatrixKth3 | 107_parallel_binary_search/02_matrix_kth.cpp |
| class168/Code02_MatrixKth4 | 107_parallel_binary_search/02_matrix_kth.cpp |
| class168/Code03_Meteors1 | 107_parallel_binary_search/03_meteors.cpp |
| class168/Code03_Meteors2 | 107_parallel_binary_search/03_meteors.cpp |
| class168/Code03_Meteors3 | 107_parallel_binary_search/03_meteors.cpp |
| class168/Code03_Meteors4 | 107_parallel_binary_search/03_meteors.cpp |
| class169/Code01_Juice1 | 107_parallel_binary_search/04_mixed_juice.cpp |
| class169/Code01_Juice2 | 107_parallel_binary_search/04_mixed_juice.cpp |
| class169/Code02_DynamicRankings1 | 107_parallel_binary_search/05_kth_with_changes.cpp |
| class169/Code02_DynamicRankings2 | 107_parallel_binary_search/05_kth_with_changes.cpp |
| class169/Code03_Network1 | 107_parallel_binary_search/06_network.cpp |
| class169/Code03_Network2 | 107_parallel_binary_search/06_network.cpp |
| class169/Code04_Fruit1 | 107_parallel_binary_search/07_catch_fruit.cpp |
| class169/Code04_Fruit2 | 107_parallel_binary_search/07_catch_fruit.cpp |
| class169/Code05_PastoralOddities1 | 107_parallel_binary_search/08_odd_degrees.cpp |
| class169/Code05_PastoralOddities2 | 107_parallel_binary_search/08_odd_degrees.cpp |
| class169/Code06_IvanAndBurgers1 | 107_parallel_binary_search/09_range_max_xor.cpp |
| class169/Code06_IvanAndBurgers2 | 107_parallel_binary_search/09_range_max_xor.cpp |
| class170/Code01_3DPartialOrder1 | 108_cdq_divide_conquer/04_3d_partial_order.cpp |
| class170/Code01_3DPartialOrder2 | 108_cdq_divide_conquer/04_3d_partial_order.cpp |
| class170/Code02_DynamicInversion1 | 108_cdq_divide_conquer/06_dynamic_inversions.cpp |
| class170/Code02_DynamicInversion2 | 108_cdq_divide_conquer/06_dynamic_inversions.cpp |
| class170/Code03_GardenerTrouble1 | 108_cdq_divide_conquer/01_count_points.cpp |
| class170/Code03_GardenerTrouble2 | 108_cdq_divide_conquer/01_count_points.cpp |
| class170/Code04_TaskOfC1 | 108_cdq_divide_conquer/02_sum_points.cpp |
| class170/Code04_TaskOfC2 | 108_cdq_divide_conquer/02_sum_points.cpp |
| class170/Code05_Mokia1 | 108_cdq_divide_conquer/07_mokia.cpp |
| class170/Code05_Mokia2 | 108_cdq_divide_conquer/07_mokia.cpp |
| class170/Code06_AngelDoll1 | 108_cdq_divide_conquer/08_angel_doll.cpp |
| class170/Code06_AngelDoll2 | 108_cdq_divide_conquer/08_angel_doll.cpp |
| class171/Code01_MooFest1 | 108_cdq_divide_conquer/03_moofest.cpp |
| class171/Code01_MooFest2 | 108_cdq_divide_conquer/03_moofest.cpp |
| class171/Code02_AiRobots1 | 108_cdq_divide_conquer/05_ai_robots.cpp |
| class171/Code02_AiRobots2 | 108_cdq_divide_conquer/05_ai_robots.cpp |
| class171/Code03_Sequence1 | 108_cdq_divide_conquer/09_sequence.cpp |
| class171/Code03_Sequence2 | 108_cdq_divide_conquer/09_sequence.cpp |
| class171/Code04_Interceptor1 | 108_cdq_divide_conquer/10_missiles.cpp |
| class171/Code04_Interceptor2 | 108_cdq_divide_conquer/10_missiles.cpp |
| class171/Code05_Cute1 | 108_cdq_divide_conquer/11_4d_best_chain.cpp |
| class171/Code05_Cute2 | 108_cdq_divide_conquer/11_4d_best_chain.cpp |
| class171/Code06_Treasure1 | 108_cdq_divide_conquer/12_4d_treasure.cpp |
| class171/Code06_Treasure2 | 108_cdq_divide_conquer/12_4d_treasure.cpp |
| class172/Code01_GiveAway1 | 109_sqrt_decomposition/01_give_away.cpp |
| class172/Code01_GiveAway2 | 109_sqrt_decomposition/01_give_away.cpp |
| class172/Code02_Magic1 | 109_sqrt_decomposition/02_magic.cpp |
| class172/Code02_Magic2 | 109_sqrt_decomposition/02_magic.cpp |
| class172/Code03_Violet1 | 109_sqrt_decomposition/05_violet.cpp |
| class172/Code03_Violet2 | 109_sqrt_decomposition/05_violet.cpp |
| class172/Code04_ModeCnt1 | 109_sqrt_decomposition/06_mode_count.cpp |
| class172/Code04_ModeCnt2 | 109_sqrt_decomposition/06_mode_count.cpp |
| class172/Code05_Poem1 | 109_sqrt_decomposition/04_poem.cpp |
| class172/Code05_Poem2 | 109_sqrt_decomposition/04_poem.cpp |
| class172/Code06_TextEditor1 | 109_sqrt_decomposition/10_text_editor.cpp |
| class172/Code06_TextEditor2 | 109_sqrt_decomposition/10_text_editor.cpp |
| class173/Code01_Poker1 | 109_sqrt_decomposition/03_poker.cpp |
| class173/Code01_Poker2 | 109_sqrt_decomposition/03_poker.cpp |
| class173/Code02_Sequence1 | 109_sqrt_decomposition/08_seconds.cpp |
| class173/Code02_Sequence2 | 109_sqrt_decomposition/08_seconds.cpp |
| class173/Code03_Magnet1 | 109_sqrt_decomposition/09_magnets.cpp |
| class173/Code03_Magnet2 | 109_sqrt_decomposition/09_magnets.cpp |
| class173/Code04_Inversion1 | 109_sqrt_decomposition/07_range_inversions.cpp |
| class173/Code04_Inversion2 | 109_sqrt_decomposition/07_range_inversions.cpp |
| class173/Code05_HLD1 | 109_sqrt_decomposition/11_many_paths.cpp |
| class173/Code05_HLD2 | 109_sqrt_decomposition/11_many_paths.cpp |
| class173/Code06_Random1 | 109_sqrt_decomposition/12_marked_points.cpp |
| class173/Code06_Random2 | 109_sqrt_decomposition/12_marked_points.cpp |
| class173/Code07_Royal1 | 109_sqrt_decomposition/13_royal.cpp |
| class173/Code07_Royal2 | 109_sqrt_decomposition/13_royal.cpp |
| class173/Code08_FatherMinus1 | 109_sqrt_decomposition/14_moving_parents.cpp |
| class173/Code08_FatherMinus2 | 109_sqrt_decomposition/14_moving_parents.cpp |
| class174/Code01_FutureDiary1 | 109_sqrt_decomposition/24_future_diary.cpp |
| class174/Code01_FutureDiary2 | 109_sqrt_decomposition/24_future_diary.cpp |
| class174/Code02_MagicGirl1 | 109_sqrt_decomposition/26_magic_girl.cpp |
| class174/Code02_MagicGirl2 | 109_sqrt_decomposition/26_magic_girl.cpp |
| class174/Code03_ColorfulWorld1 | 109_sqrt_decomposition/25_colorful_world.cpp |
| class174/Code03_ColorfulWorld2 | 109_sqrt_decomposition/25_colorful_world.cpp |
| class174/Code04_Bridge1 | 109_sqrt_decomposition/22_bridges.cpp |
| class174/Code04_Bridge2 | 109_sqrt_decomposition/22_bridges.cpp |
| class174/Code05_Lcm1 | 109_sqrt_decomposition/23_lcm.cpp |
| class174/Code05_Lcm2 | 109_sqrt_decomposition/23_lcm.cpp |
| class175/Code01_HashCollision1 | 109_sqrt_decomposition/15_hash_collision.cpp |
| class175/Code01_HashCollision2 | 109_sqrt_decomposition/15_hash_collision.cpp |
| class175/Code02_ArrayQueries1 | 109_sqrt_decomposition/16_array_queries.cpp |
| class175/Code02_ArrayQueries2 | 109_sqrt_decomposition/16_array_queries.cpp |
| class175/Code03_SumOfProgression1 | 109_sqrt_decomposition/17_progression_sum.cpp |
| class175/Code03_SumOfProgression2 | 109_sqrt_decomposition/17_progression_sum.cpp |
| class175/Code04_Initialization1 | 109_sqrt_decomposition/18_initialization.cpp |
| class175/Code04_Initialization2 | 109_sqrt_decomposition/18_initialization.cpp |
| class175/Code05_Skyscraper1 | 109_sqrt_decomposition/19_skyscraper.cpp |
| class175/Code05_Skyscraper2 | 109_sqrt_decomposition/19_skyscraper.cpp |
| class175/Code06_TillCollapse1 | 109_sqrt_decomposition/20_till_collapse.cpp |
| class175/Code06_TillCollapse2 | 109_sqrt_decomposition/20_till_collapse.cpp |
| class175/Code07_GivenTree1 | 109_sqrt_decomposition/21_tree_paths.cpp |
| class175/Code07_GivenTree2 | 109_sqrt_decomposition/21_tree_paths.cpp |
| class176/Code01_MoAlgorithm1 | 110_mo_algorithm/01_dquery.cpp |
| class176/Code01_MoAlgorithm2 | 110_mo_algorithm/01_dquery.cpp |
| class176/Code02_QueryFromB1 | 110_mo_algorithm/02_query_from_b.cpp |
| class176/Code02_QueryFromB2 | 110_mo_algorithm/02_query_from_b.cpp |
| class176/Code03_SockFromZ1 | 110_mo_algorithm/03_socks.cpp |
| class176/Code03_SockFromZ2 | 110_mo_algorithm/03_socks.cpp |
| class176/Code04_BloodyString1 | 110_mo_algorithm/04_bloody_string.cpp |
| class176/Code04_BloodyString2 | 110_mo_algorithm/04_bloody_string.cpp |
| class176/Code05_XorSequence1 | 110_mo_algorithm/05_xor_sequence.cpp |
| class176/Code05_XorSequence2 | 110_mo_algorithm/05_xor_sequence.cpp |
| class176/Code06_MoWithModify1 | 110_mo_algorithm/06_colors_with_update.cpp |
| class176/Code06_MoWithModify2 | 110_mo_algorithm/06_colors_with_update.cpp |
| class176/Code07_UniqueNumbers1 | 110_mo_algorithm/07_ada_unique.cpp |
| class176/Code07_UniqueNumbers2 | 110_mo_algorithm/07_ada_unique.cpp |
| class176/Code08_MachineLearning1 | 110_mo_algorithm/08_machine_learning.cpp |
| class176/Code08_MachineLearning2 | 110_mo_algorithm/08_machine_learning.cpp |
| class177/Code01_MoAddUndo1 | 110_mo_algorithm/09_history.cpp |
| class177/Code01_MoAddUndo2 | 110_mo_algorithm/09_history.cpp |
| class177/Code02_ThresholdMajority1 | 110_mo_algorithm/10_threshold_majority.cpp |
| class177/Code02_ThresholdMajority2 | 110_mo_algorithm/10_threshold_majority.cpp |
| class177/Code03_SameNumberMaxDist1 | 110_mo_algorithm/11_farthest_same.cpp |
| class177/Code03_SameNumberMaxDist2 | 110_mo_algorithm/11_farthest_same.cpp |
| class177/Code04_ZeroQuery1 | 110_mo_algorithm/12_zero_query.cpp |
| class177/Code04_ZeroQuery2 | 110_mo_algorithm/12_zero_query.cpp |
| class177/Code05_MoDelUndo1 | 110_mo_algorithm/13_mex.cpp |
| class177/Code05_MoDelUndo2 | 110_mo_algorithm/13_mex.cpp |
| class177/Code06_BaldChief1 | 110_mo_algorithm/14_bald_chief.cpp |
| class177/Code06_BaldChief2 | 110_mo_algorithm/14_bald_chief.cpp |
| class177/Code07_MoOnTree1 | 110_mo_algorithm/15_tree_colors.cpp |
| class177/Code07_MoOnTree2 | 110_mo_algorithm/15_tree_colors.cpp |
| class177/Code08_CandyPark1 | 110_mo_algorithm/16_candy_park.cpp |
| class177/Code08_CandyPark2 | 110_mo_algorithm/16_candy_park.cpp |
| class178/Code01_MoOfflineTwice1 | 110_mo_algorithm/17_xor_k_ones.cpp |
| class178/Code01_MoOfflineTwice2 | 110_mo_algorithm/17_xor_k_ones.cpp |
| class178/Code02_OfflineInversion1 | 110_mo_algorithm/18_inversions.cpp |
| class178/Code02_OfflineInversion2 | 110_mo_algorithm/18_inversions.cpp |
| class178/Code03_Abbi1 | 110_mo_algorithm/19_rank_times_value.cpp |
| class178/Code03_Abbi2 | 110_mo_algorithm/19_rank_times_value.cpp |
| class178/Code04_Gosick1 | 110_mo_algorithm/20_multiples.cpp |
| class178/Code04_Gosick2 | 110_mo_algorithm/20_multiples.cpp |
| class179/Code01_NiceDay1 | 110_mo_algorithm/21_shuffle_palindrome.cpp |
| class179/Code01_NiceDay2 | 110_mo_algorithm/21_shuffle_palindrome.cpp |
| class179/Code02_SimpleQuery1 | 110_mo_algorithm/22_two_ranges.cpp |
| class179/Code02_SimpleQuery2 | 110_mo_algorithm/22_two_ranges.cpp |
| class179/Code03_LCP1 | 110_mo_algorithm/23_common_prefix.cpp |
| class179/Code03_LCP2 | 110_mo_algorithm/23_common_prefix.cpp |
| class179/Code04_MaximumMatch1 | 110_mo_algorithm/24_max_matching.cpp |
| class179/Code04_MaximumMatch2 | 110_mo_algorithm/24_max_matching.cpp |
| class179/Code05_Homework1 | 110_mo_algorithm/25_count_between.cpp |
| class179/Code05_Homework2 | 110_mo_algorithm/25_count_between.cpp |
| class179/Code06_NotForget1 | 110_mo_algorithm/26_subsequence_sum.cpp |
| class179/Code06_NotForget2 | 110_mo_algorithm/26_subsequence_sum.cpp |
| class179/Code07_RabbitHole1 | 110_mo_algorithm/27_three_ranges.cpp |
| class179/Code07_RabbitHole2 | 110_mo_algorithm/27_three_ranges.cpp |
| class179/Code08_YnoiCornfield1 | 110_mo_algorithm/28_two_numbers.cpp |
| class179/Code08_YnoiCornfield2 | 110_mo_algorithm/28_two_numbers.cpp |
| class180/Code01_KingdomAndCities1 | 111_virtual_tree/01_isolate_cities.cpp |
| class180/Code01_KingdomAndCities2 | 111_virtual_tree/01_isolate_cities.cpp |
| class180/Code02_BigProject1 | 111_virtual_tree/02_big_project.cpp |
| class180/Code02_BigProject2 | 111_virtual_tree/02_big_project.cpp |
| class180/Code03_War1 | 111_virtual_tree/03_cut_bridges.cpp |
| class180/Code03_War1 | 111_virtual_tree/07_cut_bridges_stack.cpp |
| class180/Code03_War2 | 111_virtual_tree/03_cut_bridges.cpp |
| class180/Code03_War2 | 111_virtual_tree/07_cut_bridges_stack.cpp |
| class180/Code04_WorldTree1 | 111_virtual_tree/04_nearest_office.cpp |
| class180/Code04_WorldTree2 | 111_virtual_tree/04_nearest_office.cpp |
| class180/Code05_TreelandAndViruses1 | 111_virtual_tree/05_viruses.cpp |
| class180/Code05_TreelandAndViruses2 | 111_virtual_tree/05_viruses.cpp |
| class180/Code06_TreasureHunt1 | 111_virtual_tree/06_treasure_hunt.cpp |
| class180/Code06_TreasureHunt2 | 111_virtual_tree/06_treasure_hunt.cpp |
| class181/Code01_PromotionCounting1 | 112_segment_tree_merge_split/01_promotion_counting.cpp |
| class181/Code01_PromotionCounting2 | 112_segment_tree_merge_split/01_promotion_counting.cpp |
| class181/Code02_NeverLand1 | 112_segment_tree_merge_split/02_never_land.cpp |
| class181/Code02_NeverLand2 | 112_segment_tree_merge_split/02_never_land.cpp |
| class181/Code03_RainyDayTail1 | 112_segment_tree_merge_split/04_rainy_day_tail.cpp |
| class181/Code03_RainyDayTail2 | 112_segment_tree_merge_split/04_rainy_day_tail.cpp |
| class181/Code04_LoveRunning1 | 112_segment_tree_merge_split/05_love_running.cpp |
| class181/Code04_LoveRunning2 | 112_segment_tree_merge_split/05_love_running.cpp |
| class181/Code05_MinimizeInversion1 | 112_segment_tree_merge_split/03_tree_rotations.cpp |
| class181/Code05_MinimizeInversion2 | 112_segment_tree_merge_split/03_tree_rotations.cpp |
| class182/Code01_LeadersGroup1 | 112_segment_tree_merge_split/06_leaders_group.cpp |
| class182/Code01_LeadersGroup2 | 112_segment_tree_merge_split/06_leaders_group.cpp |
| class182/Code02_Minimax1 | 112_segment_tree_merge_split/07_minimax.cpp |
| class182/Code02_Minimax2 | 112_segment_tree_merge_split/07_minimax.cpp |
| class182/Code03_Fate1 | 112_segment_tree_merge_split/08_fate.cpp |
| class182/Code03_Fate2 | 112_segment_tree_merge_split/08_fate.cpp |
| class182/Code04_SegmentTreeSplit1 | 112_segment_tree_merge_split/09_segment_tree_split.cpp |
| class182/Code04_SegmentTreeSplit2 | 112_segment_tree_merge_split/09_segment_tree_split.cpp |
| class182/Code05_MassChangeQueries1 | 112_segment_tree_merge_split/10_mass_change_queries.cpp |
| class182/Code05_MassChangeQueries2 | 112_segment_tree_merge_split/10_mass_change_queries.cpp |
| class183/Code01_Ratio1 | 113_centroid_decomposition/01_multiple_of_three.cpp |
| class183/Code01_Ratio2 | 113_centroid_decomposition/01_multiple_of_three.cpp |
| class183/Code02_Exist1 | 113_centroid_decomposition/02_exact_distance.cpp |
| class183/Code02_Exist2 | 113_centroid_decomposition/02_exact_distance.cpp |
| class183/Code03_Race1 | 113_centroid_decomposition/03_race.cpp |
| class183/Code03_Race2 | 113_centroid_decomposition/03_race.cpp |
| class183/Code04_Tree1 | 113_centroid_decomposition/04_pairs_within_k.cpp |
| class183/Code04_Tree2 | 113_centroid_decomposition/04_pairs_within_k.cpp |
| class183/Code05_CloseVertices1 | 113_centroid_decomposition/05_two_limits.cpp |
| class183/Code05_CloseVertices2 | 113_centroid_decomposition/05_two_limits.cpp |
| class183/Code06_Maschera1 | 113_centroid_decomposition/06_sum_of_max.cpp |
| class183/Code06_Maschera2 | 113_centroid_decomposition/06_sum_of_max.cpp |
| class183/Code07_Message1 | 113_centroid_decomposition/07_messages.cpp |
| class183/Code07_Message2 | 113_centroid_decomposition/07_messages.cpp |
| class184/Code01_Capital1 | 113_centroid_decomposition/12_capital.cpp |
| class184/Code01_Capital2 | 113_centroid_decomposition/12_capital.cpp |
| class184/Code02_Difficult1 | 113_centroid_decomposition/08_colored_path.cpp |
| class184/Code02_Difficult2 | 113_centroid_decomposition/08_colored_path.cpp |
| class184/Code03_Courier1 | 113_centroid_decomposition/11_courier.cpp |
| class184/Code03_Courier2 | 113_centroid_decomposition/11_courier.cpp |
| class184/Code04_Shopping1 | 113_centroid_decomposition/13_shopping.cpp |
| class184/Code04_Shopping2 | 113_centroid_decomposition/13_shopping.cpp |
| class184/Code05_Freezing1 | 113_centroid_decomposition/09_best_median.cpp |
| class184/Code05_Freezing2 | 113_centroid_decomposition/09_best_median.cpp |
| class184/Code06_TreeDistance1 | 113_centroid_decomposition/14_closest_pair_in_range.cpp |
| class184/Code06_TreeDistance2 | 113_centroid_decomposition/14_closest_pair_in_range.cpp |
| class184/Code07_ModeString1 | 113_centroid_decomposition/10_pattern_string.cpp |
| class184/Code07_ModeString2 | 113_centroid_decomposition/10_pattern_string.cpp |
| class185/Code01_Wave1 | 113_centroid_decomposition/15_sum_within_k.cpp |
| class185/Code01_Wave2 | 113_centroid_decomposition/15_sum_within_k.cpp |
| class185/Code02_Game1 | 113_centroid_decomposition/16_add_within_k.cpp |
| class185/Code02_Game2 | 113_centroid_decomposition/16_add_within_k.cpp |
| class185/Code03_AtmTree1 | 113_centroid_decomposition/17_kth_nearest.cpp |
| class185/Code03_AtmTree2 | 113_centroid_decomposition/17_kth_nearest.cpp |
| class185/Code04_Fantasy1 | 113_centroid_decomposition/19_supply_station.cpp |
| class185/Code04_Fantasy2 | 113_centroid_decomposition/19_supply_station.cpp |
| class185/Code05_OpenStore1 | 113_centroid_decomposition/18_open_shop.cpp |
| class185/Code05_OpenStore2 | 113_centroid_decomposition/18_open_shop.cpp |
| class185/Code06_ChengDu1 | 113_centroid_decomposition/20_colors_in_range.cpp |
| class185/Code06_ChengDu2 | 113_centroid_decomposition/20_colors_in_range.cpp |
| class185/Code07_HideSeek1 | 113_centroid_decomposition/21_farthest_black.cpp |
| class185/Code07_HideSeek2 | 113_centroid_decomposition/21_farthest_black.cpp |
| class185/Code07_HideSeek3 | 113_centroid_decomposition/22_farthest_black_tour.cpp |
| class185/Code07_HideSeek4 | 113_centroid_decomposition/22_farthest_black_tour.cpp |
| class186/Code01_EulerLCA1 | 114_constant_time_lca/01_lca_euler_tour.cpp |
| class186/Code01_EulerLCA2 | 114_constant_time_lca/01_lca_euler_tour.cpp |
| class186/Code02_DfnLCA1 | 114_constant_time_lca/02_lca_dfn.cpp |
| class186/Code02_DfnLCA2 | 114_constant_time_lca/02_lca_dfn.cpp |
| class187/Code01_LongestPathTree1 | 115_edge_decomposition/01_longest_road.cpp |
| class187/Code01_LongestPathTree2 | 115_edge_decomposition/01_longest_road.cpp |
| class187/Code02_Cobweb1 | 115_edge_decomposition/02_red_black_web.cpp |
| class187/Code02_Cobweb2 | 115_edge_decomposition/02_red_black_web.cpp |
| class187/Code03_PersistentEdgeDecompositionTree1 | 115_edge_decomposition/03_sum_of_distances.cpp |
| class187/Code03_PersistentEdgeDecompositionTree2 | 115_edge_decomposition/03_sum_of_distances.cpp |
| class187/Code04_ViolentWriting1 | 115_edge_decomposition/04_two_trees.cpp |
| class187/Code04_ViolentWriting2 | 115_edge_decomposition/04_two_trees.cpp |
| class187/Code05_Passage1 | 115_edge_decomposition/05_three_trees.cpp |
| class187/Code05_Passage2 | 115_edge_decomposition/05_three_trees.cpp |
| class188/Code01_DirectedEuler1 | 116_euler_path/01_directed_path.cpp |
| class188/Code01_DirectedEuler2 | 116_euler_path/01_directed_path.cpp |
| class188/Code02_UndirectedEuler1 | 116_euler_path/02_undirected_path.cpp |
| class188/Code02_UndirectedEuler2 | 116_euler_path/02_undirected_path.cpp |
| class188/Code03_Arrangement1 | 116_euler_path/03_arrange_pairs.cpp |
| class188/Code03_Arrangement2 | 116_euler_path/03_arrange_pairs.cpp |
| class188/Code04_WordChain1 | 116_euler_path/04_word_chain.cpp |
| class188/Code04_WordChain2 | 116_euler_path/04_word_chain.cpp |
| class188/Code05_LetterPairs1 | 116_euler_path/05_letter_pairs.cpp |
| class188/Code05_LetterPairs2 | 116_euler_path/05_letter_pairs.cpp |
| class188/Code06_CrackingTheSafe1 | 116_euler_path/06_crack_the_safe.cpp |
| class188/Code06_CrackingTheSafe2 | 116_euler_path/06_crack_the_safe.cpp |
| class188/Code07_Password1 | 116_euler_path/07_all_codes.cpp |
| class188/Code07_Password2 | 116_euler_path/07_all_codes.cpp |
| class188/Code08_Taiko1 | 116_euler_path/08_drum.cpp |
| class188/Code08_Taiko2 | 116_euler_path/08_drum.cpp |
| class188/Code09_GarbageTruck1 | 116_euler_path/09_garbage_trucks.cpp |
| class188/Code09_GarbageTruck2 | 116_euler_path/09_garbage_trucks.cpp |
| class188/Code10_Postman1 | 116_euler_path/10_postman.cpp |
| class188/Code10_Postman2 | 116_euler_path/10_postman.cpp |
| class188/Code11_DingXiangRoad1 | 116_euler_path/11_lilac_road.cpp |
| class188/Code11_DingXiangRoad2 | 116_euler_path/11_lilac_road.cpp |
| class189/Code01_SCC1 | 117_strongly_connected/01_scc_template.cpp |
| class189/Code01_SCC2 | 117_strongly_connected/01_scc_template.cpp |
| class189/Code02_SCC1 | 117_strongly_connected/02_scc_no_recursion.cpp |
| class189/Code02_SCC2 | 117_strongly_connected/02_scc_no_recursion.cpp |
| class189/Code03_SCC1 | 117_strongly_connected/03_largest_scc.cpp |
| class189/Code03_SCC2 | 117_strongly_connected/03_largest_scc.cpp |
| class189/Code04_PopularCow1 | 117_strongly_connected/07_popular_cow.cpp |
| class189/Code04_PopularCow2 | 117_strongly_connected/07_popular_cow.cpp |
| class189/Code05_NewsSpread1 | 117_strongly_connected/06_spread_message.cpp |
| class189/Code05_NewsSpread2 | 117_strongly_connected/06_spread_message.cpp |
| class189/Code06_NetworkOfSchools1 | 117_strongly_connected/08_school_network.cpp |
| class189/Code06_NetworkOfSchools2 | 117_strongly_connected/08_school_network.cpp |
| class189/Code07_Spy1 | 117_strongly_connected/09_spy_network.cpp |
| class189/Code07_Spy2 | 117_strongly_connected/09_spy_network.cpp |
| class189/Code08_Checkposts1 | 117_strongly_connected/04_checkposts.cpp |
| class189/Code08_Checkposts2 | 117_strongly_connected/04_checkposts.cpp |
| class189/Code09_HasPath1 | 117_strongly_connected/15_any_two_rooms.cpp |
| class189/Code09_HasPath2 | 117_strongly_connected/15_any_two_rooms.cpp |
| class189/Code10_SafeMarriage1 | 117_strongly_connected/05_stable_marriage.cpp |
| class189/Code10_SafeMarriage2 | 117_strongly_connected/05_stable_marriage.cpp |
| class190/Code01_CondenseTopo1 | 117_strongly_connected/11_condense_template.cpp |
| class190/Code01_CondenseTopo2 | 117_strongly_connected/11_condense_template.cpp |
| class190/Code02_PickMushroom1 | 117_strongly_connected/13_pick_mushrooms.cpp |
| class190/Code02_PickMushroom2 | 117_strongly_connected/13_pick_mushrooms.cpp |
| class190/Code03_RobberyPlan1 | 117_strongly_connected/12_robbery_plan.cpp |
| class190/Code03_RobberyPlan2 | 117_strongly_connected/12_robbery_plan.cpp |
| class190/Code04_OptimalTrade1 | 117_strongly_connected/14_optimal_trade.cpp |
| class190/Code04_OptimalTrade2 | 117_strongly_connected/14_optimal_trade.cpp |
| class190/Code05_MaximumSemi1 | 117_strongly_connected/16_max_semi_connected.cpp |
| class190/Code05_MaximumSemi2 | 117_strongly_connected/16_max_semi_connected.cpp |
| class190/Code06_MinimumTime1 | 117_strongly_connected/17_shortest_time.cpp |
| class190/Code06_MinimumTime2 | 117_strongly_connected/17_shortest_time.cpp |
| class190/Code07_SoftwareInstallation1 | 117_strongly_connected/18_software_install.cpp |
| class190/Code07_SoftwareInstallation2 | 117_strongly_connected/18_software_install.cpp |
| class190/Code08_Candy1 | 117_strongly_connected/19_candy.cpp |
| class190/Code08_Candy2 | 117_strongly_connected/19_candy.cpp |
| class190/Code09_KillingGame1 | 117_strongly_connected/10_killing_game.cpp |
| class190/Code09_KillingGame2 | 117_strongly_connected/10_killing_game.cpp |
| class191/Code01_CutEdge1 | 118_bridges/01_bridges.cpp |
| class191/Code01_CutEdge2 | 118_bridges/01_bridges.cpp |
| class191/Code02_CutEdge1 | 118_bridges/02_critical_connections.cpp |
| class191/Code02_CutEdge2 | 118_bridges/02_critical_connections.cpp |
| class191/Code03_CriticalNetworkLines1 | 118_bridges/03_critical_network_lines.cpp |
| class191/Code03_CriticalNetworkLines2 | 118_bridges/03_critical_network_lines.cpp |
| class191/Code04_BertownRoads1 | 118_bridges/04_bertown_roads.cpp |
| class191/Code04_BertownRoads2 | 118_bridges/04_bertown_roads.cpp |
| class191/Code05_EBCC1 | 118_bridges/05_two_edge_connected.cpp |
| class191/Code05_EBCC2 | 118_bridges/05_two_edge_connected.cpp |
| class191/Code06_Network1 | 118_bridges/07_network.cpp |
| class191/Code06_Network2 | 118_bridges/07_network.cpp |
| class191/Code07_RedundantPaths1 | 118_bridges/06_redundant_paths.cpp |
| class191/Code07_RedundantPaths2 | 118_bridges/06_redundant_paths.cpp |
| class192/Code01_PursuitArtifacts1 | 118_bridges/08_pursuit_for_artifacts.cpp |
| class192/Code01_PursuitArtifacts2 | 118_bridges/08_pursuit_for_artifacts.cpp |
| class192/Code02_MostBridges1 | 118_bridges/09_most_bridges.cpp |
| class192/Code02_MostBridges2 | 118_bridges/09_most_bridges.cpp |
| class192/Code03_PrisonBreak1 | 118_bridges/10_prison_break.cpp |
| class192/Code03_PrisonBreak2 | 118_bridges/10_prison_break.cpp |
| class192/Code04_GodCheat1 | 118_bridges/11_organic_chemistry.cpp |
| class192/Code04_GodCheat2 | 118_bridges/11_organic_chemistry.cpp |
| class192/Code05_Traveler1 | 118_bridges/12_traveler.cpp |
| class192/Code05_Traveler2 | 118_bridges/12_traveler.cpp |
| class192/Code06_OneDirection1 | 118_bridges/13_case_of_computer_network.cpp |
| class192/Code06_OneDirection2 | 118_bridges/13_case_of_computer_network.cpp |
| class192/Code07_MilitaryCamp1 | 118_bridges/14_military_camp.cpp |
| class192/Code07_MilitaryCamp2 | 118_bridges/14_military_camp.cpp |
| class193/Code01_CutVertex1 | 119_cut_vertices/01_cut_vertices.cpp |
| class193/Code01_CutVertex2 | 119_cut_vertices/01_cut_vertices.cpp |
| class193/Code02_Electricity1 | 119_cut_vertices/02_electricity.cpp |
| class193/Code02_Electricity2 | 119_cut_vertices/02_electricity.cpp |
| class193/Code03_Sniffer1 | 119_cut_vertices/03_sniffer.cpp |
| class193/Code03_Sniffer2 | 119_cut_vertices/03_sniffer.cpp |
| class193/Code04_VBCC1 | 119_cut_vertices/04_biconnected.cpp |
| class193/Code04_VBCC2 | 119_cut_vertices/04_biconnected.cpp |
| class193/Code05_VBCC1 | 119_cut_vertices/05_blocks_in_order.cpp |
| class193/Code05_VBCC2 | 119_cut_vertices/05_blocks_in_order.cpp |
| class193/Code06_Recapture1 | 119_cut_vertices/06_recapture.cpp |
| class193/Code06_Recapture2 | 119_cut_vertices/06_recapture.cpp |
| class193/Code07_MiningFarm1 | 119_cut_vertices/07_mining_farm.cpp |
| class193/Code07_MiningFarm2 | 119_cut_vertices/07_mining_farm.cpp |
| class193/Code08_RoundTable1 | 119_cut_vertices/08_round_table.cpp |
| class193/Code08_RoundTable2 | 119_cut_vertices/08_round_table.cpp |
| class194/Code01_RoadsMeet1 | 119_cut_vertices/09_roads_meet.cpp |
| class194/Code01_RoadsMeet2 | 119_cut_vertices/09_roads_meet.cpp |
| class194/Code02_NetworkDamage1 | 119_cut_vertices/10_network_damage.cpp |
| class194/Code02_NetworkDamage2 | 119_cut_vertices/10_network_damage.cpp |
| class194/Code03_PathProblem1 | 119_cut_vertices/12_path_problem.cpp |
| class194/Code03_PathProblem2 | 119_cut_vertices/12_path_problem.cpp |
| class194/Code04_Blockade1 | 119_cut_vertices/15_blockade.cpp |
| class194/Code04_Blockade2 | 119_cut_vertices/15_blockade.cpp |
| class194/Code05_Duathlon1 | 119_cut_vertices/16_duathlon.cpp |
| class194/Code05_Duathlon2 | 119_cut_vertices/16_duathlon.cpp |
| class194/Code06_EdgeQueries1 | 119_cut_vertices/13_edge_queries.cpp |
| class194/Code06_EdgeQueries2 | 119_cut_vertices/13_edge_queries.cpp |
| class194/Code07_Policija1 | 119_cut_vertices/11_policija.cpp |
| class194/Code07_Policija2 | 119_cut_vertices/11_policija.cpp |
| class194/Code08_Tourists1 | 119_cut_vertices/14_tourists.cpp |
| class194/Code08_Tourists2 | 119_cut_vertices/14_tourists.cpp |
| class194/Code09_StrategyGame1 | 119_cut_vertices/17_strategy_game.cpp |
| class194/Code09_StrategyGame2 | 119_cut_vertices/17_strategy_game.cpp |
| class194/Code10_LandPlanning1 | 119_cut_vertices/18_land_planning.cpp |
| class194/Code10_LandPlanning2 | 119_cut_vertices/18_land_planning.cpp |
| class195/Code01_Legacy1 | 120_graph_build_optimize/01_legacy.cpp |
| class195/Code01_Legacy2 | 120_graph_build_optimize/01_legacy.cpp |
| class195/Code02_Journeys1 | 120_graph_build_optimize/02_journeys.cpp |
| class195/Code02_Journeys2 | 120_graph_build_optimize/02_journeys.cpp |
| class195/Code03_Road1 | 120_graph_build_optimize/03_road.cpp |
| class195/Code03_Road2 | 120_graph_build_optimize/03_road.cpp |
| class195/Code04_Desert1 | 120_graph_build_optimize/04_desert.cpp |
| class195/Code04_Desert2 | 120_graph_build_optimize/04_desert.cpp |
| class195/Code05_Bomb1 | 120_graph_build_optimize/05_bomb.cpp |
| class195/Code05_Bomb2 | 120_graph_build_optimize/05_bomb.cpp |
| class195/Code06_BeautifulTreeHLD1 | 120_graph_build_optimize/06_beautiful_tree_chains.cpp |
| class195/Code06_BeautifulTreeHLD2 | 120_graph_build_optimize/06_beautiful_tree_chains.cpp |
| class195/Code07_BeautifulTreeST1 | 120_graph_build_optimize/07_beautiful_tree_doubling.cpp |
| class195/Code07_BeautifulTreeST2 | 120_graph_build_optimize/07_beautiful_tree_doubling.cpp |
| class195/Code08_Forest1 | 120_graph_build_optimize/08_forest.cpp |
| class195/Code08_Forest2 | 120_graph_build_optimize/08_forest.cpp |
| class195/Code09_Jail1 | 120_graph_build_optimize/09_jail.cpp |
| class195/Code09_Jail2 | 120_graph_build_optimize/09_jail.cpp |
| class196/Code01_2SAT1 | 121_two_sat/01_two_sat_template.cpp |
| class196/Code01_2SAT2 | 121_two_sat/01_two_sat_template.cpp |
| class196/Code02_Committee1 | 121_two_sat/02_peace_committee.cpp |
| class196/Code02_Committee2 | 121_two_sat/02_peace_committee.cpp |
| class196/Code03_Astronauts1 | 121_two_sat/03_astronauts.cpp |
| class196/Code03_Astronauts2 | 121_two_sat/03_astronauts.cpp |
| class196/Code04_Constraints1 | 121_two_sat/06_too_many_constraints.cpp |
| class196/Code04_Constraints2 | 121_two_sat/06_too_many_constraints.cpp |
| class196/Code05_Conspiracy1 | 121_two_sat/04_conspiracy.cpp |
| class196/Code05_Conspiracy2 | 121_two_sat/04_conspiracy.cpp |
| class196/Code06_Riddle1 | 121_two_sat/08_riddle.cpp |
| class196/Code06_Riddle2 | 121_two_sat/08_riddle.cpp |
| class196/Code07_Coprime1 | 121_two_sat/09_coprime_solitaire.cpp |
| class196/Code07_Coprime2 | 121_two_sat/09_coprime_solitaire.cpp |
| class196/Code08_RadioStations1 | 121_two_sat/05_radio_stations.cpp |
| class196/Code08_RadioStations2 | 121_two_sat/05_radio_stations.cpp |
| class197/Code01_Mafia1 | 121_two_sat/10_mafia.cpp |
| class197/Code01_Mafia2 | 121_two_sat/10_mafia.cpp |
| class197/Code02_Flags1 | 121_two_sat/11_flags.cpp |
| class197/Code02_Flags2 | 121_two_sat/11_flags.cpp |
| class197/Code03_BinaryCode1 | 121_two_sat/12_binary_code.cpp |
| class197/Code03_BinaryCode2 | 121_two_sat/12_binary_code.cpp |
| class197/Code04_Game1 | 121_two_sat/07_game.cpp |
| class197/Code04_Game2 | 121_two_sat/07_game.cpp |
| class197/Code05_Boolean1 | 121_two_sat/13_boolean.cpp |
| class197/Code05_Boolean2 | 121_two_sat/13_boolean.cpp |
| class198/Code01_Fenwick_Tree_Optimization_cpp | 121_two_sat/14_fenwick_graph.cpp |
| class198/Code01_Fenwick_Tree_Optimization_java | 121_two_sat/14_fenwick_graph.cpp |
| class198/Code02_Persistent_Segment_Tree_Optimization_cpp | 121_two_sat/15_persistent_graph.cpp |
| class198/Code02_Persistent_Segment_Tree_Optimization_java | 121_two_sat/15_persistent_graph.cpp |
| class198/Code03_Cdq_Optimization_2D_cpp | 121_two_sat/16_cdq_graph_2d.cpp |
| class198/Code03_Cdq_Optimization_2D_java | 121_two_sat/16_cdq_graph_2d.cpp |
| class198/Code04_Cdq_Optimization_3D_cpp | 121_two_sat/17_cdq_graph_3d.cpp |
| class198/Code04_Cdq_Optimization_3D_java | 121_two_sat/17_cdq_graph_3d.cpp |
| class198/Code05_Partition_Multiset_cpp_1 | 121_two_sat/18_partition_multiset.cpp |
| class198/Code05_Partition_Multiset_cpp_2 | 121_two_sat/18_partition_multiset.cpp |
| class198/Code05_Partition_Multiset_cpp_3 | 121_two_sat/18_partition_multiset.cpp |
| class198/Code05_Partition_Multiset_java_1 | 121_two_sat/18_partition_multiset.cpp |
| class198/Code05_Partition_Multiset_java_2 | 121_two_sat/18_partition_multiset.cpp |
| class198/Code05_Partition_Multiset_java_3 | 121_two_sat/18_partition_multiset.cpp |
| class198/Code06_Meow_II_cpp_1 | 121_two_sat/19_meow_ii.cpp |
| class198/Code06_Meow_II_cpp_2 | 121_two_sat/19_meow_ii.cpp |
| class198/Code06_Meow_II_cpp_3 | 121_two_sat/19_meow_ii.cpp |
| class198/Code06_Meow_II_java_1 | 121_two_sat/19_meow_ii.cpp |
| class198/Code06_Meow_II_java_2 | 121_two_sat/19_meow_ii.cpp |
| class198/Code06_Meow_II_java_3 | 121_two_sat/19_meow_ii.cpp |
| class199/Code01_DirectedRoads1 | 122_unicyclic_graph/01_directed_roads.cpp |
| class199/Code01_DirectedRoads2 | 122_unicyclic_graph/01_directed_roads.cpp |
| class199/Code02_NumberOfSimplePaths1 | 122_unicyclic_graph/02_simple_paths.cpp |
| class199/Code02_NumberOfSimplePaths2 | 122_unicyclic_graph/02_simple_paths.cpp |
| class199/Code03_Knight1 | 122_unicyclic_graph/04_knight.cpp |
| class199/Code03_Knight2 | 122_unicyclic_graph/04_knight.cpp |
| class199/Code04_RingRoad1 | 122_unicyclic_graph/03_ring_road.cpp |
| class199/Code04_RingRoad2 | 122_unicyclic_graph/03_ring_road.cpp |
| class199/Code05_DiameterMinimize1 | 122_unicyclic_graph/06_min_diameter.cpp |
| class199/Code05_DiameterMinimize2 | 122_unicyclic_graph/06_min_diameter.cpp |
| class199/Code06_Island1 | 122_unicyclic_graph/05_island.cpp |
| class199/Code06_Island2 | 122_unicyclic_graph/05_island.cpp |
| class199/Code07_ShortestDistance_cpp_1 | 122_unicyclic_graph/07_shortest_distance.cpp |
| class199/Code07_ShortestDistance_cpp_2 | 122_unicyclic_graph/07_shortest_distance.cpp |
| class199/Code07_ShortestDistance_java_1 | 122_unicyclic_graph/07_shortest_distance.cpp |
| class199/Code07_ShortestDistance_java_2 | 122_unicyclic_graph/07_shortest_distance.cpp |
| class199/Code08_Journey1 | 122_unicyclic_graph/08_travel.cpp |
| class199/Code08_Journey2 | 122_unicyclic_graph/08_travel.cpp |
| class199/FollowUp1 | 122_unicyclic_graph/01_directed_roads.cpp |
| class199/FollowUp2 | 122_unicyclic_graph/01_directed_roads.cpp |
| class200/Code01_CactusDeleteEdge1 | 123_cactus/01_spanning_subgraphs.cpp |
| class200/Code01_CactusDeleteEdge2 | 123_cactus/01_spanning_subgraphs.cpp |
| class200/Code02_CactusAddEdge1 | 123_cactus/02_add_edges.cpp |
| class200/Code02_CactusAddEdge2 | 123_cactus/02_add_edges.cpp |
| class200/Code03_CactusLongestRoute1 | 123_cactus/04_longest_trail.cpp |
| class200/Code03_CactusLongestRoute2 | 123_cactus/04_longest_trail.cpp |
| class200/Code04_CactusIndependentSet1 | 123_cactus/03_independent_set.cpp |
| class200/Code04_CactusIndependentSet2 | 123_cactus/03_independent_set.cpp |
| class200/Code05_CactusDiameter1 | 123_cactus/05_diameter.cpp |
| class200/Code05_CactusDiameter2 | 123_cactus/05_diameter.cpp |
| class200/Code06_CactusShortestPaths1 | 123_cactus/06_shortest_path.cpp |
| class200/Code06_CactusShortestPaths2 | 123_cactus/06_shortest_path.cpp |
| class200/Code07_MaximumOfShortestPath1 | 123_cactus/07_farthest_pair.cpp |
| class200/Code07_MaximumOfShortestPath2 | 123_cactus/07_farthest_pair.cpp |
| class200/Code08_CactusPathFlip1 | 123_cactus/08_flip_paths.cpp |
| class200/Code08_CactusPathFlip2 | 123_cactus/08_flip_paths.cpp |
| class200/ShowDetail1 | 123_cactus/01_spanning_subgraphs.cpp |
| class200/ShowDetail2 | 123_cactus/01_spanning_subgraphs.cpp |
| class201/Code01_LCT1 | 124_link_cut_tree/01_link_cut_tree.cpp |
| class201/Code01_LCT2 | 124_link_cut_tree/01_link_cut_tree.cpp |
| class201/Code02_DynamicLCA1 | 124_link_cut_tree/02_dynamic_lca.cpp |
| class201/Code02_DynamicLCA2 | 124_link_cut_tree/02_dynamic_lca.cpp |
| class201/Code03_CaveSurvey1 | 124_link_cut_tree/03_cave_survey.cpp |
| class201/Code03_CaveSurvey2 | 124_link_cut_tree/03_cave_survey.cpp |
| class201/Code04_Conflict1 | 124_link_cut_tree/04_tribe_conflict.cpp |
| class201/Code04_Conflict2 | 124_link_cut_tree/04_tribe_conflict.cpp |
| class201/Code05_OTOCI1 | 124_link_cut_tree/05_otoci.cpp |
| class201/Code05_OTOCI2 | 124_link_cut_tree/05_otoci.cpp |
| class201/Code06_Bounce1 | 124_link_cut_tree/06_bounce_sheep.cpp |
| class201/Code06_Bounce2 | 124_link_cut_tree/06_bounce_sheep.cpp |
| class201/Code07_Network1 | 124_link_cut_tree/07_network.cpp |
| class201/Code07_Network2 | 124_link_cut_tree/07_network.cpp |
| class202/Code01_DynamicAddMul1 | 124_link_cut_tree/08_add_mul_path.cpp |
| class202/Code01_DynamicAddMul2 | 124_link_cut_tree/08_add_mul_path.cpp |
| class202/Code02_Coloring1 | 124_link_cut_tree/09_coloring.cpp |
| class202/Code02_Coloring2 | 124_link_cut_tree/09_coloring.cpp |
| class202/Code03_TrigeminalTree1 | 124_link_cut_tree/10_ternary_neurons.cpp |
| class202/Code03_TrigeminalTree2 | 124_link_cut_tree/10_ternary_neurons.cpp |
| class202/Code04_TreeDyeing1 | 124_link_cut_tree/11_tree_painting.cpp |
| class202/Code04_TreeDyeing2 | 124_link_cut_tree/11_tree_painting.cpp |
| class202/Code05_Alliance1 | 124_link_cut_tree/12_planet_alliance.cpp |
| class202/Code05_Alliance2 | 124_link_cut_tree/12_planet_alliance.cpp |
| class202/Code06_Running1 | 124_link_cut_tree/13_long_run.cpp |
| class202/Code06_Running2 | 124_link_cut_tree/13_long_run.cpp |
| class202/Code07_Flight1 | 124_link_cut_tree/14_flight_routes.cpp |
| class202/Code07_Flight2 | 124_link_cut_tree/14_flight_routes.cpp |
| class203/Code01_WaterManager1 | 124_link_cut_tree/15_water_manager.cpp |
| class203/Code01_WaterManager2 | 124_link_cut_tree/15_water_manager.cpp |
| class203/Code02_MinimumDifference1 | 124_link_cut_tree/16_min_difference_tree.cpp |
| class203/Code02_MinimumDifference2 | 124_link_cut_tree/16_min_difference_tree.cpp |
| class203/Code03_MagicForest1 | 124_link_cut_tree/17_magic_forest.cpp |
| class203/Code03_MagicForest2 | 124_link_cut_tree/17_magic_forest.cpp |
| class203/Code04_Warmth1 | 124_link_cut_tree/18_warm_path.cpp |
| class203/Code04_Warmth2 | 124_link_cut_tree/18_warm_path.cpp |
| class203/Code05_StrictSecondMinimum1 | 124_link_cut_tree/19_second_mst.cpp |
| class203/Code05_StrictSecondMinimum2 | 124_link_cut_tree/19_second_mst.cpp |
| class203/Code05_StrictSecondMinimum3 | 124_link_cut_tree/19_second_mst.cpp |
| class203/Code05_StrictSecondMinimum4 | 124_link_cut_tree/19_second_mst.cpp |
| class203/Code06_ChangingRoads1 | 124_link_cut_tree/20_changing_roads.cpp |
| class203/Code06_ChangingRoads2 | 124_link_cut_tree/20_changing_roads.cpp |
| class203/Code07_CityConstruction1 | 124_link_cut_tree/21_city_construction.cpp |
| class203/Code07_CityConstruction2 | 124_link_cut_tree/21_city_construction.cpp |
| class204/Code01_GreatIntegration1 | 124_link_cut_tree/22_edge_load.cpp |
| class204/Code01_GreatIntegration2 | 124_link_cut_tree/22_edge_load.cpp |
| class204/Code02_QTREE6_1 | 124_link_cut_tree/23_qtree6.cpp |
| class204/Code02_QTREE6_2 | 124_link_cut_tree/23_qtree6.cpp |
| class204/Code03_QTREE7_1 | 124_link_cut_tree/24_qtree7.cpp |
| class204/Code03_QTREE7_2 | 124_link_cut_tree/24_qtree7.cpp |
| class204/Code04_QTREE5_1 | 124_link_cut_tree/25_qtree5.cpp |
| class204/Code04_QTREE5_2 | 124_link_cut_tree/25_qtree5.cpp |
| class204/Code05_Capital1 | 124_link_cut_tree/26_capitals.cpp |
| class204/Code05_Capital2 | 124_link_cut_tree/26_capitals.cpp |
| class204/Code06_NewBarns1 | 124_link_cut_tree/27_new_barns.cpp |
| class204/Code06_NewBarns2 | 124_link_cut_tree/27_new_barns.cpp |
| class204/Code07_Fairyland1 | 124_link_cut_tree/28_interval_components.cpp |
| class204/Code07_Fairyland2 | 124_link_cut_tree/28_interval_components.cpp |
| class204/Code08_DynamicGraph1 | 124_link_cut_tree/29_dynamic_graph.cpp |
| class204/Code08_DynamicGraph2 | 124_link_cut_tree/29_dynamic_graph.cpp |
| class205/Code01_ClosestPair1 | 125_kd_tree/01_closest_pair.cpp |
| class205/Code01_ClosestPair2 | 125_kd_tree/01_closest_pair.cpp |
| class205/Code02_QueryKthFarthest1 | 125_kd_tree/02_kth_farthest.cpp |
| class205/Code02_QueryKthFarthest2 | 125_kd_tree/02_kth_farthest.cpp |
| class205/Code03_ChocolateKingdom1 | 125_kd_tree/03_chocolate.cpp |
| class205/Code03_ChocolateKingdom2 | 125_kd_tree/03_chocolate.cpp |
| class205/Code04_SimpleProblem1 | 125_kd_tree/04_rect_sum.cpp |
| class205/Code04_SimpleProblem2 | 125_kd_tree/04_rect_sum.cpp |
| class205/Code04_SimpleProblem3 | 125_kd_tree/05_rect_sum_groups.cpp |
| class205/Code04_SimpleProblem4 | 125_kd_tree/05_rect_sum_groups.cpp |
| class205/Code05_KdtLazyTag1 | 125_kd_tree/06_add_tag.cpp |
| class205/Code05_KdtLazyTag2 | 125_kd_tree/06_add_tag.cpp |
| class205/Code05_KdtLazyTag3 | 125_kd_tree/07_add_tag_groups.cpp |
| class205/Code05_KdtLazyTag4 | 125_kd_tree/07_add_tag_groups.cpp |
| class205/Code06_AngelDoll1 | 125_kd_tree/08_angel_doll.cpp |
| class205/Code06_AngelDoll2 | 125_kd_tree/08_angel_doll.cpp |
| class205/Code07_3DPartialOrder1 | 125_kd_tree/09_3d_partial_order.cpp |
| class205/Code07_3DPartialOrder2 | 125_kd_tree/09_3d_partial_order.cpp |
| class206/Code01_ShootingGallery1 | 125_kd_tree/10_shooting_gallery.cpp |
| class206/Code01_ShootingGallery2 | 125_kd_tree/10_shooting_gallery.cpp |
| class206/Code02_CameraRelocationAndQueries1 | 125_kd_tree/11_cameras.cpp |
| class206/Code02_CameraRelocationAndQueries2 | 125_kd_tree/11_cameras.cpp |
| class206/Code03_4DPartialOrder1 | 125_kd_tree/12_4d_chain.cpp |
| class206/Code03_4DPartialOrder2 | 125_kd_tree/12_4d_chain.cpp |
| class206/Code04_LaoshanBaihua1 | 125_kd_tree/13_kth_in_rect.cpp |
| class206/Code04_LaoshanBaihua2 | 125_kd_tree/13_kth_in_rect.cpp |
| class206/Code05_Jump1 | 125_kd_tree/14_jump.cpp |
| class206/Code05_Jump2 | 125_kd_tree/14_jump.cpp |

</details>
