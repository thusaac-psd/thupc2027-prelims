#include <bits/stdc++.h>
using namespace std;
#define int long long

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define debug(x) cout << #x << " = " << x << "\n";
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define ull unsigned long long
#define vall(v) v.begin(), v.end()
#define vsz(v) (int)v.size()
#define ll long long

bool MemoryST;

const int N=2e5+10;
const int M=100;

int B=70;
vi E[M][M];
int n,a[N],b[N],c[N],X[M][M],ri[M][M],dw[M][M]; 

void psd(int i, int j, int p) {
	assert(vsz(E[i][j])>=2+p);
	if(p==1) {
		int c=E[i][j].back(); E[i][j].pop_back();
		int b=E[i][j].back(); E[i][j].pop_back();
		int a=E[i][j].back(); E[i][j].pop_back();
		if(a>b) swap(a,b);
		if(b>c) swap(b,c);
		if(a>b) swap(a,b);
		cout<<"3 "<<a<<" "<<b<<" "<<c<<"\n";
		E[i][j+1].pb(a);
	} else {
		int b=E[i][j].back(); E[i][j].pop_back();
		int a=E[i][j].back(); E[i][j].pop_back();
		if(a>b) swap(a,b); 
		cout<<"2 "<<a<<" "<<b<<"\n";
		E[i+1][j].pb(a);
	}
}

void Mainsolve() {
	cin>>n;
	rep(i,1,n) cin>>a[i];
	rep(i,0,70)
		rep(j,0,70)
			ri[i][j]=dw[i][j]=X[i][j]=0;
	int s=0;
	rep(i,1,n) {
		s+=a[i];
		b[i]=0; c[i]=0; 
		while(a[i]%2==0) ++b[i],a[i]/=2;
		while(a[i]%3==0) ++c[i],a[i]/=3;
		X[b[i]][c[i]]++;
	}
	rep(i,1,n) if(a[i]!=a[1]) {
		cout<<"No\n"; return ;
	}
	int m=60,B=0,C=0;
	while(s%2==0) ++B,s/=2;
	while(s%3==0) ++C,s/=3;
	if(s!=a[1]) {
		cout<<"No\n"; return ;
	}
	rep(i,0,B-1) {
		if(i>0)
			rep(j,0,C)
				X[i][j]+=dw[i-1][j];
		per(j,C,0) {
			X[i][j]-=ri[i][j]*3; 
			if(X[i][j]<0||X[i][j]%2==1) {
				if(j==0) {
					cout<<"No\n"; return ;
				}
				if(X[i][j]<0) ri[i][j-1]=-X[i][j],X[i][j]=0;
				if(X[i][j]%2==1) ri[i][j-1]=1,X[i][j]++;
			}
			dw[i][j]=X[i][j]/2;
		}
	}
	if(B>0)
		rep(j,0,C)
			X[B][j]+=dw[B-1][j]; 
	rep(j,0,C-1) {
		if(j>0) X[B][j]+=ri[B][j-1];
		if(X[B][j]%3!=0) {
			cout<<"No\n"; return ;
		}
		ri[B][j]=X[B][j]/3;
	}
	cout<<"Yes\n";
	rep(i,0,B)
		rep(j,0,C)
			E[i][j].clear();
	rep(i,1,n)
		E[b[i]][c[i]].pb(i);
	int sum=0;
	rep(i,0,B)
		rep(j,0,C)
			sum+=ri[i][j]+dw[i][j];
	cout<<sum<<"\n";
	rep(i,0,B)
		rep(j,0,C) {
//			sort(vall(E[i][j]));
			while(ri[i][j]--) {
				psd(i,j,1);
			}
			while(dw[i][j]--) {
				psd(i,j,0);
			}
		}
}

bool MemoryED;
signed main() {
//	freopen (".in", "r", stdin);
//	freopen (".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

	cerr << fixed << setprecision(6) << (&MemoryST - &MemoryED) / 1024.0 / 1024.0 << "MB\n";

	int T = 1; cin >> T;
	while (T--) Mainsolve();

	cerr << endl << 1e3 * clock() / CLOCKS_PER_SEC << "ms\n";
	return 0;
}