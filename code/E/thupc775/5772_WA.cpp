#include<bits/stdc++.h>
using namespace std;
int main(){
	int n,t=0,i;
	cin>>n;
	cout<<(n+1)/2<<endl;
	cout<<1<<" "<<(n+1)/2<<endl;
	for(i=2;i<=(n+1)/2;i++){
		cout<<i<<" "<<(n-i+1)<<endl;
	}
	string s;
	cin>>s;
	if(s.size()==1&&n==1){
		cout<<"1";
	} 
	if(s.size()==1&&n==2){
		if(s[0]=='1'){
			cout<<1;
		}
		else{
			cout<<2;
		}
	} 
	for(i=1;i<s.size();i++){
		if(s[i]=='0'){
			if(s[0]=='1'){
				cout<<i;
			}
			else{
				cout<<n-i+1;
			}
			break;
		}
		if(i==s.size()-1&&s[i]=='1'){
			cout<<(i+1);
		}
	}
	return 0;
} 