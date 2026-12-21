#include<set>
#include<map>
#include<queue>
#include<vector>
#include<algorithm>
#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define ll long long
#define mp make_pair
#define pll pr<ll,ll>
#define pii pr<int,int>
#define piii pr<int,pii>
using namespace std;
int main()
{
	ios_base::sync_with_stdio(0);
	int t;
	cin>>t;
	while(t--)
	{
		string a,b;
		int s=0;
		cin>>a>>b;
		for(char c:a) if(c=='a') s^=1;
		else if(c=='b') s^=2;
		else s^=4;
		for(char c:b) if(c=='a') s^=1;
		else if(c=='b') s^=2;
		else s^=4;
		if(s==0) cout<<"1";
		else cout<<"0";
	}
	cout<<endl;
	return 0;
}