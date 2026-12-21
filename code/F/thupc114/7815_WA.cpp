#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
typedef long long ll;
ll read(){
	ll x=0;char p=getchar();
	while(!isdigit(p))p=getchar();
	while(isdigit(p))x=x*10+p-'0',p=getchar();
	return x;
}
struct opt{int d,x[3];}O[N];
int m;
inline void Opt(int *x){O[++m]=opt{x[0]?3:2,{x[0],x[1],x[2]}};}
int T,n,b2,b3;ll a[N],sum;
vector<int> q[60][40];
bool solve(){
	int t2,t3,sz;
	for(int i=1;i<=n;i++){
		if(a[i]%sum)return 0;
		a[i]/=sum,t2=t3=0;
		while(!(a[i]%2))a[i]/=2,t2++;
		while(!(a[i]%3))a[i]/=3,t3++;
		q[t2][t3].push_back(i);
	}
	t2=0;bool f,fg;int x[3];
	while(q[b2][b3].empty()){
		f=t2==b2,fg=0;
		for(t3=b3;t3>=0;t3--){
			sz=q[t2][t3].size();
			if(sz==1)f=1;
			else{
				if(sz>=3&&f){
					for(int i=0;i<3;i++)x[i]=q[t2][t3].back(),q[t2][t3].pop_back();
					sort(x,x+3),Opt(x);q[t2][t3+1].push_back(x[0]);
					fg=1;break;
				}
				if(sz==2&&!f){
					for(int i=0;i<2;i++)x[i]=q[t2][t3].back(),q[t2][t3].pop_back();
					x[2]=0,sort(x,x+3),Opt(x);q[t2+1][t3].push_back(x[1]);
					fg=1;break;
				}
			}
		}
		if(fg)continue;
		if(f)return 0;
		else t2++;
	}
	return 1;
}
int main(){
	T=read();
	for(;T--;){
		n=read();sum=m=0;
		for(int i=1;i<=n;i++)a[i]=read(),sum+=a[i];
		b2=0;while(!(sum%2))sum/=2,b2++;
		b3=0;while(!(sum%3))sum/=3,b3++;
		for(int i=0;i<=b2;i++)for(int j=0;j<=b3;j++)q[i][j].clear();
		if(solve()){
			printf("Yes\n%d\n",m);
			for(int i=1;i<=m;i++){
				if(O[i].d==2)printf("2 %d %d\n",O[i].x[1],O[i].x[2]);
				else printf("3 %d %d %d\n",O[i].x[0],O[i].x[1],O[i].x[2]);
			}
		}else printf("No\n");
	}
	return 0;
}