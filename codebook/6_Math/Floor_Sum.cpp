// sum_{i=0}^{n-1} floor((a * i + b) / m), a, b >= 0
// sum (a * i + b) % m = sum (a * i + b) - m * floorSum
ll floorSum(ll n, ll m, ll a, ll b) { // O(log m)
	ll ans = 0;
	if (a >= m) ans += n * (n - 1) / 2 * (a / m), a %= m;
	if (b >= m) ans += n * (b / m), b %= m;
	ll y = (a * n + b) / m, x = y * m - b;
	if (y == 0) return ans;
	ans += (n - (x + a - 1) / a) * y;
	return ans + floorSum(y, a, m, (a - x % a) % a);
}