#include<bits/stdc++.h>
#define ll long long
#define PLL pair<ll,ll>
#define PPLL pair<PLL,ll>
using namespace std;
const int N=1000010,M=63;
inline ll read(){
	ll x=0,y=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') y=-y;
		c=getchar();
	}
	while('0'<=c&&c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*y;
}
void write(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) write(x/10);
	putchar('0'+x%10);
}
ll n;
vector<ll> f[M][M];
vector<PPLL> v;
ll a[N];

ll s2(ll x,ll y){
	ll A=f[x][y].back();f[x][y].pop_back();
	ll B=f[x][y].back();f[x][y].pop_back();
	
	v.emplace_back(make_pair(A,B),0);
	return min(A,B);
}

ll s3(ll x,ll y){
	ll A=f[x][y].back();f[x][y].pop_back();
	ll B=f[x][y].back();f[x][y].pop_back();
	ll C=f[x][y].back();f[x][y].pop_back();
	
	v.emplace_back(make_pair(A,B),C);
	return min(min(A,B),C);
}

void print(){
	puts("Yes");
	write(v.size()),putchar('\n');
	for(int i=0;i<v.size();i++){
		if(v[i].second==0) write(2),putchar(' '),write(v[i].first.first),putchar(' '),write(v[i].first.second),putchar('\n');
		else write(3),putchar(' '),write(v[i].first.first),putchar(' '),write(v[i].first.second),putchar(' '),write(v[i].second),putchar('\n');
	}
}

void solve(){
	n=read();
	for(int i=0;i<=M-2;i++){
		for(int j=0;j<=M-2;j++) f[i][j].clear();
	}
	
	ll Sum=0;
	for(int i=1;i<=n;i++) a[i]=read(),Sum+=a[i];
	for(int i=1;i<=n;i++){
		ll num=Sum/a[i];
		ll A=0,B=0;
		while(num%2==0) A++,num/=2;
		while(num%3==0) B++,num/=3;
		if(num!=1){
			puts("No");
			return ;
		}
		
		f[A][B].push_back(i);
	}
	
	v.clear();
	for(int i=M-2;i>=1;i--){
		for(int j=0;j<=M-2;j++){
			if(f[i][j].size()&1){
				ll num=3,pos=0;
				for(int k=j+1;k<=M-2;k++){
					if(f[i][k].size()>=num){
						while(num){
							ll tmp=s3(i,k);
							f[i][k-1].push_back(tmp);
							num-=3;
						}
						pos=k-1;
						break;
					}
					num=(num-f[i][k].size())*3;
					if(num>n){
						puts("No");
						return ;
					}
				}
				
				for(int k=pos;k>j;k--){
					while(f[i][k].size()){
						ll tmp=s3(i,k);
						f[i][k-1].push_back(tmp);
					}
				}
				j=pos;
			}
		}
		for(int j=0;j<=M-2;j++){
			while(f[i][j].size()){
				ll tmp=s2(i,j);
				f[i-1][j].push_back(tmp);
			}
		}
	}
	
	for(int j=M-2;j>=1;j--){
		while(f[0][j].size()){
			ll tmp=s3(0,j);
			f[0][j-1].push_back(tmp);
		}
	}
	print();
}

int main(){
//	freopen("in.txt","r",stdin);
	ll T=read();
	while(T--) solve();
	return 0;
}
/*
1 1 

1
7
1 1 1 1 3 3 3 9 18
*/