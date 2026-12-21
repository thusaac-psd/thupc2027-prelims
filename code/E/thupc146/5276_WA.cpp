#include<bits/stdc++.h>
using namespace std;
int main(){
	int n;
	cin>>n;
	int d=n/2+n%2;
	cout<<d<<endl;
	for(int i=1;i<=n/2+n%2;i++)	cout<<i<<" "<<i+d-1<<endl;
	string s;
	cin>>s;
	if(s[0]=='0'&&s[d-1]=='0'){
		cout<<n<<endl;
		return 0;
	}
	if(s[d-1]=='0'){
		for(int i=0;i<d;i++)
			if(s[i]=='0'){
				cout<<i<<endl;
				return 0;
			}
	}
	else{
		for(int i=0;i<d;i++) 
			if(s[i]=='0'){
				cout<<i+d+1<<endl;
				return 0;
			}
		cout<<d<<endl;
	}
	return 0;
}