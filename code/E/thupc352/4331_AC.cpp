#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll n,m;
ll a[110000],b[110000];
string s;

int main(){
	// ios::sync_with_stdio(0);
	// cin.tie(0);cout.tie(0);
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for (int i=1;i<=m;i++){
		cout<<i<<" "<<m+i-1<<endl;
	}
	cin>>s;
	for (int i=1;i<=m;i++){
		a[i]=s[i-1]-'0';
		b[i]=b[i-1]+a[i];
	}
	if (n%2==0){
		if (b[m]==0){
			cout<<n<<endl;
			return 0;
		}
		if (b[m]==m){
			cout<<m<<endl;
			return 0;
		}
		for (int i=1;i<m;i++){
			if (a[i]==1&&a[i+1]==0){
				cout<<i<<endl;
				return 0;
			}
		}
		for (int i=m;i>1;i--){
			if (a[i]==1&&a[i-1]==0){
				cout<<n-m+i-1<<endl;
				return 0;
			}
		}
	}else{
		if (b[m]==m){
			cout<<m<<endl;
			return 0;
		}
		for (int i=1;i<m;i++){
			if (a[i]==1&&a[i+1]==0){
				cout<<i<<endl;
				return 0;
			}
		}
		for (int i=m;i>1;i--){
			if (a[i]==1&&a[i-1]==0){
				cout<<n-m+i<<endl;
				return 0;
			}
		}
	}
	return 0;
}