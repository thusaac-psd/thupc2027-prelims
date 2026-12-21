#include<bits/stdc++.h>
using namespace std;
const int N=200005;
int _,n;
long long a[N];
struct node
{
    int i,j,k;
};
vector<node>ans;
map<long long,int>mp;
vector<int> nm[64][64];
int calc(int x,int y)
{
    if(x<0||y<0)return -1;
    if(nm[x][y].size())
    {
        int tmp=nm[x][y].back();
        nm[x][y].pop_back();
        return tmp;
    }
    int mxx=-1,mxy=-1;
    for(int a=0;a<=x;a++)
    {
        for(int b=0;b<=y;b++)
        {
            if(nm[a][b].size())
            {
                mxx=max(mxx,a);
                mxy=max(mxy,b);
            }
        }
    }
    if(mxx<x)
    {
        int xx=calc(x-1,y);
        if(xx==-1)return -1;
        int yy=calc(x-1,y);
        if(xx==-1||yy==-1)return -1;
        ans.push_back({xx,yy,-1});
        return min({xx,yy});
    }
    else if(mxy<y)
    {
        int xx=calc(x,y-1);
        if(xx==-1)return -1;
        int yy=calc(x,y-1);
        if(yy==-1)return -1;
        int zz=calc(x,y-1);
        if(xx==-1||yy==-1||zz==-1)return -1;
        ans.push_back({xx,yy,zz});
        return min({xx,yy,zz});
    }
    else
    {
        int xx=calc(x-1,y);
        if(xx==-1)return -1;
        int yy=calc(x-1,y);
        if(xx==-1||yy==-1)return -1;
        ans.push_back({xx,yy,-1});
        return min({xx,yy});
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>_;
    while(_--)
    {
        
        ans.clear();
        mp.clear();
        cin>>n;
        long long sum=0;
        for(int i=0;i<=61;i++)
        {
            for(int j=0;j<=61;j++)
            {
                nm[i][j].clear();
            }
        }
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            sum+=a[i];
        }
        bool tg=1;
        for(int i=1;i<=n;i++)
        {
            if(sum%a[i]!=0)tg=0;
            
        }
        if(tg==0)
        {
            cout<<"No\n";
            continue;
        }
        int numa=0,numb=0;
        long long val=1;
        while(sum%2==0)
        {
            sum/=2;
            numa++;
        }
        while(sum%3==0)
        {
            sum/=3;
            numb++;
        }
        for(int i=1;i<=n;i++)
        {
            if(a[i]%sum!=0)
            {
                tg=0;
                break;
            }
            a[i]/=sum;
            int aa=0,bb=0;
            while(a[i]%2==0)
            {
                a[i]/=2;
                aa++;
            }
            while(a[i]%3==0)
            {
                a[i]/=3;
                bb++;
            }
            nm[aa][bb].push_back(i);
        }
        if(tg==0)
        {
            cout<<"No\n";
            continue;
        }
        ans.clear();
        if(calc(numa,numb)!=-1)
        {

            cout<<"Yes\n";
            cout<<ans.size()<<'\n';
            for(auto x:ans)
            {
                if(x.k==-1)
                {
                    if(x.i>x.j)swap(x.i,x.j);
                    cout<<2<<' '<<x.i<<' '<<x.j<<'\n';
                }
                else
                {
                    if(x.i>x.j)swap(x.i,x.j);
                    if(x.j>x.k)swap(x.j,x.k);
                    if(x.i>x.j)swap(x.i,x.j);
                    if(x.j>x.k)swap(x.j,x.k);
                    if(x.i>x.j)swap(x.i,x.j);
                    if(x.j>x.k)swap(x.j,x.k);
                    cout<<3<<' '<<x.i<<' '<<x.j<<' '<<x.k<<'\n';
                }
            }
        }
        else cout<<"No\n";
    }
}