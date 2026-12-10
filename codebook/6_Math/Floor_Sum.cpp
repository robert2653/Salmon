// sum_{i=0}^{n-1} floor((a * i + b) / m), m > 0, O(log m)
// sum (a * i + b) % m = sum (a * i + b) - m * floorSum
ll floorSum(ll n, ll m, ll a, ll b) {
	ll ans = 0;
	if (a < 0) {
		ll a2 = (a % m + m) % m;
		ans -= n * (n - 1) / 2 * ((a2 - a) / m), a = a2;
	}
	if (b < 0) {
		ll b2 = (b % m + m) % m;
		ans -= n * ((b2 - b) / m), b = b2;
	}
	while (true) {
		if (a >= m) ans += n * (n - 1) / 2 * (a / m), a %= m;
		if (b >= m) ans += n * (b / m), b %= m;
		ll y = a * n + b;
		if (y < m) break;
		n = y / m, b = y % m;
		swap(m, a);
	}
	return ans;
}
