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

inline bool check(int a,int b,int c,int x,int y,int z,ll op){
	//找到 ans1, ans2 满足 a*ans1+b*ans2 = c && x*ans1 + y*ans2 = z
	ll on=1LL*x*c-1LL*a*z,down=1LL*x*b-1LL*a*y;
	if(!on&&!donw){
		return true;
	}
	if(!down){
		return false;
	}
	if(on%down!=0){
		return false;
	}
	ll ans2=on/down;
	ll on1=1LL*c-1LL*b*ans2,down1=1LL*a;
	if(!on1&&!down1){
		on1=1LL*z-1LL*y*ans2,down1=1LL*x;
		if(!on1&&!down1){
			return true;
		}
		if(!down1){
			return false;
		}
		if(on1%down1!=0){
			return false;
		}
		ll ans1=on1/down1;
		ll ans3=1LL-ans1-ans2;
		cur[0]=ans1,cur[1]=ans2,cur[2]=ans3;
//		printf("ans is : %lld %lld %lld\n",ans1,ans2,ans3);
		if(((ans3-ans2)%3+3)%3==op&&__gcd(abs(ans1),__gcd(abs(ans2),abs(ans3)))==1LL)
			return true;
		return false;
	}
	if(!down1){
		return false;
	}
	if(on1%down1!=0){
		return false;
	}
	ll ans1=on1/down1;
	ll ans3=1LL-ans1-ans2;
	cur[0]=ans1,cur[1]=ans2,cur[3]=ans3;
//	printf("ans is : %lld %lld %lld\n",ans1,ans2,ans3);
	if(((ans3-ans2)%3+3)%3==op&&__gcd(abs(ans1),__gcd(abs(ans2),abs(ans3)))==1LL)
		return true;
	return false; 
}

inline ll pw(int x,int y){
	return 1LL*(ex[x]-ex[y])*(ex[x]-ex[y])+1LL*(ey[x]-ey[y])*(ey[x]-ey[y]);
}

inline ll pw1(int x,int y){
	return 1LL*(sx[x]-sx[y])*(sx[x]-sx[y])+1LL*(sy[x]-sy[y])*(sy[x]-sy[y]);
}

inline void solve(){
	for(int i=1;i<=3;i++) cin>>ex[i]>>ey[i];
	for(int i=1;i<=3;i++) cin>>sx[i]>>sy[i];
//	g[1]=pw(1,2),g[2]=pw(2,3),g[3]=pw(1,3);
//	t[1]=pw1(1,2),t[2]=pw1(2,3),t[3]=pw1(1,3);
//	sort(g+1,g+4),sort(t+1,t+4);
//	for(int i=1;i<=3;i++){
//		if(g[i]!=t[i]){
//			puts("No");
//			return;
//		}
//	}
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