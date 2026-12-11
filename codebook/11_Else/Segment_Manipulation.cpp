auto era = [&](set<pair<int, int>> &st, int L, int R) {
	auto it = st.lower_bound({L, -1});
	if (it != st.begin() && prev(it)->second >= L) --it;
	while (it != st.end() && it->first <= R) {
		auto [l, r] = *it;
		it = st.erase(it);
		if (l < L) st.emplace(l, L - 1);
		if (R < r) st.emplace(R + 1, r);
	}
}; // ff0ab0
// remove + 1 for strictly overlap
auto ins = [&](set<pair<int, int>> &st, int L, int R) {
	auto it = st.lower_bound({L, -1});
	if (it != st.begin() && prev(it)->second + 1 >= L) --it;
	while (it != st.end() && it->first <= R + 1) {
		chmin(L, it->first), chmax(R, it->second);
		it = st.erase(it);
	}
	st.emplace(L, R);
}; // d70404
auto find = [&](const set<pair<int, int>> &st, int i) {
	auto it = st.lower_bound({i + 1, -1});
	if (it != st.begin()) {
		--it;
		if (it->second >= i) return it;
	}
	return st.end();
}; // c69df5