#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	cout<<1<<' '<<(n+1)/2<<endl;
	for(int i=(n+1)/2,j=(n+1)/2+1;i>=2;i--,j++) cout<<i<<' '<<j<<endl;
	cin>>s;
	if(s[0]=='1'){
		for(int i=(n+1)/2,j=1;j<(n+1)/2;i--,j++){
			if(s[j]=='1'){
				cout<<i<<endl;
				return 0;
			}
		}
		cout<<1<<endl;
		return 0;
	}
	else{
		for(int i=(n+1)/2+1,j=1;j<(n+1)/2;i++,j++){
			if(s[j]=='1'){
				cout<<i<<endl;
				return 0;
			}
		}
		cout<<(n+1)/2*2<<endl;
		return 0;
	}
	return 0;
}
