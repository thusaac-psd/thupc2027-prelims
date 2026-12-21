#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define mkp make_pair
#define fi first
#define se second
#define pb emplace_back

namespace kanade
{
	int read()
	{
		int ans=0,fs=1;
		char ch=getchar();
		while(ch<'0'||ch>'9')
		{
			if(ch=='-')fs=-1;
			ch=getchar();
		}
		while(ch>='0'&&ch<='9')
		{
			ans=ans*10+ch-'0';
			ch=getchar();
		}
		return ans*fs;
	}
	
	int n;
	char S[100010];

	int main()
	{
		int n=read(),k=(n-1)/2;
		vector<pii>res;
		for(int i=1;i<=n-1;i++)
		{
			if(i+k>=n)break;
			res.pb(mkp(i,i+k));
		}
		cout<<res.size()<<endl;
		for(auto x:res)
		{
			cout<<x.fi<<' '<<x.se<<endl;
		}
		scanf("%s",S+1);
		int o=S[1]-'0';
		for(int i=2;i<=n;i++)
		{
			int ins=i+k,del=i-1;
			if(o&&S[i]=='0')
			{
				cout<<del<<endl;
				return 0;
			}
			else if(!o&&S[i]=='1')
			{
				cout<<ins<<endl;
				return 0;	
			}
		}
		if(!o)cout<<n<<endl;
		else cout<<(n+1)/2<<endl;
		return 0;
	}
}

int main()
{
//	freopen(".in","r",stdin);
//  freopen(".out","w",stdout);
	kanade::main();
	return 0;
}
