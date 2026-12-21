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
int main(){Qin;init();int t,M=0;M?(cin>>t,0):t=1;while(t--)solve();return 0;}
#define int long long
const int inf=1e18,N_=100050,mod=998244353,P=1e9+7,N=1e6+50,N2=5050;
void init(){}
void solve(){
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+m-1<<endl;
	}	
	int l=n+1,r=1,cnt=0,flag=0;
	for(int i=1;i<=m;i++){
		char c;
		cin>>c;
		if(c=='1'){
			cnt++;
			if(i==1)flag=1;
		}
	}
	if(flag==1){
		cout<<cnt<<endl;
	}else{
		if(n%2==0){
			cout<<n-cnt<<endl;
		}else{
			cout<<n+1-cnt<<endl;
		}
	}
}