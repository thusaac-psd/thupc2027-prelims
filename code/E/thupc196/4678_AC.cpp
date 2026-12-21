#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+10;
int n;
int p[N];
int a[N];
signed main(){
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<m+i-1<<endl;
	}
	string s;
	cin>>s;
	for(int i=1;i<=m;i++)a[i]=s[i-1]-'0';
	int l=1,r=n;
	for(int i=1;i<=m;i++){
		if(a[i]){
			int L=i,R=m+i-1;
			l=max(l,L);
			r=min(r,R);
		}
	}
	if(l==1 && r==n){
		cout<<n<<endl;
		return 0;
	}
	if(l>=m){
		if(a[l-m+1])cout<<l<<endl;
		else cout<<r<<endl;
	}
	else{
		if(a[r])cout<<r<<endl;
		else cout<<l<<endl;
	}
	return 0;
}