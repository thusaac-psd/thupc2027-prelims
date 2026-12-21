#include<bits/stdc++.h>
#define ll long long
#define ull unsigned ll
using namespace std;
int n;
string a;
signed main(){
	cin>>n;
	int len=n>>1,num=(n-len);
	cout<<num<<"\n";
	for(int i=2;i+len-1<=n;i++){
		cout<<i<<" "<<i+len-1<<"\n";
	}
	cin>>a;
	if(a[0]=='0'&&a[num-1]=='0'){
		cout<<1<<"\n";
		return 0;
	}
	if(a[0]=='1'&&a[num-1]=='1'){
		cout<<len+1<<"\n";
		return 0;
	}
	for(int i=1;i<num;i++){
		if(a[i]!=a[i-1]){
			if(a[i-1]=='0'){
				cout<<i+len+1<<"\n";
				return 0;
			}else{
				cout<<i+1<<"\n";
				return 0;
			}
		}
	}
	return 0;
}
/*
g++ a.cpp -o a -std=c++14 -O2 -Wall -Wextra -Wshadow -Wconversion
./a < a.in > a.out
*/