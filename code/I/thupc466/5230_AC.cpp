#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Point = complex<ll>;
int T;

inline Point read(){
	ll x,y;
	scanf("%lld%lld",&x,&y);
	return Point(x,y);
}

inline void print(Point p){printf("(%lld,%lld)",p.real(),p.imag());}

inline ll dot(Point a,Point b){return (conj(a) * b).real();}
inline ll cross(Point a,Point b){return (conj(a) * b).imag();}

inline bool operator < (Point a,Point b){
	if (a.real() != b.real())return a.real() < b.real();
	return a.imag() < b.imag();
}

inline Point trans(Point e1,Point e2,Point p){
	ll det = cross(e1,e2);
	ll X = cross(p,e2),Y = cross(e1,p);
	if (X % det || Y % det)throw 1;
	X /= det,Y /= det;
	return Point(X,Y);
}

int main(){
	scanf("%d",&T);
	while (T --){
		Point a = read(),b = read(),c = read();
		Point t[3];
		for (int i = 0;i < 3;i ++)t[i] = read(),t[i] -= a;
		b -= a,c -= a;
		try{
			for (int i = 0;i < 3;i ++){
				t[i] = trans(b,c,t[i]);
				// printf("t %d = ",i);
				// print(t[i]);
				// printf("\n");
			}
			int p = -1;
			for (int i = 0;i < 3;i ++){
				if (!dot(t[i] - t[(i + 1) % 3],t[i] - t[(i + 2) % 3])){
					p = i;
					break;
				}
			}
			if (p == -1){
				printf("No\n");
				continue;
			}
			Point &P = t[p],&E = t[(p + 1) % 3],&F = t[(p + 2) % 3];
			if ((E == P - Point(1,0) && F == P - Point(0,1)) || (E == P - Point(0,1) && F == P - Point(1,0)))P = E + F - P;
			else if ((E == P + Point(1,0) && F == P + Point(0,1)) || (E == P + Point(0,1) && F == P + Point(1,0))){}
			else{
				printf("No\n");
				continue;
			}
			int d = (P.real() - P.imag()) % 3;
			if (d < 0)d += 3;
			if (p != d){
				printf("No\n");
				continue;
			}
			int q = (E == P + Point(1,0) ? (p + 1) % 3 : (p + 2) % 3);
			if (q == (p + 1) % 3)printf("Yes\n");
			else printf("No\n");
		}catch (...){printf("No\n");}
	}
	return 0;
}