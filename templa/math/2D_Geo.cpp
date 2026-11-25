template <class T>
void polar_angle_sort(V<T> &P) {
	auto half = [](const T& p) {
		return p.y > 0 || (p.y == 0 && p.x > 0);
	};
	ranges::sort(P, [&](const T &x, const T &y){
		if(half(x) != half(y)) return half(x) > half(y);
		return x.x * y.y > x.y * y.x;
	});
}