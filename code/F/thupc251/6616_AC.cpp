#include<bits/stdc++.h>
using namespace std;
#define MAXN 200005
int n;
long long a[MAXN];
int tot[64][64];
vector<int>tmp[64][64];
struct op{
	int d,i,j,k;
};
vector<op>ans;
void work3(int i,int j){
				tot[i][j]-=3;
				int a,b,c;
				a=tmp[i][j].back();tmp[i][j].pop_back();
				b=tmp[i][j].back();tmp[i][j].pop_back();
				c=tmp[i][j].back();tmp[i][j].pop_back();
				if(a>b)swap(a,b);
				if(a>c)swap(a,c);
				if(b>c)swap(b,c);
				ans.emplace_back(op{3,a,b,c});
				tmp[i][j+1].emplace_back(a);
				++tot[i][j+1];
};
void f(int i,int j,long long need){
	if(tot[i][j]<need){
		f(i,j-1,(need-tot[i][j])*3);
	}
	while(need){
		need-=3;
		work3(i,j);
	}
};
void solve(){
	cin>>n;
	long long gd=0;
	for(int i=1;i<=n;++i){
		cin>>a[i];
		gd=__gcd(gd,a[i]);
	}
	long long sum=0;
	for(int i=1;i<=n;++i){
		a[i]/=gd;
		auto x=a[i];
		while(!(x&1))x>>=1;
		while(x>1){
			if(x%3){
				cout<<"No\n";
				return;
			}
			x/=3;
		}
		sum+=a[i];
	}
	{
		auto x=sum;
		while(!(x&1))x>>=1;
		while(x>1){
			if(x%3){
				cout<<"No\n";
				return;
			}
			x/=3;
		}
	}
	for(int i=1;i<=n;++i){
		if(sum%a[i]){
			cout<<"No\n";
			return;
		}
	}
	int c2=0,c3=0;
	{
		auto x=sum;
		while(!(x&1)){
			x>>=1;
			++c2;
		}
		while(x>1){
			++c3;
			x/=3;
		}
	}
	for(int i=0;i<=c2;++i){
		for(int j=0;j<=c3;++j){
			tot[i][j]=0;
			tmp[i][j].clear();
		}
	}
	for(int i=1;i<=n;++i){
		auto x=a[i];
		int tc2=0,tc3=0;
		while(!(x&1)){
			x>>=1;
			++tc2;
		}
		while(x>1){
			++tc3;
			x/=3;
		}
		++tot[tc2][tc3];
		tmp[tc2][tc3].emplace_back(i);
	}
	ans.clear();
	for(int i=0;i<c2;++i){
		for(int j=0;j<=c3;++j){
			if(tot[i][j]&1){
				if(j==c3){
					cout<<"No\n";
					return;
				}
				if(tot[i][j]==1){
					long long need=2;
					for(int k=j-1;k>=0;--k){
						need*=3;
						need-=tot[i][k];
						if(need<=0||need>n)break;
					}
					if(need>0){
						cout<<"No\n";
						return;
					}
					f(i,j-1,6);
				}
				work3(i,j);
			}
		}
		for(int j=0;j<=c3;++j){
			while(tot[i][j]){
				tot[i][j]-=2;
				int a,b;
				a=tmp[i][j].back();tmp[i][j].pop_back();
				b=tmp[i][j].back();tmp[i][j].pop_back();
				if(a>b)swap(a,b);
				ans.emplace_back(op{2,a,b,0});
				tmp[i+1][j].emplace_back(a);
				++tot[i+1][j];
			}
		}
	}
	{
		int i=c2;
		for(int j=0;j<c3;++j){
			if(tot[i][j]%3){
				cout<<"No\n";
				return;
			}
			while(tot[i][j])work3(i,j);
		}
	}
	cout<<"Yes\n";
	cout<<ans.size()<<'\n';
	for(auto it:ans){
		cout<<it.d<<' '<<it.i<<' '<<it.j;
		if(it.d==3)cout<<' '<<it.k;
		cout<<'\n';
	}
	ans.clear();
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;cin>>t;while(t--)solve();
}
/*
1
8
1 1 1 1 1 1 3 9

*/