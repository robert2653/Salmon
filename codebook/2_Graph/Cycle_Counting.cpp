// 依 (deg, id) 排出 total order, 每個環只在 rank 最大的點被數到一次
auto countTriangles = [&]() { // O(m sqrt m)
	auto cmp = [&](int u, int v) {
		return pair(g[u].size(), u) < pair(g[v].size(), v);
	};
	vector<bool> vis(n);
	long long ans = 0;
	for (int u = 0; u < n; u++) {
		for (int v : g[u]) if (cmp(v, u)) vis[v] = true;
		for (int v : g[u]) {
			if (!cmp(v, u)) continue;
			for (int w : g[v]) if (cmp(w, v) && vis[w]) ans++;
		}
		for (int v : g[u]) vis[v] = false;
	}
	return ans;
}; // a89e87
auto countFourCycles = [&]() { // O(m sqrt m)
	auto cmp = [&](int u, int v) {
		return pair(g[u].size(), u) < pair(g[v].size(), v);
	};
	vector<int> cnt(n);
	long long ans = 0;
	for (int a = 0; a < n; a++) { // a 是環上 rank 最大的點, c 是 a 的對角
		for (int b : g[a]) {
			if (!cmp(b, a)) continue;
			for (int c : g[b])
				if (cmp(c, a)) ans += cnt[c]++;
		}
		for (int b : g[a]) {
			if (!cmp(b, a)) continue;
			for (int c : g[b]) cnt[c] = 0;
		}
	}
	return ans;
}; // ab74ae