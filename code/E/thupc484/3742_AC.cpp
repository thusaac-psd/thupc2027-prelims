#include <bits/stdc++.h>
using namespace std;
int ans[1000005];
int l[1000005],r[1000005];
signed main()
{
	int n;
	cin >> n;
	if(n==1)
	{
		cout << "0\n1\n";
		fflush(stdout);
		return 0;
	}
	cout << (n+1)/2 << "\n";
	int len=(n+1)/2;
	int tot=(n+1)/2;
	for(int i=1;i<=tot;i++)
	{
		cout << i << " " << i+len-1 << "\n";
		l[i]=i,r[i]=i+len-1;
	}
	fflush(stdout);
	string s;
	cin >> s;
	for(int i=1;i<=tot;i++)
	{
		if(s[i-1]=='1')
		{
			++ans[l[i]],--ans[r[i]+1];
		}
		else
		{
			--ans[l[i]],++ans[r[i]+1];
			++ans[0];
		}
	}
	for(int i=1;i<=n;i++) ans[i]+=ans[i-1];
	for(int i=1;i<=n;i++)
		if(ans[i]==(n+1)/2)
		{
			cout << i << "\n";
			fflush(stdout);
			return 0;
		}
	return 0;
}