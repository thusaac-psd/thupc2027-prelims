#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n;
	if(n%2==0){
		cout<<n/2+1<<endl;
		for(int i=1;i<n;i+=2){
			cout<<i<<' '<<min(i+2,n)<<endl;
		}
		cout<<2<<' '<<n<<endl;
		cin>>s;
		if(s[s.size()-1]=='0'){
			cout<<1<<endl;
			return 0;
		}
		for(int i=0;i<s.size()-2;i++){
			if(s[i]=='1'&&s[i+1]=='1'){
				cout<<i*2+3<<endl;
				return 0;
			}
		}
		for(int i=0;i<s.size()-1;i++){
			if(s[i]=='1'&&s[s.size()-1]=='1'){
				cout<<i*2+2<<endl;
				return 0;
			}
		}
	}
	else{
		cout<<(n+1)/2<<endl;
		for(int i=1;i<n;i+=2){
			cout<<i<<' '<<i+2<<endl;
		}
		cout<<2<<' '<<n-1<<endl;
		cin>>s;
		if(s[s.size()-1]=='0'){
			if(s[0]=='1'){
				cout<<1<<endl;
			}
			else{
				cout<<n<<endl;
			}
			return 0;
		}
		for(int i=0;i<s.size()-2;i++){
			if(s[i]=='1'&&s[i+1]=='1'){
				cout<<i*2+3<<endl;
				return 0;
			}
		}
		for(int i=0;i<s.size()-1;i++){
			if(s[i]=='1'){
				cout<<i*2+2<<endl;
				return 0;
			}
		}
	}
	return 0;
}