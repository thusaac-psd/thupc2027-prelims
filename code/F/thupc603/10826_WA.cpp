#include<iostream>
#include<queue>
#include<vector> 
#include<algorithm>
#define zym my_best_friend
#define int long long
using namespace std;
struct node
{
    long long x;
    int id;
};
struct op
{
    int d,a,b,c;
};
long long a[200001];
bool operator<(node x,node y)
{
    return x.x>y.x;
}
node tonode(int nx,int nid)
{
    node ret;
    ret.x=nx;
    ret.id=nid;
    return ret;
}
op toop(int nd,int na,int nb,int nc)
{
    op ret;
    ret.a=na;
    ret.b=nb;
    ret.c=nc;
    ret.d=nd;
    return ret;
}
signed main()
{
    int t;
    cin>>t;
    while(t--)
    {
        priority_queue<node>q;
        int n;
        cin>>n;
        long long sum=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            sum+=a[i]; 
            q.push(tonode(a[i],i));
        }
        bool flag=0;
        vector<op>ans;
        while(1)
        {
            //cout<<q.size()<<" "<<q.top().x<<endl;
            if(q.size()==1)
            {
                flag=1;
                cout<<"Yes"<<"\n"<<ans.size()<<'\n';
                for(int i=0;i<ans.size();i++)
                {
                    cout<<ans[i].d<<" "<<ans[i].a<<" "<<ans[i].b;
                    if(ans[i].c!=0)cout<<" "<<ans[i].c;
                    cout<<"\n";
                }
                break;
            }
            long long val=q.top().x;
            vector<int>v;
            while(q.size()>0&&q.top().x==val)
            {
                v.push_back(q.top().id);
                q.pop();
            }
            sort(v.begin(),v.end());
            if(v.size()==1)break; 
            int cur=0;
            if(v.size()%2==1)
            {
                if(sum%(val*3)!=0)break;
                ans.push_back(toop(3,v[0],v[1],v[2]));
                q.push(tonode(val*3,v[0]));
                cur=3;
            }
            if(cur==v.size())continue;
            if(sum%(val*2)==0)
            {
                while(cur<v.size())
                {
                    ans.push_back(toop(2,v[cur],v[cur+1],0));
                    q.push(tonode(2*val,v[cur]));
                    cur+=2;
                }
            }
            else
            {
                if(sum%(val*3)!=0||v.size()%3!=0)break;
                while(cur<v.size())
                {
                    ans.push_back(toop(3,v[cur],v[cur+1],v[cur+2]));
                    q.push(tonode(3*val,v[cur]));
                    cur+=3;
                }
            }
        }
        if(!flag)cout<<"No"<<"\n";
    }
    return 0;
}