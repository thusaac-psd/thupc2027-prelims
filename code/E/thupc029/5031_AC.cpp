#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <cmath>
#include <vector>
#include <queue>
#define MOD 1000000007
#define ll long long
#define fi first
#define se second
using namespace std;
int n,cnt;
string s;
void sol(){
	cin>>n;
	if(n==2){
		cout<<"1\n1 1"<<endl;
		cin>>s;
		if(s[0]=='0'){
			cout<<2<<endl;
		}
		else{
			cout<<1<<endl;
		}
		return;
	}
	cout<<(n+1)/2<<endl;
	for(int i=2;i<n-2;i+=2){
		cout<<i<<' '<<i+2<<'\n';
	}
	if(n&1){
		cout<<"1 2"<<endl;
		cout<<n-1<<' '<<n<<endl;
	}
	else{
		cout<<"1 2"<<endl;
		cout<<n-2<<' '<<n-1<<endl;
	}
	cin>>s;
	for(auto i:s){
		if(i=='1') cnt++;
	}
	if(n==3&&s=="10"){
		cout<<1;return;
	}
	if(n%2==0){
		if(cnt==0){
			cout<<n;return;
		}
		if(cnt==1){
			for(int i=3;i<n-1;i+=2){
				if(s[i/2-1]=='1'){
					cout<<i;return;
				}
			}
			if(s[s.size()-2]=='1'){
				cout<<1;return;
			}
			cout<<n-1;return;
		}
		for(int i=4;i<n;i+=2){
			if(s[i/2-2]=='1'&&s[i/2-1]=='1'){
				cout<<i;return;
			}
		}
		cout<<2;return;
	}
	if(cnt==1){
		for(int i=3;i<n;i+=2){
			if(s[i/2-1]=='1'){
				cout<<i;return;
			}
		}
		if(s[s.size()-1]=='1'){
			cout<<n;return;
		}
		cout<<1;return;
	}
	for(int i=4;i<n-1;i+=2){
		if(s[i/2-2]=='1'&&s[i/2-1]=='1'){
			cout<<i;return;
		}
	}
	if(s[s.size()-1]=='1'){
		cout<<n-1;return;
	}
	cout<<2;return;
} 
int main(){
	//ios::sync_with_stdio(0);
	//cin.tie(0);cout.tie(0);
	//init();
	int T=1;
	//cin>>T;
	while(T--){
		sol();
	}
	return 0;
} 