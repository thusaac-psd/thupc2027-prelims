#include <bits/stdc++.h>
using namespace std;
int n;
string res;
int main(){
	cin>>n;
	if(n&1^1){//n/2次 
		cout<<n/2<<endl;
		cout<<1<<' '<<n/2<<endl;
		for(int i=1;i<n/2;i++) cout<<i+1<<' '<<n-i<<endl;
		cin>>res;
		for(int i=1;i<n/2;i++)
			if(res[i]=='0'){
				cout<<(res[0]-'0'?i:n-i+1)<<endl;
				return 0;
			}
		cout<<(res[0]-'0'?n/2:n/2+1)<<endl;
		return 0;
	}
	//(n+1)/2次 
	cout<<(n+1)/2<<endl;
	cout<<1<<' '<<(n+1)/2<<endl;
	for(int i=1;i<=n/2;i++) cout<<i+1<<' '<<n-i<<endl;
	cin>>res;
	for(int i=1;i<=n/2;i++)
		if(res[i]=='0'){
			cout<<(res[0]-'0'?i:n-i+1)<<endl;
			return 0;
		}
	cout<<(n+1)/2<<endl;
	return 0;
}