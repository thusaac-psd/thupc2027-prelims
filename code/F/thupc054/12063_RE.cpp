#include <bits/stdc++.h>
#define int long long
#define FAST ios::sync_with_stdio(false);cin.tie(0);cout.tie(0)
using namespace std;
/*
by qqqaaazzz

Let's look for a sparkling daydream...

1
8
2 2 3 1 1 1 1 1


*/

int n;
int a[500010];
int cnt[70][50];
int sum[70][50];
int s[70][50],G[70][50];//表示什么东西 
int id[70][70];

pair<int,int>Z(int d){
	int x=0,y=0;
	while(d%2==0)++x,d/=2;
	while(d%3==0)++y,d/=3;
	if(d!=1)return {-1,-1};
	else return {x,y};
}
void flash(){
	for(int i=60;i>=0;i--){
		for(int j=40;j>=0;j--){
			s[i][j]=s[i+1][j]+s[i][j+1]-s[i+1][j+1]+(sum[i][j]-cnt[i][j]);
			//if(cnt[i][j])G[i][j]=cnt[i][j]-s[i][j];
		}
	}
}
int q1(int x,int y){
	int ans=1e18;
	for(int i=0;i<=y;i++)if(cnt[x][i])ans=min(ans,s[x][i]);
	return ans;
}
int q2(int x,int y){
	int ans=1e18;
	for(int i=0;i<=x;i++)if(cnt[i][y])ans=min(ans,s[i][y]);
	return ans;
}
/*
1
8
2 2 3 1 1 1 1 1
gg
6 1 1 1 1 1 1


*/
void divide(){
	for(int i=0;i<=60;i++){
		for(int j=0;j<=40;j++){
			if(id[i][j])cout<<s[i][j]<<" ";
		}
		cout<<"\n";
	}
	for(int i=0;i<=60;i++){
		for(int j=0;j<=40;j++){
			if(id[i][j]&&sum[i][j]){
				//分裂？
				//sum[i][j]-=id[i][j],sum[i-1][j]+=id[i][j]
				//
				if(i&&q1(i,j)-id[i][j]>=0){
					sum[i][j]-=id[i][j],sum[i-1][j]+=id[i][j];
					cout<<id[i][j]<<"/2\n";
					return;
				}
				if(j&&q2(i,j)-id[i][j]>=0){
					sum[i][j]-=id[i][j],sum[i][j-1]+=id[i][j];
					cout<<id[i][j]<<"/3\n";
					return;
				}
			}
		}
	}
}

void solve(){
	cin>>n;
	int g=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		g=__gcd(g,a[i]);
	}
	for(int i=1;i<=n;i++)a[i]/=g;
	memset(cnt,0,sizeof(cnt));
	memset(sum,0,sizeof(sum));
	
	int ans=0;
	for(int i=1;i<=n;i++){
		pair<int,int>E=Z(a[i]);
		if(E.first==-1){
			cout<<"No\n";
			return;
		}
		ans+=a[i];
		cnt[E.first][E.second]+=a[i];
	}
	pair<int,int>M=Z(ans);
	if(M.first==-1){
		cout<<"No\n";
		return;
	}
	sum[M.first][M.second]+=ans;
	
//	for(int i=0;i<=60;i++){
//		for(int j=0;j<=40;j++){
//			cnt[i][j]=(i?cnt[i-1][j]:0)+(j?cnt[i][j-1]:0)-(i&&j?cnt[i-1][j-1]:0)+cnt[i][j];
//		}
////		cout<<"\n";
//	}
	for(int i=1;i<=n-1;i++){
		//尝试分裂
		flash();
		divide();
	}
}

signed main()
{
	int n=1000000000000000000;
	int cnt=0;
	for(int i=1;i<=n;i*=2){
		for(int j=1;i*j<=n;j*=3){
			pair<int,int>E=Z(i*j);
			id[E.first][E.second]=i*j;
		}
	}
//	cout<<cnt<<"\n";
	int t;
	cin>>t;
	while(t--)solve();
	return 0;
}

