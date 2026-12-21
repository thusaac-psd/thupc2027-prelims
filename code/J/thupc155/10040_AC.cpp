#include <bits/stdc++.h>
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
using namespace std;
const ll mod1=998244353;
const ll mod2=1000000007;
unsigned time_related_rand()
{
	return unsigned(std::chrono::steady_clock::now().time_since_epoch().count());
}
int t,n;vector<int> ans;
bool flag;
string s;
void solve(int L,int R)
{
	while(L>1&&s[L-1]=='0') --L;
	while(R<n&&s[R+1]=='0') ++R;
//	int lt=-1,rt=-1;
	while(L!=1||R!=n)
	{
	//	cout<<L<<" "<<R<<" "<<s<<endl;
	//	if(lt==L&&rt==R) exit(0);
	//	lt=L;rt=R;
		if(L==1)
		{
			if(R+2<=n&&s[R+1]=='1'&&s[R+2]=='1')
			{
				ans.pb(2);ans.pb(R+1);ans.pb(1);s[R+1]=s[R+2]='0';// 000...011 -> 000...000
			}
			else
			{
				ans.pb(R-1);ans.pb(R);s[R+1]='0';// 000...001 -> 000...000
			}
		}
		else if(R==n)
		{
			if(L-2>=1&&s[L-1]=='1'&&s[L-2]=='1')
			{
				ans.pb(n-1);ans.pb(L-1);ans.pb(n);s[L-1]=s[L-2]='0';
			}
			else
			{
				ans.pb(L+1);ans.pb(L);s[L-1]='0';
			}
		}
		else
		{
			int len=1;if(L-2>=1&&s[L-1]=='1'&&s[L-2]==1) len=2;
			if(L==len+1)
			{
				if(len==2)
				{
					ans.pb(1);s[1]=s[2]='0';
				}
				else
				{
					if(R+2<=n&&s[R+2]=='1'&&s[R+1]=='1')
					{
						ans.pb(3);ans.pb(2);ans.pb(R+1);
						s[1]=s[R+1]=s[R+2]='0';
					}
					else
					{
						ans.pb(R-1);ans.pb(R);ans.pb(1);
						s[1]=s[R+1]='0';
					}
				}
			}
			else
			{
				if(len==1)
				{
					//    L ... R
					//   100....01
					ans.pb(L+1);ans.pb(L);s[L-1]='0';s[R]='1';
				}
				else
				{
					//    L ... R
					//  110....001
					ans.pb(R-1);ans.pb(L-1);s[L-1]=s[L-2]='0';s[R]=s[R-1]='1';
				}
				int r0=R-len+1;
				if(s[r0]=='1'&&s[r0+1]=='1'&&s[r0+2]=='1')
				{
					s[r0]=s[r0+1]=s[r0+2]='0';
					ans.pb(r0+1);
				}
			}
 		}
		while(L>1&&s[L-1]=='0') --L;
		while(R<n&&s[R+1]=='0') ++R;
		while(s[L]=='1') ++L;
		while(s[R]=='1') --R;
	}
}
void solvebg()
{
	if(s[1]=='1'&&s[2]=='1')
	{
		ans.pb(1);s[1]=s[2]='0';
	}
	if(s[3]=='0')
	{
		solve(1,3);return ;
	}
	if(n==3)
	{
		ans.pb(1);ans.pb(2);return ;// 001 -> 111 -> 000
	}
	if(s[4]=='0')
	{
		ans.pb(1);ans.pb(2);s[3]='0';
		solve(1,4);return ;
	}
	if(n==4)
	{
		ans.pb(4);return ;// 0011 -> 0000
	}
	if(n==6&&s=="!001101!")
	{
		ans.pb(1);ans.pb(3);// 001101 -> 111101 -> 100001
		ans.pb(3);// 111011
		ans.pb(2);// 000011
		ans.pb(6);
		return ;
	}
	if(n<=6)// 001100 or 00110
	{
		ans.pb(1);ans.pb(3);ans.pb(3);// 00110 -> 11110 -> 10000 -> 11100
		ans.pb(2);
		return ;
	}
	// 00110 -> 11110 -> 10000
	ans.pb(1);ans.pb(3);s[3]=s[4]='0';s[1]='1';
	solve(2,5);
}
void printans()
{
	reverse(ans.begin(),ans.end());
	if(ans.empty())
	{
		cout<<"0\n\n";return ;
	}
	cout<<ans.size()<<'\n';
	rep(i,ans.size()) cout<<(flag?(n+1-ans[i]):(ans[i]))<<" \n"[i==int(ans.size())-1];
}
void Q()
{
	cin>>n>>s;s="!"+s+"!";ans.clear();flag=false;
	rep1(i,n-2) if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='1')
	{
		s[i]=s[i+1]=s[i+2]='0';ans.pb(i+1);
	}
	rep1(i,n-2) if(s[i]=='0'&&s[i+1]=='0'&&s[i+2]=='0')
	{
		solve(i,i+2);printans();return ;
	}
	if(s[1]==s[2])
	{
		solvebg();printans();return ;
	}
	if(s[n]==s[n-1])
	{
		reverse(s.begin(),s.end());flag=1;solvebg();printans();return ;
	}
	cout<<"-1\n\n"; 
}
int main()
{
	ios_base::sync_with_stdio(false);cin.tie(0);
	cin>>t;while(t--)Q();
	return 0;
}
/* things to check
1.  int overflow or long long memory need
2.  recursion/array/binary search/dp/loop bounds
3.  precision
4.  special cases(n=1,bounds)
5.  delete debug statements
6.  initialize(especially multi-tests)
7.  = or == , n or m ,++ or -- , i or j , > or >= , < or <=
8.  keep it simple and stupid
9.  do not delete, use // instead
10. operator priority
11. is there anything extra to output?
12. ...
*/

/* something to think about
1. greedy? dp? searching? dp with matrix/ segment tree? binary search?
2. If contains "not", why not ?????? or few affect?
*/
