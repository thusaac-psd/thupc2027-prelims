#include<bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#define __int128 long long
#endif
int main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        vector<long long>a(n);
        long long g=0,s=0;
        for(int x=0;x<n;x++)
        cin>>a[x],g=__gcd(a[x],g);
        auto chk=[&](long long v)
        {
            while(v%2==0)v/=2;
            while(v%3==0)v/=3;
            return v==1;
        };
        map<long long,int>mp;
        for(int x=0;x<n;x++)
        {
            a[x]/=g;
            s+=a[x];
            mp[a[x]]++;
            if(!chk(a[x])){cout<<"No"<<endl;goto fl;}
        }
        if(!chk(s)){cout<<"No"<<endl;continue;}
        for(auto [x,y]:mp)
        if(s%x!=0||!chk(s/x)){cout<<"No"<<endl;goto fl;}
        goto succ;
        fl:continue;
        succ:;
        int v2=0,v3=0;
        {
            long long v=s;
            while(v%2==0)v/=2,v2++;
            while(v%3==0)v/=3,v3++;
        }
        vector<vector<long long>>c(v3+1,vector<long long>(v2+1));
        auto cv=c;
        map<long long,vector<int>>mpa;
        cv[0][0]=1;
        for(int x=0;x<=v3;x++)
        {
            if(x)cv[x][0]=cv[x-1][0]*3;
            for(int y=1;y<=v2;y++)
            cv[x][y]=cv[x][y-1]*2;
        }
        for(auto [x,y]:mp)
        {
            int v2=0,v3=0;
            long long v=x;
            while(v%2==0)v/=2,v2++;
            while(v%3==0)v/=3,v3++;
            c[v3][v2]+=y;
        }
        vector<tuple<int,int,int,int>>op;
        c[v3][v2]-=1;
        long long cs=0;
        for(int x=v3;x>=0;x--)
        {
            for(int y=0;y<=v2;y++)
            {
                if(c[x][y]>0)
                {
                    if(y==v2){cout<<"no"<<endl;goto fl2;}
                    long long tm=(c[x][y]+1)/2;
                    cs+=tm;
                    op.emplace_back(2,x,y,tm),c[x][y]-=2*tm,c[x][y+1]+=tm;
                }
                if(c[x][y]<0)
                {
                    if(x==0){cout<<"no"<<endl;goto fl2;}
                    cs+=-c[x][y];
                    op.emplace_back(3,x-1,y,-c[x][y]),c[x-1][y]-=3*-c[x][y],c[x][y]=0;
                }
                if(cs>n){cout<<"no"<<endl;goto fl2;}
            }
        }
        cout<<"Yes"<<endl<<cs<<endl;
        for(int x=0;x<n;x++)
        mpa[a[x]].emplace_back(x+1);
        sort(op.begin(),op.end(),[&](auto a,auto b){return get<1>(a)!=get<1>(b)?get<1>(a)>get<1>(b):get<2>(a)>get<2>(b);});
        while(!op.empty())
        {
            auto [v,x,y,tm]=op.back();
            op.pop_back();
            while(tm--)
            {
                cout<<v<<' ';
                if(v==2)
                {
                    long long nva=cv[x][y];
                    auto v1=mpa[nva].back();
                    mpa[nva].pop_back();
                    auto v2=mpa[nva].back();
                    mpa[nva].pop_back();
                    cout<<v1<<' '<<v2<<endl;
                    mpa[2*nva].emplace_back(min(v1,v2));
                }
                else
                {
                    long long nva=cv[x][y];
                    auto v1=mpa[nva].back();
                    mpa[nva].pop_back();
                    auto v2=mpa[nva].back();
                    mpa[nva].pop_back();
                    auto v3=mpa[nva].back();
                    mpa[nva].pop_back();
                    cout<<v1<<' '<<v2<<' '<<v3<<endl;
                    mpa[3*nva].emplace_back(min({v1,v2,v3}));
                }
            }
        }
        fl2:;
    }
}