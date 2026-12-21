#include<iostream>
#define IOS ios::sync_with_stdio(false);cin.tie(nullptr);
#define fin(s) freopen(s,"r",stdin)
#define fout(s) freopen(s,"w",stdout)
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define repe(i,a) for(int i=head[a];i;i=nxt[i])
#define ckmin(a,b) (a=min(a,b))
#define ckmax(a,b) (a=max(a,b))
#define ckadd(a,b) ((a+=b)%=MOD)
#define cksub(a,b) ((a+=MOD-(b))%=MOD)
#define cktim(a,b) ((a*=b)%=MOD)
#define il inline
#define pb push_back
#define ll long long
#define ull unsigned long long
#define ld long double
#define i128 __int128
#define pii pair<int,int>
#define fi first
#define se second
#define mak make_pair

using namespace std;

const int N=1e6+6;
string a,b;

int tong[30];

void Main(){
	cin>>a>>b;
	rep(i,0,25)tong[i]=0;
	for(char c:a)tong[c-'a']++;for(char c:b)tong[c-'a']--;
	rep(i,0,25)if(abs(tong[i])&1)return cout<<'0',void();
	cout<<'1';
}

int main(){
	IOS;
	int T;cin>>T;while(T--)Main();
	return 0;
}