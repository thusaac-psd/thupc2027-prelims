#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
	cin>>n;
	if (n==2){
		cout<<1<<endl;
		cout<<2<<' '<<2<<endl;
		cin>>s;
		if (s[0]=='0') cout<<1<<endl;
		else cout<<2<<endl;
		return 0;
	} 
	if (n==3){
		cout<<2<<endl;
		cout<<"2 2"<<endl;
		cout<<"3 3"<<endl;
		cin>>s;
		if (s[0]=='1') cout<<2<<endl;
		else if (s[1]=='1') cout<<3<<endl;
		else cout<<1<<endl;
		return 0;
	}
	cout<<n-2<<endl;
	for(int i=2;i<=n-1;i++) cout<<i<<' '<<i+1<<endl;
	cin>>s;
	int cnt=0,pos=-1;
	for(int i=0;i<s.size();i++){
		cnt+=(s[i]=='1');
		if (s[i]=='1') pos=i;
	}
//	cout<<cnt<<endl; 
	if (cnt==0) cout<<1<<endl;
	else if (cnt==2) cout<<pos+2<<endl;
	else if (s[0]=='1') cout<<2<<endl;
	else cout<<n<<endl;
	return 0;
}