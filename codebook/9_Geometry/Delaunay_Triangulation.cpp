// no point strictly inside any triangle's circumcircle, <= 3n edges
// P = Pt<ll>, points must be distinct; edge (id[u], id[v]) for v in g[u]
struct Delaunay {
	int n;
	vector<int> id; // sorted index -> original index
	vector<P> p;
	vector<set<int>> g;
	Delaunay(const vector<P> &a) : n(a.size()), id(n), p(n), g(n) {
		iota(id.begin(), id.end(), 0);
		sort(id.begin(), id.end(), [&](int i, int j) { return a[i] < a[j]; });
		for (int i = 0; i < n; i++) p[i] = a[id[i]];
		divide(0, n - 1);
	}
	void addEdge(int u, int v) { g[u].insert(v), g[v].insert(u); }
	void divide(int l, int r) {
		if (l >= r) return;
		if (l + 1 == r) return addEdge(l, r);
		int m = (l + r) / 2, nw[2] = {l, r};
		divide(l, m), divide(m + 1, r);
		auto go = [&](int t) { // lower common tangent
			P a = p[nw[0]], b = p[nw[1]];
			for (int v : g[nw[t]]) {
				int o = dir(p[v], {a, b});
				if (o > 0 || (o == 0 && abs2((t ? a : b) - p[v]) < abs2(b - a)))
					return nw[t] = v, true;
			}
			return false;
		};
		while (go(0) || go(1));
		addEdge(nw[0], nw[1]);
		while (true) {
			P a = p[nw[0]], b = p[nw[1]];
			int ch = -1, sd = 0;
			for (int t = 0; t < 2; t++) for (int v : g[nw[t]])
				if (dir(p[v], {a, b}) < 0 && (ch == -1 || pointInCC({a, b, p[ch]}, p[v]) > 0))
					ch = v, sd = t;
			if (ch == -1) break; // upper common tangent
			int u = nw[sd];
			P s = p[u], o = p[nw[sd ^ 1]], c = p[ch];
			for (auto it = g[u].begin(); it != g[u].end(); ) {
				P v = p[*it];
				if (dir(o, {s, v}) * dir(c, {s, v}) < 0 && dir(s, {o, c}) * dir(v, {o, c}) < 0)
					g[*it].erase(u), it = g[u].erase(it);
				else it++;
			}
			nw[sd] = ch;
			addEdge(nw[0], nw[1]);
		}
	}
};
Pt<double> circumcenter(P a, P b, P c) { // a, b, c 的外接圓圓心, 不能共線
	b = b - a, c = c - a;
	double d = 2.0 * cross(b, c), B = abs2(b), C = abs2(c);
	return {a.x + (c.y * B - b.y * C) / d, a.y + (b.x * C - c.x * B) / d};
}