#include<bits/stdc++.h>
#define LL long long

using namespace std;
LL a[200005];
int t,n,cnt;
LL minn,sum;
int ans[200005][5];
map <LL,int>m;
bool f;
struct node
{
LL p;
int id;
};
struct compare {
    bool operator()(node a,node b) 
	{
        if(a.p!=b.p) return a.p>b.p; 
        return a.id>b.id;
    }
};
priority_queue<node, vector<node>,compare> h;
void init1()
{
	for(int i=1;i<=n;i++) m[a[i]]--;
} 
void init2()
{
	while(!h.empty())
	{
	node x=h.top();
	h.pop();
	m[x.p]--;
	}
} 
void add2(LL p,LL id)
{
cnt++;
ans[cnt][1]=2;
ans[cnt][2]=id;
node x=h.top();
ans[cnt][3]=x.id;
h.pop();
x.p=p*2;
x.id=id;
h.push(x);
m[p*2]++;
m[p]--;
}
void add3(LL p,LL id)
{
cnt++;
ans[cnt][1]=3;
ans[cnt][2]=id;
node x=h.top();
ans[cnt][3]=x.id;
h.pop();
x=h.top();
ans[cnt][4]=x.id;
h.pop();
x.p=p*3;
x.id=id;
h.push(x);
m[p*3]++;
m[p]-=2;
}

int main()
{
	cin>>t;
	while(t--)
	{
	cin>>n;
	minn=0;
	sum=0;
	f=0;
	cnt=0;
		for(int i=1;i<=n;i++)
		{
		cin>>a[i];
		m[a[i]]++;
		minn=min(minn,a[i]);
		sum+=a[i];
		}
		for(int i=1;i<=n;i++)
		{
			if(sum%a[i]!=0 || ((sum/a[i])%2!=0 && (sum/a[i])%3!=0)) 
			{
			cout<<"NO"<<endl;
			init1();
			f=1;
			break;
			}
		}
		if(f) continue;
		for(int i=1;i<=n;i++) h.push((node){a[i],i});
		while(!h.empty())
		{
		node x=h.top();
			if(x.p==sum)
			{
			cout<<"YES"<<endl<<cnt<<endl;
				for(int i=1;i<=cnt;i++) 
				{
				cout<<ans[i][1]<<" ";
					for(int j=1;j<=ans[i][1];j++)
					{
					cout<<ans[i][j+1]<<" "; 
					}
				cout<<endl; 
				}
			break;
			}
			if(m[x.p]==1) 
			{
			cout<<"NO"<<endl;
			init2();
			f=1;
			break;
			}
			if((sum/x.p)%2!=0)
			{
				if(m[x.p]%3!=0)
				{
				cout<<"NO"<<endl;
				init2();
				f=1;
				break;
				}
				while(m[x.p]>=3) 
				{
				x=h.top();
				h.pop();
				m[x.p]--;
				add3(x.p,x.id);
				}
			}
			else if((sum/x.p)%3!=0)
			{
				if(m[x.p]%2!=0)
				{
				cout<<"NO"<<endl;
				init2();
				f=1;
				break;
				}
				while(m[x.p]>=2) 
				{
				x=h.top();
				h.pop();
				m[x.p]--;
				add2(x.p,x.id);
				}
			}
			else 
			{
				if(m[x.p]%3!=0 && m[2*x.p]==0)
				{
					if(m[x.p]<4) 
					{
					cout<<"NO"<<endl;
					init2();
					f=1;
					break;
					}
				x=h.top();
				h.pop();
				m[x.p]--;
				add2(x.p,x.id);
				x=h.top();
				h.pop();
				m[x.p]--;
				add2(x.p,x.id);	
				}
				while(m[x.p]%3!=0)
				{
					if(m[x.p]<2)
					{
					cout<<"NO"<<endl;
					init2();
					f=1;
					break;
					}
				x=h.top();
				h.pop();
				m[x.p]--;
				add2(x.p,x.id);
				}
				while(m[x.p]>0)
				{
				x=h.top();
				h.pop();
				m[x.p]--;
				add3(x.p,x.id);
				}
			}
			if(f) break;
		}
	} 
    return 0;
}