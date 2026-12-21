#include<bits/stdc++.h>
//#define int long long
#define db double
#define P(x, y) make_pair(x, y)
#define PII pair<int,int>
#define c(x) cout << #x << " = " << x << endl;
#define lowbit(x) x &- x
//记得要开long long
//记得算空间,时间
//记得考虑边界情况
//记得换角度考虑
//多测要清空
//记得强制转换类型，比如1ll
//记得算一下大小，long long有可能不够
using namespace std;
const int inf=1e9;
signed main()
{
 	std::ios::sync_with_stdio(false);
 	cin.tie(0);
 	int n;
 	
 	cin>>n;
	if(n%2==0)
	{
		cout<<n/2<<endl;
		cout.flush();
		int len=n/2;
		for(int i=1;i<=n/2;i++)
		{
			cout<<i<<" "<<i+len-1<<endl;
			cout.flush();
		}
		string s;
		cin>>s;
		s=" "+s;
		bool fl=1,op=s[1]-'0';
		for(int i=2;i<s.size();i++)
		{
			if(s[i]!=s[i-1]) fl=0; 
		}
		if(fl)
		{
			if(op==1)
			{
				cout<<len<<endl;
			}
			else
			{
				cout<<n<<endl;
			}
			cout.flush();
		}
		else
		{
			if(op==0)
			{
				for(int i=1;i<s.size();i++)
				{
					if(s[i]=='1')
					{
						cout<<i+len-1<<endl;
						cout.flush();
						break;
					}
				}
			}
			else
			{
				for(int i=1;i<s.size();i++)
				{
					if(s[i]=='0')
					{
						cout<<i-1<<endl;
						cout.flush();
						break;
					}
				}
			}
		}
	}
	else
	{
		cout<<(n+1)/2<<endl;
		cout.flush();
		int len=(n+1)/2;
		for(int i=1;i<=len;i++)
		{
			cout<<i<<" "<<i+len-1<<endl;
			cout.flush();
		}
		bool fl=1;
		string s;
		cin>>s;
		s=" "+s;
		for(int i=2;i<s.size();i++)
		{
			if(s[i]!=s[i-1]) fl=0;
		}
		if(fl)
		{
			cout<<len<<endl;
			cout.flush();
		}
		else
		{
			if(s[1]=='1')
			{
				for(int i=2;i<s.size();i++)
				{
					if(s[i]=='0')
					{
						cout<<i-1<<endl;
						cout.flush();
						break;
					}
				}
			}
			else
			{
				for(int i=2;i<s.size();i++)
				{
					if(s[i]=='1')
					{
						cout<<i+len-1<<endl;
						cout.flush();
						break;
					}
				}
			}
		}
 	}
 	return 0;
}







