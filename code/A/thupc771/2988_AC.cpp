#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int T,cnt[N];
void solve()
{
	string a,b;
	cin>>a>>b;
	for(int i=0;i<26;i++)cnt[i]=0;
	for(auto i:a)cnt[i-'a']++;
	for(auto i:b)cnt[i-'a']++;
	int fl=1;
	for(int i=0;i<26;i++)if(cnt[i]%2==1)fl=0;
	printf("%d",fl);
}
int main()
{
	// freopen(".in","r",stdin);
	scanf("%d",&T);
	while(T--)solve();
	return 0;
}