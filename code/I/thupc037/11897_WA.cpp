#include <bits/stdc++.h>
#define y1 fgvenhejk
#define y2 jcdhnkjfchnjke
const int dir[6][4] = {1, 0, 0, 1, 
0, -1, -1, 0, 
-1, 1, 0, 1,
 1, 0, 1, -1,
  -1, 1, -1, 0, 
  0, -1, 1, -1};
int T, x1, x2, x3, y1, y2, y3, u1, u2, u3, v1, v2, v3;
long long a1, b1, a2, b2;
bool flag;
struct Vec{
	long long x, y;
	Vec operator + (Vec a) const{
		return {x + a.x, y + a.y};
	}
	Vec operator - (Vec a) const{
		return {x - a.x, y - a.y};
	}
	Vec operator * (int a) const{
		return {x * a, y * a};
	}
	bool operator == (Vec a) const{
		return x == a.x && y == a.y;
	}
} a, b, u, v;
long long cross(Vec a, Vec b){
	return a.x * b.y - a.y * b.x;
}
int main(){
	scanf("%d", &T);
	while(T--){
		scanf("%d%d%d%d%d%d", &x1, &y1, &x2, &y2, &x3, &y3);
		scanf("%d%d%d%d%d%d", &u1, &v1, &u2, &v2, &u3, &v3);
		a = {x2 - x1, y2 - y1}; b = {x3 - x1, y3 - y1};
		u = {u2 - u1, v2 - v1}; v = {u3 - u1, v3 - v1};
		flag = 1;
		for(int i = 0;i < 6;i++){
			if(u == a * dir[i][0] + b * dir[i][1] && v == a * dir[i][2] + b * dir[i][3]){
				//printf("%d\n", i);
				int x1n = x1, y1n = y1;
				if(i == 1 || i == 4 || i == 5) x1n+=(a.x + b.x), y1n+=(a.y + b.y);
				Vec d = {u1 - x1n, v1 - y1n};
				//printf("%lld %lld\n%lld %lld\n%lld %lld\n", x1, y1, a.x, a.y, b.x, b.y);
				long long tmp = cross(d, u), temp = cross(d, v), base = cross(u, v);
				//printf("%lld %lld %lld\n", tmp, temp, base);
				if(tmp % base || temp % base) continue;
				if(((tmp + temp) / base) & 1) continue;
				printf("Yes\n");
				flag = 0;
				continue;
			}
		}
		if(flag) printf("No\n");
	}
	return 0;
}

/*
a, b 0
-b, -a 1
-a, a+b 0 
a+b, -b 0 
-a-b, a 1
b,-a-b 1*/