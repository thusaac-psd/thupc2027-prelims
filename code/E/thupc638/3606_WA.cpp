#include<iostream>
using namespace std;
int n;
char s[(int)1e5+5];
int main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>n;
	cout<<n-1<<endl;
	for(int i=2;i<=n;i++) cout<<i<<' '<<n<<endl;
	cin>>s+1;
	int ans=1;
	for(int i=1;i<n;i++) ans+=s[i]-'0';
	cout<<ans<<endl;
	return 0;
}
