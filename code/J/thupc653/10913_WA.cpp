#include<bits/stdc++.h>
using namespace std;
using namespace chrono;
#define int long long
#define rg register
#define PII pair<int,int>
void init();
//mt19937_64 rnd(steady_clock::now().time_since_epoch().count());
//int randint(int L,int R){
//	uniform_int_distribution<int>dist(L,R);
//	return dist(rnd);
//}
const int N=3e5+5;
int T,n,ans[N];
string s;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n>>s;
		bool f=1,z=1;
		for(int i=0;i<n;i++)
			if(s[i]!='0')
				z=0;
		if(z){
			cout<<"0\n\n";
			continue;
		}
		for(int i=1;i<n;i++)
			if(s[i]==s[i-1]){
				f=0;
				break;
			}
		if(f){
			cout<<"-1\n";
			continue;
		}
		int k=0;
		for(int i=2;i<=n;i++)
			ans[k++]=i;
		cout<<k<<'\n';
		for(int i=0;i<k;i++){
			cout<<ans[i]<<' ';
		}
		cout<<'\n';
	}
	return 0;
}
void init(){
	
	return ;
}