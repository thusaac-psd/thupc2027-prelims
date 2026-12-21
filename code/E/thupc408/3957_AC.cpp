#include<bits/stdc++.h>
using namespace std;
//#pragma optimize(2)
#define fi first
#define se second
#define ll long long
#define ull unsigned ll
#define str string
#define db double
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pq priority_queue
#define pqMax(x) pq< x >
#define pqMin(x) pq< x ,vector< x >,greater< x > >
#define MP make_pair
#define pb push_back
#define all(x) (x).begin(),(x).end()
#define lowbit(x) ((x)&(-(x)))
#define sz(x) ((int) (x).size())
#define ms(a,t) memset(a,t,sizeof(a))
const ll INF = 0x3f3f3f3f;
const int maxn = 2e5+10;
const int maxm = 2e5+10;
const ll mod = 1e9+7;
const db eps = 1e-6;
//ll read() {
//	ll x=0,f=1;char ch=getchar();
//	while (ch<'0'||ch>'9'){if (ch=='-') f=-1;ch=getchar();}
//	while (ch>='0'&&ch<='9'){x=x*10+ch-48;ch=getchar();}
//return x*f;
//}
int n,m;
int l[maxn],r[maxn];
void Solve() {
	cin >> n;
	if(n%2 == 0) {
		cout<<n/2<<endl;
		for(int i = 1; i <= n/2; i++) {
			cout<<i<<' '<<i+n/2-1<<endl;
		}
		int pl = n,pr = 0;
		for(int i = 1; i <= n/2; i++) {
			char c; cin >> c;
			if(c == '1') {
				pl = min(pl,i);
				pr = max(pr,i);
			}
		}
		if(pl > pr) {
			cout<<n<<endl;
		} else if(pr < n/2) {
			cout<<pr<<endl;
		} else {
			cout<<pl+n/2-1<<endl;
		}
	} else {
		cout<<(n+1)/2<<endl;
		for(int i = 1; i <= (n+1)/2; i++) {
			cout<<i<<' '<<i+n/2<<endl;
		}
		int pl = n,pr = 0;
		for(int i = 1; i <= n/2+1; i++) {
			char c; cin >> c;
			if(c == '1') {
				pl = min(pl,i);
				pr = max(pr,i);
			}
		}
		if(pr < (n+1)/2) {
			cout<<pr<<endl;
		} else {
			cout<<pl+n/2<<endl;
		}
	}
	
}
int main() {
//	freopen(".in","r",stdin); freopen(".out","w",stdout);
//	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
//	int tt; cin >> tt ; while(tt--)
	Solve();
	return 0;
}