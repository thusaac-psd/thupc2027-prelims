#include<bits/stdc++.h>
using namespace std;
int n,x;
string s;
signed main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<' '<<i+(n+1)/2-1<<endl;
	}
	cin>>s;
	for(char c:s){
		if(c=='1'){
			x++;
		}
	}
	if(s[0]=='1'){
		cout<<x<<endl;
	}
	else{
		cout<<(n+1)/2*2-x<<endl;
	}
	return 0;
}