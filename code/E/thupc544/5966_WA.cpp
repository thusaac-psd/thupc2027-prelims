#include<iostream>
using namespace std;
typedef long long ll;
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int n;
	cin>>n;
	cout<<n/2+n%2<<endl;
	for(int i=1;i<=n/2+n%2;i++)cout<<i<<' '<<i+n/2+n%2-1<<endl;
	string s;
	cin>>s;
	s=' '+s;
	if(s[1]=='1'){
		for(int i=1;i<=n/2+n%2;i++){
			if(s[i]=='0'){
				cout<<i-1<<endl;
				return 0;
			}
		}
		cout<<n/2<<endl;
	}
	else{
		for(int i=1;i<=n/2+n%2;i++){
			if(s[i]=='1'){
				cout<<i+n/2+n%2-1<<endl;
				return 0;
			}
		}
		cout<<n<<endl;
	}
	return 0;
}