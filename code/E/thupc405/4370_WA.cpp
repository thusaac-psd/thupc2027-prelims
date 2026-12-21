#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100010;

char s[N];

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int n;
	cin>>n;
	int m = (n+1)/2;
	cout<<m<<'\n';
	for(int i = 2;i <= m+1;i++) cout<<i<<' '<<min(n,i+m-1)<<'\n';
	cout.flush();
	cin>>s;
	if(s[0]=='0'&&s[m-1]=='0') cout<<1<<'\n';
	else if(s[1]=='1'){
		int ans = 1;
		for(int i = 0;i < m;i++){
			if(s[i]=='1') ans++;
		}
		cout<<ans<<'\n';
	}
	else{
		int ans = m+1;
		for(int i = 0;i < m;i++){
			if(s[i]=='0') ans++;
		}
		cout<<ans<<'\n';
	}
	cout.flush();
	return 0;
}
