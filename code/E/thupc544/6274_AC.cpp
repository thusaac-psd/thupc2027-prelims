#include<iostream>
using namespace std;
typedef long long ll;
int main() {
	int n;
	cin>>n;
	int ans=(n+1)/2;
	cout<<ans<<endl;
	for(int i=1;i<=ans;i++) {
		cout<<i<<' '<<i+ans-1<<endl;
	}
	string s;
	cin>>s;
	int num=0;
	for(int i=0;i<s.length();i++) {
		if(s[i]=='1') num++;
	}
	if(s[0]=='1') cout<<num<<endl;
	else cout<<ans*2-num<<endl;
	return 0;
} 