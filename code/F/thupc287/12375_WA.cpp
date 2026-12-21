/*
 #pragma GCC optimize("unroll-loops")
 #pragma GCC optimize("unroll-all-loops")
 #pragma GCC optimize("O3")
 #pragma GCC optimize("Ofast")
 #pragma GCC optimize("fast-math")
 #pragma GCC optimize("no-stack-protector")
*/
#include<bits/stdc++.h>
#define int unsigned long long

#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define frr(i,a,b) for(int i=(a);i<(b);i++)

#define dpf push_front
#define pb push_back
#define is insert
#define ppb pop_back
#define ppf pop_front

#define prq priority_queue
#define gYES cout << "YES" << endl
#define gNO cout << "NO" << endl
#define gYes cout << "Yes" << endl
#define gNo cout << "No" << endl
#define fi first
#define se second
#define mpr make_pair
#define pii pair<int,int>
const int MOD=998244353;
const int Mod=1e9+7;
const int N=2e6;
using namespace std;
int max(int ax,int ay){ return (ax>ay)?ax:ay; }
int min(int ax,int ay){ return (ax<ay)?ax:ay; }
int abss(int ax){ return max(ax,-ax); }
int qpow(int x,int y,int mod=MOD){
	int a=1;
	while(y){
		if(y&1) a=a*x%mod;
		x=x*x%mod;
		y>>=1;
	}return a;
}
void fastIO(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0); }
/*
里面的数只有2,3的因子会变
所以其他的因子如果有不一样就可以叉掉
然后从小到大合并，有三种合并方式：1. 合三个，2. 合两个 3. 先合一次三个，再一直合两个
剩下一个？
*/
struct node{
	int d; //合并次数
	vector<int>a; //编号
};
map<int,vector<int>>mp;
prq<int,vector<int>,greater<int>>pq;
void solve(){
int n;mp.clear();while(!pq.empty()) pq.pop();
	cin >> n;
	fr(i,1,n){
		int x; cin >> x;
		if(mp[x].empty()) pq.push(x);
		mp[x].pb(i);
	}
	vector<node>ans;
	while(pq.size()>1||(pq.size()==1&&mp[pq.top()].size()>1)){
		int x=pq.top(); pq.pop();
		if(mp[x].empty()) {
			continue;
		}vector<int>b;
		frr(i,0,mp[x].size()){
			b.pb(mp[x][i]);
		}if(b.size()==1){
			gNo;
			return;
		}if(b.size()%3==0){
			int cnt=b.size()/3;
			fr(i,1,cnt){
				int A=b.back(); b.ppb();
				int B=b.back(); b.ppb();
				int C=b.back(); b.ppb();
				vector<int>NAILONG;
				NAILONG.pb(A); NAILONG.pb(B); NAILONG.pb(C);
				ans.pb({3,NAILONG});
				int minn=min(A,min(B,C));
				if(mp[3*x].empty()) pq.push(3*x);
				mp[3*x].pb(minn);
			}
		}else if(b.size()%2==0){
			int cnt=b.size()/2;
			fr(i,1,cnt){
				vector<int>A;
				A.pb(b.back()); b.ppb();
				A.pb(b.back()); b.ppb();
				ans.pb({2,A});
				int minn=min(A[0],A[1]);
				if(mp[2*x].empty()) pq.push(2*x);
				mp[2*x].pb(minn);
			}
		}else{
			
				int AA=b.back(); b.ppb();
				int B=b.back(); b.ppb();
				int C=b.back(); b.ppb();
				vector<int>NAILONG;
				NAILONG.pb(AA); NAILONG.pb(B); NAILONG.pb(C);
				ans.pb({3,NAILONG});
				int minn=min(AA,min(B,C));
				if(mp[3*x].empty()) pq.push(3*x);
				mp[3*x].pb(minn);
			int cnt=b.size()/2;
			fr(i,1,cnt){
				vector<int>A;
				A.pb(b.back()); b.ppb();
				A.pb(b.back()); b.ppb();
				ans.pb({2,A});
				int minn=min(A[0],A[1]);
				if(mp[2*x].empty()) pq.push(2*x);
				mp[2*x].pb(minn);
			}
		}
		mp.erase(x);
	}gYes; //cout << pq.top() << ' ';
	cout << ans.size() << endl;
	frr(i,0,ans.size()){
		cout << ans[i].d;
		sort(ans[i].a.begin(),ans[i].a.end());
		frr(j,0,ans[i].a.size()){
			cout << ' ' << ans[i].a[j];
		}cout << endl;
	}cout << endl;
}
signed main(){fastIO();
	int T=1;
	cin >> T;
	while(T--){
		solve();
	}
	return 0;
}
