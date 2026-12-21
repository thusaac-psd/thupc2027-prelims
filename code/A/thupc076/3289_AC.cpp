#include<bits/stdc++.h>
#define B7 __int128
#define pb push_back
#define point pair<int,int>
#define U6 unsigned long long
#define x first
#define y second
#define Qin ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define mpr make_pair
using namespace std;void solve();void init();
void file(string s){freopen((s+".in").c_str(),"r",stdin);freopen((s+".out").c_str(),"w",stdout);}
int main(){Qin;init();int t,M=1;M?(cin>>t,0):t=1;while(t--)solve();return 0;}
#define int long long
const int inf=1e18,N_=100050,mod=998244353,P=1e9+7,N=1e6+50,N2=5050;
int f[N];
void init(){
	for(int i=1;i<=300;i++)f[i]=rand();
}
void solve(){
	string s,t;
	cin>>s>>t;
	int A=0,B=0;
	for(int i=0;i<s.size();i++){
		A^=f[s[i]];
	}
	for(int i=0;i<t.size();i++){
		A^=f[t[i]];
	}
	if(0==A)cout<<1;
	else cout<<0;
}