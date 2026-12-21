#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+5;
ll a[N];int n;
struct node{
	int c2,c3,id;
}b[N];
ll mp[65][65];
void solve(){
	cin>>n;
	for(int i=1;i<=n;++i)
		scanf("%lld",&a[i]);
	ll g=0;
	for(int i=1;i<=n;++i)
		g=__gcd(g,a[i]);
	for(int i=1;i<=n;++i)
		a[i]/=g;
	for(int i=1;i<=n;++i){
		ll x=a[i];
		int cc2=0,cc3=0;
		while(x%2==0)x/=2,cc2++;
		while(x%3==0)x/=3,cc3++;
		if(x!=1){
			puts("No");
			return;
		}
		b[i]={cc2,cc3,i};
	}
	ll sum=0;
	for(int i=1;i<=n;++i)
		sum+=a[i];
	ll x=sum;
	int c2=0,c3=0;
	while(x%2==0)x/=2,c2++;
	while(x%3==0)x/=3,c3++;
	if(x!=1){
		puts("No");
		return;
	}
	for(int i=0;i<=c2;i++)
		for(int j=0;j<=c3;j++)
			mp[i][j]=0;
	for(int i=1;i<=n;++i){
		auto [cc2,cc3,id]=b[i];
		mp[cc2][cc3]--;
	}
	mp[c2][c3]++;
	for(int i=c2;i>=0;i--){
		for(int j=0;j<=c3;j++)while(mp[i][j]<0){
			int k=j+1;
			while(k<=c3&&mp[i][k]<=0)k++;
			if(k>c3){
				printf("No%d %d %d %d\n",i,j,mp[i][j],mp[1][1]);
				return;
			}
			for(;k>j;k--){
				mp[i][k]--;mp[i][k-1]+=2;
			}
		}
		if(!i)break;
		for(int j=0;j<=c3;j++)if(mp[i][j]){
			mp[i-1][j]+=mp[i][j]*3;
			mp[i][j]=0;
		}
	}
	printf("Yes\n");
}
int main(){
	int T=1;cin>>T;
	while(T--)solve();	
}