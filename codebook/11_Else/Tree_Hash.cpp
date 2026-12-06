// rooted tree, non-rooted: use centroid as roots
ull seed = mt19937_64(114514)();
ull shift(ull x) {
	x ^= x << 13;
	x ^= x >> 7;
	x ^= x << 17;
	return x;
}
auto dfs = [&](auto &&self, int u, int p) -> ull {
	ull sum = seed;
	for (int i : g[u]) if (i != p)
		sum += shift(self(self, i, u));
	return sum;
};