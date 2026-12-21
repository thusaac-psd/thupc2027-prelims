#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef long long ll;
inline ll read(){
    ll n=0, f=1;
    char c=getchar();
    if(c=='-') f=-1;
    while(c<'0'||c>'9') {c=getchar(); if(c=='-') f=-1;}
    while(c<='9'&&c>='0') n=(n<<1)+(n<<3)+c-'0',c=getchar();
    return n*f;
}
struct P{
	int x,y;
	P operator + (const P &p) const{
		return (P){x+p.x, y+p.y};
	}
	P operator - () const{
		return (P){-x,-y};
	}
	P operator - (const P &p) const{
		return (P){x-p.x,y-p.y};
	}
	bool operator == (const P &p) const{
		return x==p.x && y==p.y;
	}
};
void solve(){
	P p[3],q[3];
	for(int i=0;i<3;i++) p[i].x=read(),p[i].y=read();
	for(int i=0;i<3;i++) q[i].x=read(),q[i].y=read();
	int qwq=2;
	while(qwq--){
		p[0]=p[1]+p[2]-p[0];
		bool ok=1;
		for(int i=0;i<3;i++) for(int j=i+1;j<3;j++) ok&=(p[i]-p[j])==(q[i]-q[j]);
		if(!ok) continue;
		P v1=p[0]-(p[1]+p[2]-p[0]);
		P v2=p[1]-(p[0]+p[2]-p[1]);
		P z=p[0]-q[0];
		while(v1.x){
			static int Z=0;
			assert(++Z<=6);
			if(v1.x<0) v1=-v1;
			if(v2.x<0) v2=-v2;
			int k=v2.x/v1.x;
			v2=v2-(P){v1.x*k, v1.y*k};
			swap(v1,v2);
		}
		if(v2.x<0) v2=-v2;
		if(!v2.x || (z.x%v2.x)){
			continue;
		}
		int k=z.x/v2.x;
		z=z-(P){v2.x*k, v2.y*k};
		if(v1.y<0) v1=-v1;
		if(!v1.y || (z.y%v1.y)){
			continue;
		}
		puts("YES");
		return;
	}
	puts("NO");
	return;
}
signed main(){
	int T=read();
	while(T--) solve();

	return 0;
}