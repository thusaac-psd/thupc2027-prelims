#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int T,n,a[N];
int getc(){char ch=getchar();while(ch!='0' && ch!='1')ch=getchar();return ch-'0';}
vector<int>ans;
void oper(int x,int y,int z)
{
	// cout<<x<<" "<<y<<" "<<z<<endl;
	a[x]^=1,a[y]^=1,a[z]^=1;
	ans.push_back(y);
}
void slv(int l,int r)
{
	// cout<<l<<" "<<r<<endl;
	if(l==1 && r==n)return ;
	if(l==1)
	{
		if(a[r+1]==0)return slv(l,r+1);
		if(r+1==n)
		{
			oper(0,n-2,n-1),oper(n-2,n-1,n);
			return ;
		}
		if(a[r+2]==0)
		{
			oper(0,r-1,r),oper(r-1,r,r+1);
			return slv(l,r+2);
		}
		if(r+2==n)
		{
			oper(n-1,n,n+1);
			return ;
		}
		if(a[r+3]==0)
		{
			oper(1,2,r),oper(r,r+1,r+2),oper(0,1,2);
			return slv(l,r+3);
		}
		else
		{
			oper(r+1,r+2,r+3);
			return slv(l,r+3);
		}
	}
	if(r==n)
	{
		if(a[l-1]==0)return slv(l-1,r);
		if(l-1==1)
		{
			oper(2,3,n+1),oper(1,2,3);
			return ;
		}
		if(a[l-2]==0)
		{
			oper(l,l+1,n+1),oper(l-1,l,l+1);
			return slv(l-2,r);
		}
		if(l-2==1)
		{
			oper(0,1,2);
			return ;
		}
		if(a[l-3]==0)
		{
			oper(l,n-1,n),oper(l-2,l-1,l),oper(n-1,n,n+1);
			return slv(l-3,r);
		}
		else
		{
			oper(l-3,l-2,l-1);
			return slv(l-3,r);
		}
	}
	if(a[l-1]==0)return slv(l-1,r);
	if(a[r+1]==0)return slv(l,r+1);
	if(l>2 && a[l-2]==1)
	{
		oper(l,r-1,r),oper(l-2,l-1,l),oper(r-1,r,r+1);
		return slv(l-2,r+1);
	}
	if(r<n-1 && a[r+2]==1)
	{
		oper(l,l+1,r),oper(l-1,l,l+1),oper(r,r+1,r+2);
		return slv(l-1,r+2);
	}
	int pos=0;
	for(int i=l-2;i>=1;i--)if(a[i]==1){pos=i;break;}
	if(pos)
	{
		oper(l,l+1,r),oper(l-1,l,l+1),oper(pos+1,pos+2,r-1),oper(pos,pos+1,pos+2),oper(r-1,r,r+1);
		return slv(pos,r+1);
	}
	for(int i=r+2;i<=n;i++)if(a[i]==1){pos=i;break;}
	if(pos)
	{
		oper(l,r-1,r),oper(r-1,r,r+1),oper(l+1,pos-2,pos-1),oper(l-1,l,l+1),oper(pos-2,pos-1,pos);
		return slv(l-1,pos);
	}
	oper(l,r-1,r),oper(r-1,r,r+1),slv(l+1,n);
}
int cntt;
void solve()
{
	ans.clear();
	scanf("%d",&n);
	for(int i=1;i<=n;i++)a[i]=getc();
	bool fl=0;
	for(int i=1;i<=n-2;i++)if(a[i]==a[i+1] && a[i]==a[i+2])
	{
		if(a[i])oper(i,i+1,i+2);
		slv(i,i+2),fl=1;
		break;
	}
	if(!fl)
	{
		if(a[1]==a[2])
		{
			if(a[1])
			{
				oper(0,1,2);
				slv(1,3);
			}
			else
			{
				if(n>=4 && a[4]==a[3])
				{
					oper(0,1,2),oper(0,3,4),oper(0,1,2);
					if(n>=5)slv(1,5);
				}
				else
				{
					oper(0,1,2),oper(1,2,3);
					if(n>=4)slv(1,4);
				}
			}
		}
		else if(a[n-1]==a[n])
		{
			if(a[n])
			{
				oper(n-1,n,n+1);
				slv(n-2,n);
			}
			else
			{
				if(n>=4 && a[n-3]==a[n-2])
				{
					oper(n-1,n,n+1),oper(n-3,n-2,n+1),oper(n-1,n,n+1);
					if(n>=5)slv(n-4,n);
				}
				else
				{
					oper(n-1,n,n+1),oper(n-2,n-1,n);
					if(n>=4)slv(n-3,n);
				}
			}
		}
		else{printf("-1\n");return ;}
	}
	assert(ans.size()<=n-1);
	printf("%d\n",(int)ans.size());
	reverse(ans.begin(),ans.end());
	for(auto i:ans)printf("%d ",i);printf("\n");
}
int main()
{
	// freopen(".in","r",stdin);
	scanf("%d",&T);
	while(T--)solve();
	return 0;
}