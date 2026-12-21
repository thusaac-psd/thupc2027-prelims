#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace fastIO
{
    int in()
    {
        int k=0,f=1;
        char c=getchar();
        while(c<'0'||c>'9')
        {
            if(c=='-')f=-1;
            c=getchar();
        }
        while(c>='0'&&c<='9')k=k*10+c-'0',c=getchar();
        return k*f;
    }
    void out(int x)
    {
        if(x<0)putchar('-'),x=-x;
        if(x<10)putchar(x+'0');
        else out(x/10),putchar(x%10+'0');
    }
    void fast()
    {
	    ios::sync_with_stdio(false);
	    cin.tie(0);
	    cout.tie(0);
    }
    void input()
    {
	    freopen(".in","r",stdin);
	    freopen(".out","w",stdout);
    }
};
signed main()
{
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<'\n';
	for(int i=1;i<=m;i++)cout<<i<<' '<<i+m-1<<'\n';
	cout.flush();
	string A;
	cin>>A;
	int l=-1,r=-1;
	for(int i=0;i<m;i++)
	{
		if(A[i]=='1')
		{
			if(l==-1)l=i+1;
			r=i+1;
		}
	}
	if(l==-1)cout<<n;
	else if(l==1)cout<<r;
	else cout<<l+m-1;
	return 0;
}
