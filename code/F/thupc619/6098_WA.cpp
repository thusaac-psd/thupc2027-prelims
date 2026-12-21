#include <bits/stdc++.h>
using namespace std;

const int maxn=4e6+10;
typedef long long ll;
typedef __int128 lll;
ll a[maxn],S;
int n;
pair<int,int> cut(ll x){
	int a=0,b=0;
	while(x%2==0)++a,x/=2;
	while(x%3==0)++b,x/=3;
	if(x!=1)return {-1,-1};
	return {a,b};
}
pair<int,int> h[maxn];
pair<int,int> z;
vector<int> f[64][64];
struct node{
	int md,x,y,z;
};
vector<node> ans;
int main(){
	int T;
	scanf("%d",&T);
	while(T--){
		for(int i=0;i<64;++i){
			for(int j=0;j<64;++j){
				f[i][j].clear();
			}
		}
		ans.clear();
		scanf("%d",&n);
		S=0;
		for(int i=1;i<=n;++i){
			scanf("%lld",&a[i]);
		}
		ll g=a[1];
		bool flag=0;
		for(int i=2;i<=n;++i)g=__gcd(a[i],g);
		for(int i=1;i<=n;++i){
			a[i]/=g;
			S+=a[i];
			h[i]=cut(a[i]);
			if(h[i].first<0){
				flag=1;
				break;
			}
		}
		if(flag){
//			printf("No\n");
			continue; 
		}
		z=cut(S);
		if(z.first<0){
//			printf("No\n");
			continue; 
		}
//		for(int i=1;i<=n;++i){
//			printf("%d %d\n",h[i].first,h[i].second);
//		}
//		printf("\n%d %d\n\n",z.first,z.second);
		for(int i=1;i<=n;++i){
			f[h[i].first][h[i].second].push_back(i);
			if(h[i].first>z.first||h[i].second>z.second){
				flag=1;
				break;
			}
		}
		if(flag){
			printf("No\n");
			continue; 
		}
//		printf("-\n");
		for(int i=0;i<z.second;++i){
			lll y[64];
			for(int j=0;j<64;++j)y[j]=0;
//			for(int j=0;j<=z.first;++j){
//				printf("%d ",(int)f[j][i].size());
//			}
//			printf("\n");
			for(int j=z.first;j>=0;--j){
				lll h=y[j+1];
				lll u=f[j+1][i].size();
				if(u>=h){
					lll d=(-(u-h)%3+3)%3;
					y[j]=d*2;
				}
				else{
					y[j]=(h-u)*2;
				}
			}
//			for(int i=0;i<64;++i)printf("%lld ",(ll)y[i]);
//			printf("\n");
			if(f[0][i].size()<y[0]||(f[0][i].size()-y[0])%3!=0){
				flag=1;
				break;
			}
			
			for(int j=0;j<=z.first;++j){
				while(y[j]){
					y[j]-=2;
					int u=*f[j][i].rbegin();
					f[j][i].pop_back();
					
					int v=*f[j][i].rbegin();
					f[j][i].pop_back();
					if(u>v)swap(u,v);
					ans.push_back({2,u,v,0});
					f[j+1][i].push_back(u);
				}
				while(f[j][i].size()){
					int u=*f[j][i].rbegin();
					f[j][i].pop_back();					
					int v=*f[j][i].rbegin();
					f[j][i].pop_back();
					int r=*f[j][i].rbegin();
					f[j][i].pop_back();
					if(r<v)swap(r,v);
					if(u>v)swap(u,v);
					if(v>r)swap(v,r);
					ans.push_back({3,u,v,r});
					f[j][i+1].push_back(u);
				}
			}
		}
		if(flag){
			printf("No\n");
			continue;
		}
//		printf("+\n");
		int H=z.second;
		for(int i=0;i<z.first;++i){
			while(f[i][H].size()){
				int u=*f[i][H].rbegin();
				f[i][H].pop_back();
					
				int v=*f[i][H].rbegin();
				f[i][H].pop_back();
				if(u>v)swap(u,v);
				ans.push_back({2,u,v,0});
				f[i+1][H].push_back(u);
			}
		}
		printf("Yes\n");
		printf("%d\n",(int)ans.size());
		for(node g:ans){
			if(g.md==2){
				printf("%d %d %d\n",2,g.x,g.y);
			}
			else{
				printf("%d %d %d %d\n",3,g.x,g.y,g.z);
			}
		}
	}
}