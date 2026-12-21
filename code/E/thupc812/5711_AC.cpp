#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m,cnt;
string s;
bool zy,fd;
signed main(){
	cout.flush();
	cin>>n;
	m=n+1>>1;
	cout<<m<<endl;
	cout<<1<<" "<<(n+1)/2<<endl;
	for(int i=2,j=n-1;i<=j;i++,j--){
		cout<<i<<" "<<j<<endl;
	}
	cin>>s;
	if(s[0]=='1')zy=0;
	else zy=1;
	cnt++;
	for(int i=2,j=n-1;i<=j;i++,j--,cnt++){
		if(s[cnt]=='0'){
			fd=1;
			if(zy)cout<<j+1<<endl;
			else cout<<i-1<<endl;
			return 0;
		}
	}
	if(zy)cout<<(n+1)/2+1<<endl;
	else cout<<(n+1)/2<<endl;
	return 0;
}

