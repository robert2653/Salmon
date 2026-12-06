// returns <= 4n {w, u, v}; sort them and run Kruskal
vector<array<ll, 3>> manhattanMST(vector<array<ll, 2>> p) {
	int n = p.size();
	vector<int> id(n);
	iota(id.begin(), id.end(), 0);
	vector<array<ll, 3>> e;
	for (int k = 0; k < 4; k++) {
		sort(id.begin(), id.end(), [&](int i, int j) {
			return p[i][0] + p[i][1] < p[j][0] + p[j][1];
		});
		map<ll, int> sweep; // -y -> id
		for (int i : id) {
			for (auto it = sweep.lower_bound(-p[i][1]); it != sweep.end(); it = sweep.erase(it)) {
				int j = it->second;
				ll dx = p[i][0] - p[j][0], dy = p[i][1] - p[j][1];
				if (dy > dx) break;
				e.push_back({dx + dy, i, j});
			}
			sweep[-p[i][1]] = i;
		}
		for (auto &[x, y] : p) {
			if (k & 1) x = -x;
			else swap(x, y);
		}
	}
	return e;
}