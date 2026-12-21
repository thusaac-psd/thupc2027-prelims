#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll n; 
string s;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n;
	if(n%2==0){
		cout<<n/2<<endl;
		cout.flush();
		for(int i=1;i<=n/2;i++){
			cout<<i<<' '<<i+n/2-1<<endl;
			cout.flush();
		}
		cin>>s;
		s=" "+s;
		if(s[1]=='1'){
			int f=1; 
			for(int i=2;i<=n/2;i++){
				if(s[i]=='0'){
					cout<<i-1<<endl;
					cout.flush();
					f=0;
					break;
				}
			} 
			if(f==1){
				cout<<n/2<<endl;
				cout.flush();
			}
		}
		else {
			int f=1;
			for(int i=2;i<=n/2;i++){
				if(s[i]=='1'){
					cout<<i+n/2-1<<endl;
					cout.flush();
					f=0;
					break;
				}
			} 
			if(f==1){
				cout<<n<<endl;
				cout.flush();
				f=0;
			}
		}
	}
	else {
		cout<<n/2+1<<endl;
		cout.flush();
		for(int i=1;i<=n/2+1;i++){
			cout<<i<<' '<<i+n/2<<endl;
			cout.flush();
		}
		cin>>s;
		s=" "+s;
		if(s[1]=='1'){
			int f=1; 
			for(int i=2;i<=n/2+1;i++){
				if(s[i]=='0'){
					cout<<i-1<<endl;
					cout.flush();
					f=0;
					break;
				}
			} 
			if(f==1){
				cout<<n/2+1<<endl;
				cout.flush();
			}
		}
		else {
			int f=1;
			for(int i=2;i<=n/2+1;i++){
				if(s[i]=='1'){
					cout<<i+n/2<<endl;
					cout.flush();
					f=0;
					break;
				}
			} 
		}
	}
	return 0;
}

