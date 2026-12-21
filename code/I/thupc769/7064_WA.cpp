#include <stdio.h>

typedef struct {
	long long x[3], y[3];
} triangle_t;

bool solvable(long long c1, long long c2, long long a1, long long a2, long long b1, long long b2) {
	long long dx = c1 * b2 - c2 * b1, dy = a1 * c2 - a2 * c1, d = a1 * b2 - a2 * b1;
	return dx % d == 0 && dy % d == 0;
}

bool check(triangle_t p, triangle_t q) {
	return 
		p.x[1] - p.x[0] == q.x[1] - q.x[0] && 
		p.y[1] - p.y[0] == q.y[1] - q.y[0] && 
		p.x[2] - p.x[0] == q.x[2] - q.x[0] &&
		p.y[2] - p.y[0] == q.y[2] - q.y[0] &&
		solvable(p.x[0] - q.x[0], p.y[0] - q.y[0], 
				 (p.x[0] - p.x[1]) * 3, (p.y[0] - p.y[1]) * 3,
				 (p.x[0] - p.x[2]) * 3, (p.y[0] - p.y[2]) * 3);
}

triangle_t reflect(triangle_t p, int v){
	p.x[v] = p.x[(v + 1) % 3] + p.x[(v + 2) % 3] - p.x[v];
	p.y[v] = p.y[(v + 1) % 3] + p.y[(v + 2) % 3] - p.y[v];;
	return p;
}

int main() {
	static int instru[18][2] = {0, 0, 0, 1, 0, 2, 0, 3, 2, 1, 3, 1, 4, 2, 4, 3, 5, 3, 6, 1, 7, 1, 8, 1, 9, 3, 10, 3, 12, 1, 13, 1, 14, 3, 17, 1};
	int T;
	triangle_t p[18], q;
	scanf("%d", &T);
	while (T--) {
		for (int i = 0; i < 3; i++) {
			scanf("%lld%lld", p[0].x + i, p[0].y + i);
		}
		for (int i = 0; i < 3; i++) {
			scanf("%lld%lld", q.x + i, q.y + i);
		}
		for (int i = 1; i < 18; i++)
			p[i] = reflect(p[instru[i][0]], instru[i][1] - 1);
		for (int i = 0; i < 18; i++)
			if (check(p[i], q)) {
				puts("yEs");
				goto yEs;
			}
		puts("nO");
		yEs:;
	}
	return 0;
}