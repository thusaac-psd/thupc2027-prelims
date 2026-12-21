#include<bits/stdc++.h>
using namespace std;
int n;
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=n;i+=2){
		cout<<(i-1>=1?i-1:i)<<' '<<(i>=n-1?i:i+1)<<endl;
	}
	string s;
	cin>>s;
	s=" "+s+" ";
	for(int i=1;i<=(n+1)/2;i++){
		if(s[i]=='1'&&s[i+1]=='1'){
			cout<<i*2<<endl;
			return 0;
		}
		else if(s[i]=='1'&&!(s[i+1]=='1')){
			cout<<i*2-1<<endl;
			return 0;
		}
	}
	cout<<n<<endl;
	return 0;
}
