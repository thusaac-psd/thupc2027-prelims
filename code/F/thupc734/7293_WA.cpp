#include<bits/stdc++.h>
using namespace std;
struct node{
	int sz;
	long long x,y,z;
}b[200005];
int T,n,tot;
long long a[200005];
map<long long,deque<int>> q;
int main()
{
	cin>>T;
    while(T--)
	{
        cin>>n;
        for(int i=1;i<=n;i++) cin>>a[i];
        q.clear();
        tot=0;
        for(int i=1;i<=n;i++) q[a[i]].push_back(i);
        bool ok=true;
        while(q.size())
		{
			int ct=(*q.begin()).second.size();
			long long hd=(*q.begin()).first;
			deque<int> ti=(*q.begin()).second;
			if(ct==1)
			{
				if(q.size()>1) ok=false;
				break;
			}
			if(ct%3==0)
			{
				for(int i=1;i<=ct/3;i++)
				{
					q[hd*3].push_back(ti.front());
					b[++tot].sz=3;
					b[tot].x=ti.front();
					ti.pop_front();
					b[tot].y=ti.front();
					ti.pop_front();
					b[tot].z=ti.front();
					ti.pop_front();
				}
			}
			if(ct%3==1)
			{
				ct-=4;
				q[hd*2].push_back(ti.front());
				b[++tot].sz=2;
				b[tot].x=ti.front();
				ti.pop_front();
				b[tot].y=ti.front();
				ti.pop_front();
				q[hd*2].push_back(ti.front());
				b[++tot].sz=2;
				b[tot].x=ti.front();
				ti.pop_front();
				b[tot].y=ti.front();
				ti.pop_front();
				for(int i=1;i<=ct/3;i++)
				{
					q[hd*3].push_back(ti.front());
					b[++tot].sz=3;
					b[tot].x=ti.front();
					ti.pop_front();
					b[tot].y=ti.front();
					ti.pop_front();
					b[tot].z=ti.front();
					ti.pop_front();
				}
			}
			if(ct%3==2)
			{
				ct-=2;
				q[hd*2].push_back(ti.front());
				b[++tot].sz=2;
				b[tot].x=ti.front();
				ti.pop_front();
				b[tot].y=ti.front();
				ti.pop_front();
				for(int i=1;i<=ct/3;i++)
				{
					q[hd*3].push_back(ti.front());
					b[++tot].sz=3;
					b[tot].x=ti.front();
					ti.pop_front();
					b[tot].y=ti.front();
					ti.pop_front();
					b[tot].z=ti.front();
					ti.pop_front();
				}
			}
			q.erase(q.begin());
		} 
        if(ok) 
		{
			cout<<"Yes\n";
			for(int i=1;i<=tot;i++)
			{
				cout<<b[i].sz<<" "<<b[i].x<<" "<<b[i].y;
				if(b[i].sz==2) cout<<"\n";
				else cout<<" "<<b[i].z<<"\n";
			}
		}
        else 
		{
			cout<<"No\n";
		}
    }
    return 0;
}
