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
		cout << "1\n1 1\n" ;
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
		cout << n/2 << '\n' ;
		cout.flush() ;
		for(int i=1;i<=n/2;++i)
		{
			cout << i << ' ' << i + n / 2 << '\n' ;
			cout.flush() ;
		}
		int one = 0, las = 0;
		for(int i=1;i<=n/2;++i)
		{
			cin>>c[i];
			if(one == 0 && c[i] =='1') one = i;
			if(c[i]=='1')las = i ;
		}
		if(!one) 
		{
			cout << n << '\n';
		}
		else 
		{
			int l=1, r = n;
			for(int i=1;i<=n/2;++i)
			{
				if(c[i] =='1')
				{
					l = max(l, i);
					r = min(r, i+n/2);
				}
				else 
				{
					play[i] ++; 
					play[i+n/2+1] -- ;
				}
			}
//			cout << l << ' ' << r << '\n' ;
			if(l > r) throw 230 ;
			for(int i=1;i<=n;i++) play[i] += play[i-1];
			int ans = -1;
			for(int i=1;i<=n;i++)
			{
				if(l <= i && i <= r)
				{
					if(play[i] == 0)
					{
						if(ans != -1) throw 3; 
						ans = i;
					}
				}
			}
			cout << ans << '\n' ;
		}
		cout.flush() ;
	}
}