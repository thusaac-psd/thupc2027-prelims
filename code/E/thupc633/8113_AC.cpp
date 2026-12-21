#include<bits/stdc++.h>
#define fast ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define ll long long
using namespace std;

const int N=1e5+5;

int n,m,len;
char res[N];

int main(){
	fast;
	cin>>n;
	len=(n-1-1)/2+1;
	m=n-len;
	cout<<m<<endl;
	cout.flush();
	for(int i=1;i+len-1<n;++i){
		int r=i+len-1;
		cout<<i<<' '<<r<<endl;
		cout.flush();
	}
	cin>>(res+1);
	bool all0=1;
	for(int i=1;i<=m;++i)
		if(res[i]=='1'){
			all0=0;
			break;
		}
	if(all0) return cout<<n<<endl,0;
	res[m+1]='0';
	for(int i=1;i<=m;++i){
		if(res[i]=='0'&&res[i+1]=='1'){
			cout<<i+len<<endl;
			cout.flush();
			break;
		}
		else if(res[i]=='1'&&res[i+1]=='0'){
			cout<<i<<endl;
			cout.flush();
			break;
		}
	}
	return 0;
}
