#include<iostream>
using namespace std ;
const int N = 100030 ;
char c[N] ;
int play[N] ;
int main()
{
	int n ;
	cin>>n ;
	if(n == 2) 
	{
		cout << "1\n" ;
		cout.flush() ;
		cout << "1 1\n" ;
		cout.flush() ;
		int t ;
		cin>>t;
		if(t == 0)
		{
			cout << "2\n" ;
		}
		else cout << "1\n" ;
		cout.flush() ;
	}
	else 
	{
		if(n & 1 ^ 1)
		{
			cout << n / 2 << '\n';
			cout.flush() ;
			for(int i=1;i<=n/2;++i)
			{
				cout << i << ' '<<i+ n/2 -1 << '\n' ;
				cout.flush() ;
			}
			int l = 1,r = n;
			for(int i=1;i<=n/2;++i)
			{
				cin>>c[i] ;
				if(c[i] == '1')
				{
					l = max(l, i) ;
					r = min(r, i+n/2-1) ;
				}
				else
				{
					play[i] ++ ;
					play[i+n/2] --;
				}
			}
			int ans = -1;
			for(int i=1;i<=n;i++)
			{
				play[i]+= play[i-1] ;
				if(i>=l&&i<=r&&play[i] == 0)
				{
					ans = i;
				}
			}
			cout << ans <<  '\n';
			cout.flush() ;
		}
		else 
		{
			cout << n / 2 +1<< '\n';
			cout.flush() ;
			for(int i=1;i<=n/2+1;++i)
			{
				cout << i << ' '<<i+ n/2 << '\n' ;
				cout.flush() ;
			}
			int l = 1,r = n;
			for(int i=1;i<=n/2+1;++i)
			{
				cin>>c[i] ;
				if(c[i] == '1')
				{
					l = max(l, i) ;
					r = min(r, i+n/2) ;
				}
				else
				{
					play[i] ++ ;
					play[i+n/2+1] --;
				}
			}
			int ans = -1;
			for(int i=1;i<=n;i++)
			{
				play[i]+= play[i-1] ;
				if(i>=l&&i<=r&&play[i] == 0)
				{
					ans = i;
				}
			}
			cout << ans <<  '\n';
			cout.flush() ;
		}
	}
}