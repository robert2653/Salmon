vector<int> ans; // 字典序最小 => sort g[u] 由大到小
[&](this auto &&self, int u) -> void {
	while (g[u].size()) {
		int v = g[u].back();
		g[u].pop_back();
		self(v);
	}
	ans.push_back(u);
} (0); reverse(ans.begin(), ans.end());