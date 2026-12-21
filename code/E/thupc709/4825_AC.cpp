#include <bits/stdc++.h>
using namespace std;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<' '<<i+(n+1)/2-1<<endl;
	}
	string s;
	cin>>s;
	int sum=0;
	for(char c:s){
		sum+=c-'0';
	}
	if(s[0]=='0'){
		cout<<(n+1)/2*2-sum<<endl;
	}else{
		cout<<sum<<endl;
	}
	return 0;
}
/*

*/