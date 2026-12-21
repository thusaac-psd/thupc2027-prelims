#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=66;
int n;
vector<int> mp[N][N];
#define NO {puts("No");return;}
ll c[N];
struct Opr{
	int x,y,z;
};
vector<Opr> ans;
int opr(int x,int y,int z){
//	printf("Opr:%d %d %d\n",x,y,z);
	ans.push_back({x,y,z});
	if(z==0){
		return min(x,y);
	}
	return min(min(x,y),z);
}
void solve(){
	ll flg=-1;
	scanf("%d",&n);
	for(int i=0;i<N;i++){
		for(int j=0;j<N;j++)mp[i][j].clear();
	}
	ll s=0;
	int mxa=0,mxb=0;
	for(int i=1;i<=n;i++){
		ll x;scanf("%lld",&x);
		s+=x;
		int a=0,b=0;
		while(x%2==0)x>>=1,a++;
		while(x%3==0)x/=3,b++;
		if(flg==-1||flg==x)flg=x;
		else flg=-2;
//		printf("%lld %lld\n",flg,x); 
		mp[a][b].push_back(i);
		mxa=max(mxa,a);
		mxb=max(mxb,b);
	}
	if(flg==-2)NO;
	int a=0,b=0;
	while(s%2==0)s>>=1,a++;
	while(s%3==0)s/=3,b++;
//	printf("%d %d %d %d\n",a,mxa,b,mxb); 
	if(flg!=s)NO;
	if(mxa>a||mxb>b)NO;
	ans.clear();
//	puts("Part1"); 
	for(int i=0;i<a;i++){
		c[b]=0;
		for(int j=b;j>=0;j--){
			int v=mp[i][j].size();
			ll nxt=0;
			if(v<c[j]){
				nxt=(c[j]-v)*3;
			}else if((v-c[j])&1){
				nxt=3;
			}else{
				nxt=0;
			}
			if(nxt>n)NO;
			if(j==0){
				if(nxt)NO;
			}else{
				c[j-1]=nxt;
			}
		}
//		for(int j=0;j<=b;j++){
//			printf("%d %d %lld %d\n",i,j,c[j],(int)mp[i][j].size());
//		} 
		for(int j=0;j<=b;j++){
			for(;c[j];c[j]-=3){
				int x=mp[i][j].back();mp[i][j].pop_back();
				int y=mp[i][j].back();mp[i][j].pop_back();
				int z=mp[i][j].back();mp[i][j].pop_back();
				mp[i][j+1].push_back(opr(x,y,z));
			}
			while(mp[i][j].size()){
				int x=mp[i][j].back();mp[i][j].pop_back();
				int y=mp[i][j].back();mp[i][j].pop_back();
				mp[i+1][j].push_back(opr(x,y,0));
			}
		}
//		printf("Finish:%d\n",i); 
	}
	int i=a;
	for(int j=0;j<b;j++){
		while(mp[i][j].size()){
//			printf("Final:%d %d\n",i,j); 
			if(mp[i][j].size()<3)NO;
			int x=mp[i][j].back();mp[i][j].pop_back();
			int y=mp[i][j].back();mp[i][j].pop_back();
			int z=mp[i][j].back();mp[i][j].pop_back();
			mp[i][j+1].push_back(opr(x,y,z));
		}
	}
	puts("YES");
	printf("%d\n",(int)ans.size()); 
	for(Opr t:ans){
		if(t.z)printf("3 %d %d %d\n",t.x,t.y,t.z);
		else printf("2 %d %d\n",t.x,t.y);
	}
}
signed main(){
	int T;
	scanf("%d",&T);
	for(;T--;)solve();
}
/*
2
3 1 2 3
8
1 1 1 2 2 2 3 6
*/