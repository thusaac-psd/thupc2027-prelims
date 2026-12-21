#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<' '<<i-1+n/2<<"\n";
	}
	fflush(stdout);
	cin>>s;
	s=' '+s;
	int id=0;
	int cnt=0;
	int cnt0=0;
	for(int i=1;i<=n/2;i++){
		if(!id and s[i]=='0'){
			cnt0++;
		}
		if(s[i]=='1'){
			if(!id)id=i;
			cnt++;
		}
	}
	if(cnt==0){
		cout<<n<<'\n';
	}
	else{
		cout<<id+cnt0+cnt-1<<'\n';
	}
	fflush(stdout);
	return 0;
} 