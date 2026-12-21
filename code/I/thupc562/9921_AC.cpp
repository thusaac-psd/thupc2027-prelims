#include <bits/stdc++.h>
using namespace std;

#define int long long
typedef long long ll;
typedef double db;
typedef unsigned long long ull; 
const int N=1e6+5,mod=998244353;
int T,ex[5],ey[5],sx[5],sy[5];
int t[5],g[5];
array<int,3> cur,id[5];

inline bool check(int a1,int b1,int c1,int a2,int b2,int c2,ll op){
	int P=a1*b2-a2*b1;
	if(P==0){
		return false;
	}
	int on1=c1*b2-c2*b1,on2=a1*c2-a2*c1;
	if(on1%P!=0||on2%P!=0)
		return false;
	int ans1=on1/P,ans2=on2/P,ans3=1LL-ans1-ans2;
	cur[0]=ans1,cur[1]=ans2,cur[2]=ans3;
//	printf("%lld %lld %lld\n%lld %lld %lld\n%lld %lld %lld\n",a1,b1,c1,a2,b2,c2,ans1,ans2,ans3);
	if(((ans3-ans2)%3+3)%3==op&&__gcd(abs(ans1),__gcd(abs(ans2),abs(ans3)))==1LL)
		return true;
	return false;
}

inline void solve(){
	for(int i=1;i<=3;i++) cin>>ex[i]>>ey[i];
	for(int i=1;i<=3;i++) cin>>sx[i]>>sy[i];
	int a=ex[1]-ex[3],b=ex[2]-ex[3],c=sx[1]-ex[3];
	int x=ey[1]-ey[3],y=ey[2]-ey[3],z=sy[1]-ey[3];
	if(!check(a,b,c,x,y,z,0)){
		puts("No");
		return;
	}
	id[1]=cur;
	c=sx[2]-ex[3],z=sy[2]-ey[3];
	if(!check(a,b,c,x,y,z,2)){
		puts("No");
		return;
	}
	id[2]=cur;
	c=sx[3]-ex[3],z=sy[3]-ey[3];
	if(!check(a,b,c,x,y,z,1)){
		puts("No");
		return;
	}
	id[3]=cur;
	for(int i=0;i<3;i++){
		if(max({id[1][i],id[2][i],id[3][i]})-min({id[1][i],id[2][i],id[3][i]})!=1LL){
			puts("No");
			return;
		}		
	}
	puts("Yes");
}

signed main(){
	cin>>T;
	while(T--){
		solve();
	}
}