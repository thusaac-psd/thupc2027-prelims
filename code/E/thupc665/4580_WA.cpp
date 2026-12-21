#include<bits/stdc++.h>
#define Candydoge "Something Bad"
using namespace std;
const int N=1e5+10;
const int mod=998244353;

signed main(){
	int n;
	cin>>n;
	cout.flush();
	int m=(n+1)/2;
	cout<<m;
	for(int i=1;i<=m;i++){
		cout<<i<<' '<<i+m-1<<'\n';
	}cout.flush();
	string s;
	cin>>s;
	cout.flush();
	int cnt=0;
	int i=0;
	int t=0; 
	while(s[i]=='0' && i<m){
		t++;
        i++;
	}
	if(t){
		cout<<t+m;
	}else{
		int j=0;
		while(s[j]=='1' && j<m){
			t++;
            j++;
		}cout<<t;
	}
	cout.flush();
	return 0;
}