#include<cstdio>
#include<algorithm>
#include<vector>
#define F(i,l,r) for(int i=(l),i##_end=(r);i<i##_end;++i)
#ifdef LOCAL
#define DEBUG
#endif
using namespace std;
typedef long long ll;
constexpr int N=3e5+5;
int n;
char s[N],ss[N];
vector<int> o;
bool rev;
void op(int x,int y,int z)
{
#ifdef DEBUG
	if(x>=y||y>=z)throw;
	F(i,x+1,z)if(s[i]!=s[y])throw;
	if(~x&&s[x]!=s[y])throw;
	if(z<n&&s[z]!=s[y])throw;
#endif
	if(~x)s[x]^=1;
	s[y]^=1;
	if(z<n)s[z]^=1;
	o.emplace_back(rev?n-1-y:y);
}
void solve0(int ar)
{
	while(ar<n)
	{
		while(ar<n&&s[ar]=='0')++ar;
		int cr=ar;
		while(cr<ar+3&&cr<n&&s[cr]=='1')++cr;
		if(cr==n)break;
		if(cr-ar==3)
		{
			op(ar,ar+1,ar+2);
			ar+=3;
			continue;
		}
		if(ar==2&&cr-ar==2)
		{
			int dr=4;
			while(dr<n&&s[dr]=='0')++dr;
			op(-1,0,1);
			if(dr<n)
			{
				if(s[dr+1]=='1')
				{
					op(1,2,3);
					op(1,2,dr-1);
					op(0,1,2);
				}
				else
				{
					op(1,2,3);
					op(1,dr-2,dr-1);
					op(-1,0,1);
				}
			}
			else
			{
				ar-=2;
			}
			continue;
		}
		if(cr-ar==2)
		{
			op(0,1,ar-1);
			op(-1,0,1);
			--ar;
			continue;
		}
		if(cr-ar==1)
		{
			op(-1,ar-2,ar-1);
			ar-=2;
			continue;
		}
	}
	if(n-ar==3)
	{
		op(n-3,n-2,n-1);
		return;
	}
	if(n-ar==2)
	{
		op(n-2,n-1,n);
		return;
	}
	if(n-ar==1)
	{
		op(-1,n-3,n-2);
		op(n-3,n-2,n-1);
		return;
	}
	if(n-ar==0)
	{
		return;
	}
}
void solve1(int ar)
{
	if(s[0]=='0')solve0(ar);
	else
	{
		if(ar==2)
		{
			op(-1,0,1);
			solve0(2);
		}
		else
		{
			op(0,1,2);
			solve0(3);
		}
	}
}
void replay()
{
	F(i,0,n)s[i]='0';
	for(int i:o)
	{
		int j=i-1;
		while(j>=0&&s[j]!=s[i])--j;
		if(j>=0)s[j]^=1;
		j=i+1;
		while(j<n&&s[j]!=s[i])++j;
		if(j<n)s[j]^=1;
		s[i]^=1;
	}
	F(i,0,n)if(s[i]!=ss[i])throw;
	puts("ok");
	if((int)o.size()>n-1)fprintf(stderr,"%s\n",ss);
	if((int)o.size()>n)throw;
}
void solve()
{
	scanf("%d",&n);
	scanf("%s",s);
#ifdef DEBUG
	puts(s);
#endif
	F(i,0,n)ss[i]=s[i];
	rev=false;o.clear();
	int al=-1,ar;
	for(int l=0,r=0;l<n;l=r)
	{
		while(s[l]==s[r])++r;
		if(r-l>=3||(r-l>=2&&(!l||r==n)))
		{
			al=l,ar=r;
			break;
		}
	}
	if(!~al)
	{
		puts("-1");
		return;
	}
	if(!al)
	{
		solve1(ar);
	}
	else if(ar==n)
	{
		reverse(s,s+n);
		rev=true;
		solve1(n-al);
	}
	else
	{
		if(s[al]=='1')
		{
			ar=min(ar,al+3);
			op(al,al+1,al+2);
		}
		while(true)
		{
			while(al&&s[al-1]=='0')--al;
			while(ar<n&&s[ar]=='0')++ar;
			int cl=al,cr=ar;
			while(cl>al-3&&cl&&s[cl-1]=='1')--cl;
			while(cr<ar+3&&cr<n&&s[cr]=='1')++cr;
			if(al==0)
			{
				solve0(ar);
				break;
			}
			if(ar==n)
			{
				reverse(s,s+n);
				rev=true;
				solve0(n-al);
				break;
			}
			if(al-cl==3)
			{
				op(al-3,al-2,al-1);
				al-=3;
				continue;
			}
			if(cr-ar==3)
			{
				op(ar,ar+1,ar+2);
				ar+=3;
				continue;
			}
			int s1=(al-cl==1)-(cr-ar==1);
			int s2=al-(n-ar);
			if(s1>0||(s1==0&&s2>0))
			{
				op(al,al+1,ar-1);
				al+=2;
				ar-=1;
			}
			else
			{
				op(al,ar-2,ar-1);
				al+=1;
				ar-=2;
			}
		}
	}
	reverse(o.begin(),o.end());
	printf("%d\n",(int)o.size());
	for(int i:o)printf("%d ",i+1);
	puts("");
#ifdef DEBUG
	F(i,0,n)if(s[i]=='1')throw;
	replay();
#endif
}
int main()
{
	int tt;
	scanf("%d",&tt);
	while(tt--)solve();
	return 0;
}
