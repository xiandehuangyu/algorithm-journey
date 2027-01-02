package class214;

// 最大权闭合子图模板题，太空飞行计划，java版
// 一共有m个实验，编号从1到m，一共有p台仪器，编号从1到p
// 给定每个实验的收益、每个实验需要的所有仪器的编号、每台仪器的费用
// 每个实验需要的仪器数量不给出，遇到 "\r\n" 表示仪器编号读取结束
// 如果选择某个实验，那么该实验所需的仪器一定要凑齐
// 一台仪器可以被多个实验使用，费用只算一次
// 利润 = 选择实验的总收益 - 所需仪器的总费用，找到任意一种最优方案
// 第一行打印选择了哪些实验，第二行打印配置了哪些仪器，第三行打印最大利润
// 1 <= m, p <= 50
// 1 <= 收益、费用 <= 2^31 - 1
// 测试链接 : https://www.luogu.com.cn/problem/P2762
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStreamWriter;
import java.io.PrintWriter;

public class Code01_MaximumWeightClosure1 {

	public static int MAXN = 201;
	public static int MAXM = 3001;
	public static long INF = 1L << 60;
	public static int m, p, n;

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
		// 实验i对应节点i，仪器j对应节点m + j
		m = in.nextInt();
		p = in.nextInt();
		n = m + p;
		int s = ++n;
		int t = ++n;
		cntg = 1;
		long sum = 0;
		// 最大权闭合子图，源点阵营表示选择，汇点阵营表示不选择
		// 实验为正权点，源点连向实验，容量为收益
		// 仪器为负权点，仪器连向汇点，容量为费用
		// 实验依赖仪器，实验连向仪器，容量为INF，最小割不会割掉这样的边，保证闭合性
		for (int i = 1, w, j; i <= m; i++) {
			w = in.nextInt();
			sum += w;
			addEdge(s, i, w);
			addEdge(i, s, 0);
			while (in.hasNextInt()) {
				j = in.nextInt();
				addEdge(i, m + j, INF);
				addEdge(m + j, i, 0);
			}
		}
		for (int j = 1, w; j <= p; j++) {
			w = in.nextInt();
			addEdge(m + j, t, w);
			addEdge(t, m + j, 0);
		}
		// 所有正点权之和 - 最小割 = 最大权闭合子图的点权和
		long ans = sum - maxflow(s, t);
		// 最后的残量网络中，从源点出发能到达的原图节点，组成一个最大权闭合子图
		for (int i = 1; i <= m; i++) {
			if (dis[i] != n) {
				out.print(i + " ");
			}
		}
		out.println();
		for (int j = 1; j <= p; j++) {
			if (dis[m + j] != n) {
				out.print(j + " ");
			}
		}
		out.println();
		out.println(ans);
		out.flush();
		out.close();
	}

	// 读写工具类
	static class FastReader {

		private final byte[] buffer = new byte[1 << 16];
		private int ptr = 0, len = 0;
		private final InputStream in;
		private int c = ' ';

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

		boolean hasNextInt() throws IOException {
			while (c == ' ' || c == '\t') {
				c = readByte();
			}
			return c > ' ';
		}

		int nextInt() throws IOException {
			while (c <= ' ' && c != -1) {
				c = readByte();
			}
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
