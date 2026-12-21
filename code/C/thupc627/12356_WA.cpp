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
int n,q,c[1008617],t[1008617];
vector<int> ac,at;
struct nd{
	int n;
	vector<int> bit;
	nd(int n):n(n),bit(n+1,0){
	}
	void add(int x,int v)
	{
		for(;x<=n;x+=(x&-x))bit[x]+=v;
	}
	int ask(int x)
	{
		int sum=0;
		for(;x>0;x-=(x&-x))sum+=bit[x];
		return sum;
	}
};
nd* ndt;
struct segmentree{
	struct node{
		multiset<int> ts;
	};
	vector<node> tree;
	int n;
	segmentree(int n):n(n),tree(4*n){
	}
	void build(int nd,int l,int r)
	{
		if(l==r)return;
		int mid=l+r>>1;
		build(nd*2,l,mid);
		build(nd*2+1,mid+1,r);
	}
	void add(int nd,int l,int r,int pos,int val)
	{
		tree[nd].ts.insert(val);
		if(l==r)return;
		int mid=l+r>>1;
		if(pos<=mid)add(nd*2,l,mid,pos,val);
		else add(nd*2+1,mid+1,r,pos,val);
	}
	void remove(int nd,int l,int r,int pos,int val)
	{
		tree[nd].ts.erase(tree[nd].ts.find(val));
		if(l==r)return;
		int mid=l+r>>1;
		if(pos<=mid)add(nd*2,l,mid,pos,val);
		else add(nd*2+1,mid+1,r,pos,val);
	}
	int awake(int nd,int T)
	{
		return tree[nd].ts.size()-distance(tree[nd].ts.begin(),tree[nd].ts.upper_bound(T));
	}
	int dfs(int nd,int l,int r,int S,int T)
	{
		if(l==r)
		{
			if(ac[l]<=S)return S+awake(nd,T);
			else return S;
		}
		int mid=l+r>>1;
		int cleft=awake(nd*2,T);
		if(ac[mid]<=S+cleft)return dfs(nd*2+1,mid+1,r,S+cleft,T);
		else return dfs(nd*2,l,mid,S,T);
	}
};
segmentree* seg;
void solve()
{
	vector<int> cval,tval;
	for(int i=1;i<=n;i++)
	{
		cval.push_back(c[i]);
		if(t[i]>=0)tval.push_back(t[i]);
	}
	vector<tuple<int,int,int> > qu;
	for(int i=1;i<=q;i++)
	{
		int id,nc,nt;
		cin>>id>>nc>>nt;
		qu.emplace_back(id,nc,nt);
		cval.push_back(nc);
		if(nt>=0)tval.push_back(nt); 
	}
	sort(cval.begin(),cval.end());
	cval.erase(unique(cval.begin(),cval.end()),cval.end());
	sort(tval.begin(),tval.end());
	tval.erase(unique(tval.begin(),tval.end()),tval.end());
	vector<int> pt=tval;
	pt.push_back(0);
	sort(pt.begin(),pt.end());
	pt.erase(unique(pt.begin(),pt.end()),pt.end());
	ac=cval;
	int M=ac.size();
	int tc=tval.size();
	auto cidx=[&](int val)
	{
		return lower_bound(ac.begin(),ac.end(),val)-ac.begin()+1;
	};
	auto tidx=[&](int val)
	{
		return lower_bound(tval.begin(),tval.end(),val)-tval.begin()+1;
	};
	seg=new segmentree(M);
	ndt=new nd(tc);
	for(int i=1;i<=n;i++)
	{
		seg->add(1,1,M,cidx(c[i]),t[i]);
		if(t[i]>=0)ndt->add(tidx(t[i]),1);
	}
	auto check=[&](int T)->bool{
		int S=0;
		if(T>=0&&tc>0)
		{
			int idx=upper_bound(tval.begin(),tval.end(),T)-tval.begin();
			S=ndt->ask(idx);
		}
		int fs=seg->dfs(1,1,M,S,T);
		return fs==n;
	};
	auto getans=[&]()->int{
		if(pt.empty())return -1;
		if(!check(pt.back()))return -1;
		int l=0,r=pt.size()-1;
		int ans=-1;
		while(l<=r)
		{
			int mid=l+r>>1;
			if(check(pt[mid]))
			{
				ans=pt[mid];
				r=mid-1;
			}
			else
			{
				l=mid+1;
			}
		}
		return ans;
	};
	cout<<getans()<<'\n';
	for(int i=0;i<q;i++)
	{
		int id=get<0>(qu[i]);
		int nc=get<1>(qu[i]);
		int nt=get<2>(qu[i]);
		seg->remove(1,1,M,cidx(t[id]),-1);
		c[id]=nc;
		t[id]=nt;
		seg->add(1,1,M,cidx(c[id]),t[id]);
		if(t[id]>=0)ndt->add(tidx(t[id]),1);
		cout<<getans()<<'\n';
	}
}
signed main()
{
	cin>>n>>q;
	for(int i=1;i<=n;i++)cin>>c[i]>>t[i];
	solve();
	return 0;
}
