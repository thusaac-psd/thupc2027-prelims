#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++)
		cout<<i<<" "<<i+(n+1)/2<<endl;
	cin>>s;
	s[(n+1)/2]='1';
	if(s[0]=='1')
		for(int i=0;i<n;i++)
			if(s[i]=='0'){
				cout<<i<<endl;
				break;
			}
	else for(int i=0;i<n;i++)
			if(s[i]=='1'){
				cout<<i+(n+1)/2<<endl;
				break;
			}
	
	return 0;
}