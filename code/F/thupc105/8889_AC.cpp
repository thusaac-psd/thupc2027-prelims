#include<bits/stdc++.h>
#define int long long
using namespace std;

int T,n,a[200001],x[200001],y[200001],cnt[71][71],t1[71][71],t2[71][71],tot[71],u[71],v[71],X,Y,s,flag;
vector<int>vec[71][71];
vector<array<int,3>>ans;

signed main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>T;
    while(T--)
    {
        cin>>n;
        s=0;
        flag=0;
        for(int i=1;i<=n;i++)
            cin>>a[i],
            s+=a[i];
        X=Y=0;
        for(int i=1;i<=n;i++)
        {
            x[i]=y[i]=0;
            if(s%a[i])
            {
                flag=1;
                break;
            }
            int t=s/a[i];
            while(t%2==0)
                ++x[i],
                t/=2;
            while(t%3==0)
                ++y[i],
                t/=3;
            X=max(X,x[i]);
            Y=max(Y,y[i]);
            if(t!=1)
            {
                flag=1;
                break;
            }
        }
        if(flag)
        {
            cout<<"No\n";
            continue;
        }
        for(int i=0;i<=X+1;i++)
            for(int j=0;j<=Y+1;j++)
                vec[i][j].clear(),
                t1[i][j]=t2[i][j]=0;
        for(int i=1;i<=n;i++)
            vec[x[i]][y[i]].push_back(i);
        for(int i=0;i<=X;i++)
            for(int j=0;j<=Y;j++)
                cnt[i][j]=vec[i][j].size();
        for(int j=Y;j>=1;j--)
        {
            for(int i=0;i<=X;i++)
                u[i]=v[i]=0,
                tot[i]=cnt[i][j]+t2[i][j+1];
            for(int i=0;i<=X;i++)
                u[i+1]=((2*u[i]-tot[i])%3+3)%3,
                v[i+1]=max(0ll,2*v[i]-(tot[i]+u[i+1]-2*u[i])/3);
            if(u[X+1]||v[X+1])
            {
                flag=1;
                break;
            }
            for(int i=0;i<=X;i++)
                t1[i][j]=u[i]+3*v[i],
                t2[i][j]=(tot[i]+u[i+1]-2*u[i])/3+v[i+1]-2*v[i];
        }
        for(int i=X;i>=1;i--)
            t1[i][0]=cnt[i][0]+t2[i][1]+t1[i+1][0],
            flag|=t1[i][0]&1,
            t1[i][0]>>=1;
        t1[0][0]=cnt[0][0]+t2[0][1]+t1[1][0];
        if(flag||t1[0][0]!=1)
        {
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        ans.clear();
        for(int i=X+Y;i>=1;i--)
            for(int j=max(0ll,i-Y);j<=i&&j<=X;j++)
            {
                int k=i-j;
                while(t1[j][k]--)
                {
                    int x=vec[j][k].back();
                    vec[j][k].pop_back();
                    int y=vec[j][k].back();
                    vec[j][k].pop_back();
                    ans.push_back({x,y,0});
                    vec[j-1][k].push_back(min(x,y));
                }
                while(t2[j][k]--)
                {
                    int x=vec[j][k].back();
                    vec[j][k].pop_back();
                    int y=vec[j][k].back();
                    vec[j][k].pop_back();
                    int z=vec[j][k].back();
                    vec[j][k].pop_back();
                    ans.push_back({x,y,z});
                    vec[j][k-1].push_back(min({x,y,z}));
                }
            }
        cout<<ans.size()<<"\n";
        for(auto&[x,y,z]:ans)
            if(z)
                cout<<"3 "<<x<<' '<<y<<" "<<z<<"\n";
            else
                cout<<"2 "<<x<<' '<<y<<"\n"; 
    }
}