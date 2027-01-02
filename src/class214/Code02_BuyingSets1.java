package class214;

// 购买集合，java版
// 一共有p个集合，编号1~p，每个集合中的元素都是1到p之间的整数
// 给定每个集合的元素个数和所有元素，同一个集合中没有重复元素
// 给定每个集合的价格，价格可能为正数、负数、0
// 题目保证，任意k个集合的并集大小 >= k
// 希望买下若干个集合，使得这些集合的并集大小 == 买下集合的个数
// 打印最小的总价，允许一个集合也不买，那么总价为0
// 1 <= 每个集合的元素个数 <= p <= 300
// -10^6 <= 每个集合的价格 <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/CF103E
// 测试链接 : https://codeforces.com/problemset/problem/103/E
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStreamWriter;
import java.io.PrintWriter;

public class Code02_BuyingSets1 {

	public static int MAXN = 1001;
	public static int MAXM = 100001;
	public static long INF = 1L << 60;
	public static int p, n;

	// 数字B > 所有集合的价格绝对值之和
	public static long B = 1L << 30;

	public static int[] head = new int[MAXN];
	public static int[] nxt = new int[MAXM << 1];
	public static int[] to = new int[MAXM << 1];
	public static long[] limit = new long[MAXM << 1];
	public static int cntg;

	public static int[] dis = new int[MAXN];
	public static int[] que = new int[MAXN];
	public static int[] cur = new int[MAXN];

	public static void addEdge(int u, int v, long w) {
		nxt[++cntg] = head[u];
		to[cntg] = v;
		limit[cntg] = w;
		head[u] = cntg;
	}

	public static void bfs(int s) {
		for (int i = 1; i <= n; i++) {
			dis[i] = n;
			cur[i] = head[i];
		}
		dis[s] = 0;
		int l = 1, r = 0;
		que[++r] = s;
		while (l <= r) {
			int u = que[l++];
			for (int e = head[u]; e > 0; e = nxt[e]) {
				int v = to[e];
				long lim = limit[e];
				if (dis[v] == n && lim > 0) {
					dis[v] = dis[u] + 1;
					que[++r] = v;
				}
			}
		}
	}

	public static long dfs(int u, long rest, int t) {
		if (u == t) {
			return rest;
		}
		long flow = 0;
		for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
			cur[u] = e;
			int v = to[e];
			long lim = limit[e];
			if (dis[u] + 1 == dis[v] && lim > 0) {
				long k = dfs(v, Math.min(rest, lim), t);
				flow += k;
				rest -= k;
				limit[e] -= k;
				limit[e ^ 1] += k;
			}
		}
		return flow;
	}

	public static long maxflow(int s, int t) {
		long ans = 0;
		bfs(s);
		while (dis[t] != n) {
			ans += dfs(s, INF, t);
			bfs(s);
		}
		return ans;
	}

	public static void main(String[] args) throws IOException {
		FastReader in = new FastReader(System.in);
		PrintWriter out = new PrintWriter(new OutputStreamWriter(System.out));
		// 集合i对应节点i，元素j对应节点p + j
		p = in.nextInt();
		n = p << 1;
		int s = ++n;
		int t = ++n;
		cntg = 1;
		// 最大权闭合子图，源点阵营表示选择，汇点阵营表示不选择
		// 选择一个集合，就必须选择该集合包含的所有元素
		for (int i = 1, m; i <= p; i++) {
			m = in.nextInt();
			for (int j = 1, v; j <= m; j++) {
				v = in.nextInt();
				addEdge(i, p + v, INF);
				addEdge(p + v, i, 0);
			}
		}
		// 价格为c的集合，点权设置为B - c
		long sum = 0;
		for (int i = 1, c; i <= p; i++) {
			c = in.nextInt();
			sum += B - c;
			addEdge(s, i, B - c);
			addEdge(i, s, 0);
		}
		// 每个元素的点权设置为-B，同一个元素只扣一次B
		for (int j = 1; j <= p; j++) {
			addEdge(p + j, t, B);
			addEdge(t, p + j, 0);
		}
		// 假设买下k个集合，并集大小为r，总价为cost
		// 并集中的元素必须选择，因为存在依赖关系
		// 并集之外的元素在最优方案中不会选择，因为元素的点权为负
		// 此时点权和 = B * (k - r) - cost
		// 题目保证r >= k，如果r > k，点权和一定小于0，还不如什么都不选
		// 所以最优方案一定满足r == k，此时点权和 = -cost
		// 所有正点权之和 - 最小割 = 最大点权和 = 最小总价的相反数
		out.println(maxflow(s, t) - sum);
		out.flush();
		out.close();
	}

	// 读写工具类
	static class FastReader {

		private final byte[] buffer = new byte[1 << 16];
		private int ptr = 0, len = 0;
		private final InputStream in;

		FastReader(InputStream in) {
			this.in = in;
		}

		private int readByte() throws IOException {
			if (ptr >= len) {
				len = in.read(buffer);
				ptr = 0;
				if (len <= 0)
					return -1;
			}
			return buffer[ptr++];
		}

		int nextInt() throws IOException {
			int c;
			do {
				c = readByte();
			} while (c <= ' ' && c != -1);
			boolean neg = false;
			if (c == '-') {
				neg = true;
				c = readByte();
			}
			int val = 0;
			while (c > ' ' && c != -1) {
				val = val * 10 + (c - '0');
				c = readByte();
			}
			return neg ? -val : val;
		}

	}

}
