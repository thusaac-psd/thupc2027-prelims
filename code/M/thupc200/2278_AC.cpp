#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define mkp make_pair
#define pub push_back
#define Cl(x)memset(x,0,sizeof(x))
#define all(x)x.begin(),x.end()
const int DC=0;
const ll mod=1e9+7;
const int N=500005;
ll gcd(ll a,ll b){return b?gcd(b,a%b):a;}
ll qpow(ll a,ll b){ll s=1;for(;b;b>>=1,a=a*a%mod)if(b&1)s=s*a%mod;return s;}
mt19937 rng(114514);
int rd(int l,int r){return rng()%(r-l+1)+l;}



void INIT(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void SOLVE(int ct){
	cout<<"Mirror\n";
}
int main(){
	// freopen(".in","r",stdin);
	// freopen(".out","w",stdout);
	INIT();
	int T;DC?cin>>T,1:T=1;
	for(int _c=1;_c<=T;_c++)SOLVE(_c);
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
	return 0;
}

