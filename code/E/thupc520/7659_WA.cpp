#include<bits/stdc++.h>
using namespace std;
int main()
{
	int n;
	cin>>n;
	cout<<n-1;
	for(int i=2;i<=n;i++){
		cout<<1<<" "<<i<<"\n";
		cout.flush();
	}
	string s;
	cin>>s;
	for(int i=0;i<s.size();i++){
		if(s[i]=='1'){
			cout<<i;
            cout.flush();
			return 0;
		}
	}
	return 0;
 } 