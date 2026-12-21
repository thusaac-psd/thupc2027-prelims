#include<bits/stdc++.h>
using namespace std;

int n,m;
int tr[1000009];
pair<int,int> q[100009];
int id[1000009];
int op[1000009];
string s;
void build(int u,int l,int r)
{
	if(r-l+1<=2)return;
	int mid=(l+r)>>1;
	int lr=mid,rl=mid+1;
	q[m]={(l+lr)/2+1,(rl+r)/2};
	id[u<<1]=m;
	id[u<<1|1]=m;
	op[u<<1]=1;
	op[u<<1|1]=0;
	m++;
	build(u<<1,l,mid);
	build(u<<1|1,mid+1,r);
	return;
}

int query(int u,int l,int r)
{
	if(l==r)return l;
	int mid=(l+r)>>1;
	if((op[u]^(s[id[u]]-'0'))==1)return query(u<<1,l,mid);
	else return query(u<<1|1,mid+1,r);
}

int main()
{
	cin>>n;
	q[0]={1,(1+n)/2};
	id[1]=0;
	op[1]=0;
	m++;
	build(1,1,n);
	cout<<m<<endl;
	for(int i=0;i<m;i++)
	{
		cout<<q[i].first<<" "<<q[i].second<<endl;
	}
	cin>>s;
	cout<<query(1,1,n)<<endl;
	
	return 0;
}