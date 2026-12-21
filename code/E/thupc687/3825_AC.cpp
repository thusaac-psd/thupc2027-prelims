#include<bits/stdc++.h>
using namespace std;
int n;string s;
int main(){
	cin>>n;cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++)cout<<i<<' '<<i+(n-1)/2<<endl;
	cin>>s;
	int sum=0;
	for(int i=1;i<=(n+1)/2;i++){
		int v=s[i-1]^'0';
		sum+=v;
	}
	if(sum==0)cout<<n<<endl;
	else if(sum==(n+1)/2)cout<<(n+1)/2<<endl;
	else if(s[0]=='0'){
		cout<<n-sum+(n&1)<<endl;
	}else{
		cout<<sum<<endl;
	}
}