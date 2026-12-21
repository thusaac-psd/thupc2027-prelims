#include<bits/stdc++.h>
using namespace std;
long long T;
string a,b;
long long sz[26];
int main(){

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin>>T;
	while(T--)
	{
		cin>>a>>b;
		long long i;
		for(i=0;i<26;i++)
		{
			sz[i]=0;
		}
		for(i=0;i<a.size();i++)
		{
			sz[a[i]-'a']++;
		}
		for(i=0;i<b.size();i++)
		{
			sz[b[i]-'a']++;
		}
		bool ans=true;
		for(i=0;i<26;i++)
		{
			ans&=(sz[i]%2==0);
		}
		cout<<ans;
	}

	return 0;
}
