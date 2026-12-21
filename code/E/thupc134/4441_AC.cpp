#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
	cin>>n;
	int k=n/2;
	cout<<n-k<<endl;
	for(int i=2;i<=n-k+1;i++) cout<<i<<' '<<i+k-1<<endl;
	cin>>s;
	int L=2e9,R=-2e9;
	for(int i=0;i<s.size();i++){
		if (s[i]=='1'){
			L=min(L,i+1);
			R=max(R,i+1);
		}
	}
	if (L==2e9) cout<<1<<endl;
	else{
		if (L==1) cout<<R+1<<endl;
		else cout<<L+k<<endl;
	}
	return 0;
}