#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef double db;
typedef unsigned long long ull; 
const int N=1e6+5,mod=998244353;

int T,ex[5],ey[5],sx[5],sy[5];

inline void exgcd(ll a,ll b,ll &x,ll &y){
	if(!b){
		x=1,y=0;
		return;
	}
	ll xx,yy;
	exgcd(b,a%b,xx,yy);
	x=yy,y=xx-(a/b)*yy;
}

inline bool check(int a,int b,int c,int x,int y,int z,ll op){
//	puts("solve : ");
//	printf("%d %d %d\n%d %d %d\n",a,b,c,x,y,z);
	//找到 ans1, ans2 满足 a*ans1+b*ans2 = c && x*ans1 + y*ans2 = z
	ll on=1LL*x*c-1LL*a*z,down=1LL*x*b-1LL*a*y;
//	if(!on&&!down){
//		return true;
//	}
	if(!down){
		return false;
	}
	if(on%down!=0){
		return false;
	}
	ll ans2=on/down;
//	printf("%lld\n",ans2);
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
//		printf("ans : %lld %lld %lld\n",ans1,ans2,ans3);
		if(((ans3-ans2)%3+3)%3==op)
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
//	printf("ans : %lld %lld %lld\n",ans1,ans2,ans3);
	if(((ans3-ans2)%3+3)%3==op)
		return true;
//	printf("answer is : %lld %lld\n",ans1,ans2,1LL-ans1-ans2);
	return false; 
}

inline void solve(){
	for(int i=1;i<=3;i++) scanf("%d%d",&ex[i],&ey[i]);
	for(int i=1;i<=3;i++) scanf("%d%d",&sx[i],&sy[i]);
	//大胆猜测，所有系数和 = 1 的东西都能被凑出来。
	int a=ex[1]-ex[3],b=ex[2]-ex[3],c=sx[1]-ex[3];
	int x=ey[1]-ey[3],y=ey[2]-ey[3],z=sy[1]-ey[3];
	if(!check(a,b,c,x,y,z,0)){
		puts("No");
		return;
	}
	c=sx[2]-ex[3],z=sy[2]-ey[3];
	if(!check(a,b,c,x,y,z,2)){
		puts("No");
		return;
	}
	c=sx[3]-ex[3],z=sy[3]-ey[3];
	if(!check(a,b,c,x,y,z,1)){
		puts("No");
		return;
	}
	puts("Yes");
}

int main(){
	scanf("%d",&T);
	while(T--){
		solve();
	}
}