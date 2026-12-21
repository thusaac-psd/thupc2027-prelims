#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+5,M=75,K=50; 
struct Node{
	int x,y,k;
}p[N];
int T,n,m;
ll a[N],s[M][K];
priority_queue<int>t[M][K];
int main(){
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
//		for(int i=1;i<=n;++i)a[i]=1;
		for(int i=1;i<=n;++i){
			ll v=a[i];
			int c=0,d=0;
			while(v%2==0)c++,v/=2;
			while(v%3==0)d++,v/=3;
			if(now&&now!=v){
				puts("No"),flag=1;
				break;
			}
			now=v,s[c][d]++,t[c][d].push(i),mc=max(mc,c),md=max(md,d);
		}
		if(flag)continue;
		for(int i=0;i<mc;++i){
			for(int j=md;j;--j){
				if(s[i][j]&1){
					ll nd=3;
					bool fg=0;
					for(int k=j-1;k>=0;--k){
						if(s[i][k]>=nd){
							s[i][k]-=nd,s[i][k+1]+=nd/3,fg=1;
							for(int l=0;l<nd/3;++l)p[++m]=Node{i,k,3};
							for(int l=k+1;l<j;++l){
								for(int u=0;u<s[i][l]/3;++u)p[++m]=Node{i,l,3};
								s[i][l+1]+=s[i][l]/3,s[i][l]=0;
							}
							break;
						}
						nd-=s[i][k],nd*=3;
					}
					if(!fg){
//						cout<<"     "<<i<<' '<<j<<endl; 
						puts("No"),flag=1;
						break;
					}
				}
			}
			if(flag)break;
			if(s[i][0]&1){
//				cout<<"     "<<s[i][0]<<endl;
				puts("No"),flag=1;
				break;
			}
			for(int j=0;j<=md;++j){
				for(int k=0;k<s[i][j]/2;++k)p[++m]=Node{i,j,2};
				s[i+1][j]+=s[i][j]/2;
			} 
		}
		if(!flag)
			for(int i=0;i<md;++i){
				if(s[mc][i]%3){
					puts("No"),flag=1;
					break;
				}
				for(int j=0;j<s[mc][i]/3;++j)p[++m]=Node{mc,i,3};
				s[mc][i+1]+=s[mc][i]/3,s[mc][i]%=3;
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
		if(s[mc][md]>1){
			puts("No");
			continue;
		}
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