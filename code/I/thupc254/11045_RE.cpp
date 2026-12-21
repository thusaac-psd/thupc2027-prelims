#include<bits/stdc++.h>
#define siz(_) ((int)_.size())
#define pb emplace_back
#define mk make_pair
#define int __int128
#define Pii pair<int,int>
#define fi first
#define se second
using namespace std;
typedef long long ll;
inline ll read(){
	ll x=0;int f=1;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
	while(isdigit(ch)){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}
	return x*f;
}
const int N=5;
int n=3;
bool qwq=1;
Pii a[N],b[N],B[N],c[N],v1,v2;
inline Pii get_p(int x,int y){
	int k1=(v2.fi*y-v2.se*x)/(v1.se*v2.fi-v1.fi*v2.se);
	int k2=(v1.fi*y-v1.se*x)/(v2.se*v1.fi-v2.fi*v1.se);
	if(k1*v1.fi+k2*v2.fi==x&&k1*v1.se+k2*v2.se==y) return mk(k1,k2);
	else qwq=0;
	return mk(0,0);
}
inline bool chk(){
	if(c[0]==c[1]&&c[1]==c[2]){
		if(((c[0].fi+c[0].se)%3+3)%3==0){
			if(!qwq) return 0;
			else return 1;
		}else{
			return 0;
		}
	}
	return 0;
}
void Main(){
	qwq=1;
	for(int i=0;i<3;i++){
		a[i].fi=read();a[i].se=read();
	}
	v1=mk(a[2].fi-a[1].fi,a[2].se-a[1].se);
	v2=mk(a[3].fi-a[2].fi,a[3].se-a[2].se);
	for(int i=0;i<3;i++){
		B[i].fi=read();B[i].se=read();
		b[i].fi=a[i].fi-B[i].fi;b[i].se=a[i].se-B[i].se;
		c[i]=get_p(b[i].fi,b[i].se);
	}
	if(chk()){
		puts("Yes");
		return;
	}
	for(int W=0;W<3;W++){
		a[W]=mk(a[(W+1)%3].fi+a[(W+2)%3].fi-a[W].fi,a[(W+1)%3].se+a[(W+2)%3].se-a[W].se);
		qwq=1;
		v1=mk(a[2].fi-a[1].fi,a[2].se-a[1].se);
		v2=mk(a[3].fi-a[2].fi,a[3].se-a[2].se);
		for(int i=0;i<3;i++){
			b[i].fi=a[i].fi-B[i].fi;b[i].se=a[i].se-B[i].se;
			c[i]=get_p(b[i].fi,b[i].se);
		}
		if(chk()){
			puts("Yes");
			return;
		}
		a[W]=mk(a[(W+1)%3].fi+a[(W+2)%3].fi-a[W].fi,a[(W+1)%3].se+a[(W+2)%3].se-a[W].se);
	}
	puts("No");
	return;
}
signed main(){
	int T=read();
	while(T--) Main();
	return 0;
}