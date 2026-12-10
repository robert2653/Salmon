struct Hungarian { // 0-based, O(VE)
	int n, m;
	vector<vector<int>> g;
	vector<int> use, vis;
	vector<pair<int, int>> ans;
	Hungarian(int n, int m) : n(n), m(m), g(n + m), use(n + m, -1), vis(n + m) {}
	void addEdge(int u, int v) {
		g[u].push_back(n + v);
		g[n + v].push_back(u);
	}
	bool dfs(int u) {
		for (int v : g[u]) {
			if (vis[v]) continue;
			vis[v] = 1;
			if (use[v] == -1 || dfs(use[v])) {
				use[v] = u;
				return true;
			}
		}
		return false;
	}
	vector<pair<int, int>> work() {
		for (int i = 0; i < n; i++) {
			fill(vis.begin(), vis.end(), 0);
			dfs(i);
		}
		for (int i = n; i < n + m; i++)
			if (use[i] != -1) ans.emplace_back(use[i], i - n);
		return ans;
	}
};