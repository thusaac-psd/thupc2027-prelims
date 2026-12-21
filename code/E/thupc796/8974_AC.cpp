#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define pk pop_back()
#define fast() ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
using namespace std;
const int mod=31536000;
const int N=2e6+66;
const int INF=1e18;

int n; 

void solve(){
    cin>>n;
    int m=(n+2-1)/2;
    cout<<m<<'\n';
    cout.flush();
    for(int i=1;i<=m;i++){
    	cout<<i<<' '<<m+i-1<<'\n';
	}
	cout.flush();
	string s;
	cin>>s;
	int ls=s.size(),first=-1,last=-1;
	for(int i=0;i<ls;i++){
		if(s[i]=='1'){
			if(first==-1)first=i+1;
			last=i+1;
		}
	}
	int p;
	if(first==-1&&last==-1){
		p=2*m;
	}else if(first==1){
		p=last;
	}else {
		p=first+m-1;
	}
	cout<<p<<'\n';
	cout.flush();
}

signed main(){
    fast();
    int T=1;
    //cin>>T;
    while(T--) solve();
    return 0;
}
