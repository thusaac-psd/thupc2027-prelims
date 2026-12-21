#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+10,M=1e11;
int n,m;

void prework(){
	cin>>n;
	cout<<(n+1)/2<<'\n';
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<' '<<i+(n+1)/2-1<<'\n';
	}
	cout.flush();
	string s;
	vector<int>a(n+10,0);
	cin>>s;
 	int cnt=0,p=0;
	for(int i=0;i<s.length();i++){
		if(s[i]=='1'){
			cnt++;
			if(!p)p=i+1;
		}
	}
	if(!p&&n%2==0)cout<<n<<'\n';
	else{
		if(p==1)cout<<cnt<<'\n';
		else cout<<n-cnt+(n%2)<<'\n';
	}
	
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int T=1;
//	cin>>T;
	while(T--){
		prework();
	}
	return 0;
}
 