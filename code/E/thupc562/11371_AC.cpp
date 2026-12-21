#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef double db;
typedef signed long long ll; 
const int N=1e6+5,mod=998244353;
int n;
string a;

int main(){
	cin>>n;
	if(n==1){
		cout<<1<<'\n';
		cout.flush();
		return 0;
	}
	cout<<n/2+(n&1)<<'\n';
	cout.flush();
	if(n&1){
		for(int i=1;i<=n/2+1;i++){
			cout<<i<<' '<<i+n/2<<'\n';
			cout.flush();
		}
		cin>>a;
		a=" "+a;
		if(a[1]=='1'){
			int End=0;
			for(int i=1;i<=n/2+1;i++){
				if(a[i]=='1') End=i;
				else break;
			}
			cout<<End<<'\n';
			cout.flush();
		} else{
			int num=0;
			for(int i=1;i<=n/2+1;i++){
				if(a[i]=='0') num++;
				else break;
			}
			cout<<n/2+1+num<<'\n';
			cout.flush();
		}
	} else{
		for(int i=1;i<=n/2;i++){
			cout<<i<<' '<<i+n/2-1<<'\n';
			cout.flush();
		}
		cin>>a;
		a=" "+a;
		if(a[1]=='1'){
			int End=0;
			for(int i=1;i<=n/2;i++){
				if(a[i]=='1') End=i;
				else break;
			}
			cout<<End<<'\n';
			cout.flush();
		} else{
			int num=0;
			for(int i=1;i<=n/2;i++){
				if(a[i]=='0') num++;
				else break;
			}
			cout<<n/2+num<<'\n';
			cout.flush();
		}		
	}
} 