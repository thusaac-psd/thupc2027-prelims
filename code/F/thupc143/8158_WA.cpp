#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+5,M=65,K=40; 
struct Node{
	int x,y,k;
}p[N];
int T,n,m;
ll a[N],s[M][K],pw2[M],pw3[K];
priority_queue<int>t[M][K];
int main(){
	pw2[0]=pw3[0]=1;
	for(int i=1;i<M;++i)pw2[i]=pw2[i-1]*2;
	for(int i=1;i<K;++i)pw3[i]=pw3[i-1]*3;
	scanf("%d",&T);
	while(T--){
		m=0;
		for(int i=0;i<M;++i)
			for(int j=0;j<K;++j){
				s[i][j]=0;
				while(!t[i][j].empty())t[i][j].pop();
			}
		scanf("%d",&n);
		ll now=0;
		int mc=0,md=0; 
		bool flag=0;
		for(int i=1;i<=n;++i)scanf("%lld",&a[i]);
		for(int i=1;i<=n;++i){
			ll v=a[i];
			int c=0,d=0;
			while(v%2==0)c++,v/=2;
			while(v%3==0)d++,v/=3;
			if(now&&now!=v){
				puts("No"),flag=1;
				break;
			}
			s[c][d]++,t[c][d].push(i),mc=max(mc,c),md=max(md,d);
		}
		if(flag)continue;
		for(int i=0;i<=mc;++i){
			for(int j=0;j<md;++j){
				for(int k=0;k<s[i][j]/3;++k)p[++m]=Node{i,j,3};
				s[i][j+1]+=s[i][j]/3,s[i][j]%=3;
			}
			if(i<mc)
				for(int j=0;j<=md;++j){
					if(s[i][j]&1){
						puts("No"),flag=1;
						break;
					}
					if(s[i][j]==2)s[i+1][j]++,p[++m]=Node{i,j,2};
				}
			if(flag)break;
		}
		if(flag)continue;
		while(s[mc][md]%2==0){
			for(int i=0;i<s[mc][md]/2;++i)p[++m]=Node{mc,md,2};
			s[mc+1][md]=s[mc][md]/2,mc++;
		}
		while(s[mc][md]%3==0){
			for(int i=0;i<s[mc][md]/3;++i)p[++m]=Node{mc,md,3};
			s[mc][md+1]=s[mc][md]/3,md++;
		}
		if(s[mc][md]>1)flag=1,puts("No");
		if(flag)continue;
		puts("Yes");
		printf("%d\n",m);
		for(int i=1;i<=m;++i){
			int c=p[i].x,d=p[i].y;
			if(p[i].k==2){
				int y=t[c][d].top(),x;
				t[c][d].pop(),x=t[c][d].top(),t[c][d].pop();
				printf("2 %d %d\n",x,y),t[c+1][d].push(x);
			}else{
				int z=t[c][d].top(),x,y;
				t[c][d].pop(),y=t[c][d].top(),t[c][d].pop(),x=t[c][d].top(),t[c][d].pop();
				printf("3 %d %d %d\n",x,y,z),t[c][d+1].push(x);
			}
		}
	}
	return 0;
} 