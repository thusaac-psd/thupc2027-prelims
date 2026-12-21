#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 +7;
int n;
char in[MAXN];
int main(){
	cin>>n;
	int d=(n+1)/2;
	cout<<d<<endl;
	for(int i=1;i<=d;i++){
		cout<<i<<' '<<min(i+d,n)<<endl;
	}
	cin>>in+1;
	if(in[1]=='1'){
		for(int i=1;i+d<=n;i++){
			if(in[i+1]=='0'){
				cout<<i<<endl;
				return 0;
			}
		}
	}else{
		for(int i=1;i+d<=n;i++){
			if(in[i]=='1'){
				cout<<i+d<<endl;
				return 0;
			}
		}
	}
	return 0;
}