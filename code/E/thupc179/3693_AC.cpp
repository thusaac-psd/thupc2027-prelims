#include<bits/stdc++.h>
using namespace std;
int n,l1,l0;
string s;
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++)cout<<i<<" "<<(i+n/2-1)<<endl;
	cin>>s;
	if(s[0]=='0'){
		for(int i=1;i<s.size();i++){
			if(s[i]=='0')l0=i;
			else break;
		}
		cout<<l0+n/2+1<<endl;
	}else{
		for(int i=1;i<s.size();i++){
			if(s[i]=='1')l1=i;
			else break;
		}
		cout<<l1+1<<endl;
	}
	return 0;
} 