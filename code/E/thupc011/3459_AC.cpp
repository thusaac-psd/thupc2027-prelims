#include <bits/stdc++.h>
using namespace std;
#define rep(i,a,n) for (int i=(a);i<(n);i++)
#define per(i,a,n) for (int i=(n)-1;i>=(a);i--)
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second
#define SZ(x) ((int)(x).size())
typedef vector<int> VI;
typedef basic_string<int> BI;
typedef long long ll;
typedef pair<int,int> PII;
typedef double db;
mt19937_64 mrand(1); 
const ll mod=1000000007;
int rnd(int x) { return mrand() % x;}
ll powmod(ll a,ll b) {ll res=1;a%=mod; assert(b>=0); for(;b;b>>=1){if(b&1)res=res*a%mod;a=a*a%mod;}return res;}
ll gcd(ll a,ll b) { return b?gcd(b,a%b):a;}
// head

typedef unsigned long long u64;
const int N=101000;
int n;
char s[N];
u64 qr[N],fl[N];
int main() {
	scanf("%d",&n);
	int m=(n+1)/2;
	printf("%d\n",m);
	rep(i,1,m+1) {
		printf("%d %d\n",i,i+m-1);
		qr[i]=mrand();
		fl[i]+=qr[i];
		fl[i+m]-=qr[i];
	}
	fflush(stdout);
	scanf("%s",s);
	rep(i,1,n+1) fl[i]+=fl[i-1];
	u64 cc=0;
	rep(i,0,m) if (s[i]=='1') {
		cc+=qr[i+1];
	}
	rep(i,1,n+1) if (fl[i]==cc) {
		printf("%d\n",i);
		fflush(stdout);
	}
}
