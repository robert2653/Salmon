// q vs circumcircle of CCW p[0..2]: in 1, on 0, out -1	
// exact for |x|, |y| <= 1e9
int pointInCC(array<P, 3> p, P q) {
	i128 det = 0;
	for (int i = 0; i < 3; i++) det += i128(abs2(p[i]) - abs2(q)) *
		cross(p[(i + 1) % 3] - q, p[(i + 2) % 3] - q);
	return sign(det);
}