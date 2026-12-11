// general graph max matching, 1-based, O(V^3)
// mat[u] = matched vertex of u, 0 if unmatched
struct Blossom {
	int n, tim = 0;
	vector<vector<int>> g;
	vector<int> mat, pre, f, typ, vis; // typ 1: outer, 2: inner
	queue<int> q;
	Blossom(int n) : n(n), g(n + 1), mat(n + 1), pre(n + 1),
		f(n + 1), typ(n + 1), vis(n + 1) {}
	void addEdge(int u, int v) {
		g[u].push_back(v), g[v].push_back(u);
	}
	int find(int x) { return f[x] == x ? x : f[x] = find(f[x]); }
	int lca(int x, int y) {
		for (tim++; ; swap(x, y)) if (x) {
			x = find(x);
			if (vis[x] == tim) return x;
			vis[x] = tim;
			x = pre[mat[x]];
		}
	}
	void blossom(int x, int y, int l) { // contract path x -> l
		while (find(x) != l) {
			pre[x] = y;
			y = mat[x];
			if (typ[y] == 2) typ[y] = 1, q.push(y);
			if (find(x) == x) f[x] = l;
			if (find(y) == y) f[y] = l;
			x = pre[y];
		}
	}
	bool bfs(int s) {
		iota(f.begin(), f.end(), 0);
		fill(typ.begin(), typ.end(), 0);
		q = queue<int>({s});
		typ[s] = 1;
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			for (int v : g[u]) {
				if (find(u) == find(v) || typ[v] == 2) continue;
				if (typ[v] == 1) {
					int l = lca(u, v);
					blossom(u, v, l);
					blossom(v, u, l);
				} else {
					typ[v] = 2;
					pre[v] = u;
					if (!mat[v]) { // augment along pre
						for (int x = v, nxt; x; x = nxt) {
							nxt = mat[pre[x]];
							mat[x] = pre[x];
							mat[pre[x]] = x;
						}
						return true;
					}
					typ[mat[v]] = 1;
					q.push(mat[v]);
				}
			}
		}
		return false;
	}
	int work() {
		int res = 0;
		for (int i = 1; i <= n; i++) if (!mat[i]) res += bfs(i);
		return res;
	}
};
