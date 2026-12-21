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
	int T;
	cin>>T;
	while(T--)
	{
		string a,b;
		cin>>a>>b;
		if(a.empty()||b.empty())
		{
			cout<<(a.empty()&&b.empty());
			continue;
		}
		vector<int> c1(27,0),c2(27,0);
		for(char c:a)
		{
			c1[c-'a']^=1;
		}
		for(char c:b)
		{
			c2[c-'a']^=1;
		}
		cout<<(c1==c2);
	 } 

	return 0;
}
