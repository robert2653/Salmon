// chmin, chmax, add on [l, r), query sum; O(n log^2 n)
struct SegmentTreeBeats { // [l, r)
	static constexpr ll INF = 4E18;
	struct Half { // h[1] stores -a[i]: chmax = chmin on h[1]
		ll m1 = -INF, m2 = -INF, c = 0; // max, 2nd max, cnt
		friend Half operator+(Half a, Half b) {
			if (a.m1 < b.m1) swap(a, b);
			if (a.m1 > b.m1) return {a.m1, max(a.m2, b.m1), a.c};
			return {a.m1, max(a.m2, b.m2), a.c + b.c};
		}
	};
	struct Info {
		ll sum = 0, len = 0, add = 0;
		Half h[2];
	};
	int n;
	vector<Info> info;
	SegmentTreeBeats(vector<ll> a) : n(a.size()), info(4 * n)
	{ build(a, 0, n, 1); }
	void build(vector<ll> &a, int l, int r, int p) {
		info[p].len = r - l;
		if (r - l == 1) {
			info[p].sum = a[l];
			info[p].h[0] = {a[l], -INF, 1};
			info[p].h[1] = {-a[l], -INF, 1};
			return;
		}
		int m = (l + r) / 2;
		build(a, l, m, 2 * p);
		build(a, m, r, 2 * p + 1);
		pull(p);
	}
	void pull(int p) {
		auto &a = info[2 * p], &b = info[2 * p + 1];
		info[p].sum = a.sum + b.sum;
		for (int s : {0, 1}) info[p].h[s] = a.h[s] + b.h[s];
	}
	void add(int p, ll v) {
		auto &f = info[p];
		f.sum += v * f.len;
		f.add += v;
		f.h[0].m1 += v, f.h[0].m2 += v;
		f.h[1].m1 -= v, f.h[1].m2 -= v;
	}
	void chmin(int p, int s, ll v) { // s = 1: chmax(-v)
		auto &h = info[p].h;
		if (h[s].m1 <= v) return;
		info[p].sum -= (h[s].m1 - v) * h[s].c * (s ? -1 : 1);
		ll x = -h[s].m1; // old max, seen from the other side
		if (h[!s].m1 == x) h[!s].m1 = -v;
		if (h[!s].m2 == x) h[!s].m2 = -v;
		h[s].m1 = v;
	}
	void push(int p) {
		for (int q : {2 * p, 2 * p + 1}) {
			add(q, info[p].add);
			for (int s : {0, 1}) chmin(q, s, info[p].h[s].m1);
		}
		info[p].add = 0;
	}
	// op 0: chmin, 1: chmax, 2: add
	void update(int ql, int qr, int op, ll v)
	{ update(ql, qr, op, op == 1 ? -v : v, 0, n, 1); }
	void update(int ql, int qr, int op, ll v,
		int l, int r, int p) {
		auto &h = info[p].h;
		if (qr <= l || ql >= r || op < 2 && h[op].m1 <= v) return;
		if (ql <= l && r <= qr && (op == 2 || h[op].m2 < v)) {
			op == 2 ? add(p, v) : chmin(p, op, v);
			return;
		}
		int m = (l + r) / 2;
		push(p);
		update(ql, qr, op, v, l, m, 2 * p);
		update(ql, qr, op, v, m, r, 2 * p + 1);
		pull(p);
	}
	ll query(int ql, int qr) { return query(ql, qr, 0, n, 1); }
	ll query(int ql, int qr, int l, int r, int p) {
		if (qr <= l || ql >= r) return 0;
		if (ql <= l && r <= qr) return info[p].sum;
		int m = (l + r) / 2;
		push(p);
		ll res = query(ql, qr, l, m, 2 * p);
		return res + query(ql, qr, m, r, 2 * p + 1);
	}
};