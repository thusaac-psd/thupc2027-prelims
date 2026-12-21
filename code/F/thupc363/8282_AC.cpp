#include<bits/stdc++.h>
using namespace std;
#define int long long

int read(){
	int s=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		s=s*10+c-'0';
		c=getchar();
	}
	return s*f;
}
const int N=2e5+5;
const int V=110;

int n;
int a[N];
int Gcd;

pair<int,int> Pos(int val){
	val/=Gcd;
	int x=0,y=0;
	while(val>=1&&val%2==0)val/=2,x++;
	while(val>=1&&val%3==0)val/=3,y++;
	return {x,y};
}

int f[110][110];
vector<int> g[110][110];
struct node{
	int op,x,y,z;
};
vector<node> op;
#define fi first
#define se second

void solve(){
	n=read();
	for(int i=0;i<=100;i++)
		for(int j=0;j<=100;j++)
			f[i][j]=0,g[i][j].clear();
	op.clear();
	int sum=0;
	for(int i=1;i<=n;i++){
		a[i]=read();
		sum+=a[i];
	}
	int tmp=sum,tx=0,ty=0;
	while(tmp>=1&&tmp%2==0)tmp/=2,tx++;
	while(tmp>=1&&tmp%3==0)tmp/=3,ty++;
//	return;
	Gcd=tmp;
	for(int i=1;i<=n;i++){
		if(a[i]%Gcd!=0){
			puts("NO");
			return; 
		}
		auto tmp=Pos(a[i]);
		g[tmp.se][tmp.fi].push_back(i);
	}
//	return;
//	printf("%lld %lld\n",tx,ty);
	for(int i=0;i<ty;i++){
		tmp=0;
		for(int j=tx;j>=1;j--){
			f[i][j]=tmp;
			tmp<<=1;
			tmp-=g[i][j].size();
			if(tmp<0)
				tmp%=3,tmp+=3,tmp%=3;
		}
		f[i][0]=tmp;
//		printf("A %lld : ",i);
//		for(int j=0;j<=tx;j++){
//			printf("%lld ",f[i][j]);
//		}puts("");
//		printf("B %lld : ",i);
//		for(int j=0;j<=tx;j++){
//			printf("%lld ",g[i][j].size());
//		}puts("");
		for(int j=0;j<tx;j++){
			if((int)g[i][j].size()<2*f[i][j]){
				puts("NO");
				return;
			}
			sort(g[i][j].begin(),g[i][j].end());
			for(int t=1;t<=f[i][j];t++){
				int y=g[i][j].back();g[i][j].pop_back();
				int x=g[i][j].back();g[i][j].pop_back();
				g[i][j+1].push_back(x);
				node v;
				v.op=2,v.x=x,v.y=y;
				op.push_back(v);
			}
		}
		for(int j=0;j<=tx;j++){
			if(g[i][j].size()%3!=0){
				puts("NO");return;
			}
			sort(g[i][j].begin(),g[i][j].end());
			while(g[i][j].size()>=3){
				int z=g[i][j].back();g[i][j].pop_back();
				int y=g[i][j].back();g[i][j].pop_back();
				int x=g[i][j].back();g[i][j].pop_back();
				g[i+1][j].push_back(x);
				node v;
				v.op=3,v.x=x,v.y=y,v.z=z;
				op.push_back(v);
			}
		}
	}
	int i=ty;
//	printf("%lld %lld\n",g[i][0].size(),g[i][1].size());
	for(int j=0;j<tx;j++){
		if(g[i][j].size()%2==1){
			puts("NO");return;
		}
		sort(g[i][j].begin(),g[i][j].end());
		while(g[i][j].size()>=2){
			int y=g[i][j].back();g[i][j].pop_back();
			int x=g[i][j].back();g[i][j].pop_back();
			g[i][j+1].push_back(x);
			node v;
			v.op=2,v.x=x,v.y=y;
			op.push_back(v);
		}	
	}
	if(g[ty][tx].size()!=1){
		puts("NO");return;
	}
	puts("YES");
	printf("%lld\n",(int)op.size());
	for(auto t:op){
		printf("%lld ",t.op);
		if(t.op==2){
			printf("%lld %lld\n",t.x,t.y);
		}else{
			printf("%lld %lld %lld\n",t.x,t.y,t.z);
		}
	}
}

signed main(){
	int T=read();
	while(T--){
		solve();
	}
	
	return 0;
}

/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6

1
8
1 1 1 2 2 2 3 6

*/