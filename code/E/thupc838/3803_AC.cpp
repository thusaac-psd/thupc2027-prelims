#include<bits/stdc++.h>
using namespace std;
int main(){
	int n;
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<' '<<i+(n+1)/2-1<<endl;
	}
	string s;
	cin>>s;
	int cnt=0;
	for(auto i:s){
		if(i=='1') cnt++;
	}
	if(s[0]=='0') cout<<(n+1)/2*2-cnt<<endl;
	else cout<<cnt<<endl;
} 