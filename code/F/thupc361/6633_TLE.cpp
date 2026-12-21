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
        if(!chk(s/x)){cout<<"No"<<endl;goto fl;}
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
        map<int,set<int>>mpa;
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
        vector<tuple<int,int,int>>op;
        c[v3][v2]=-1;
        for(int x=v3;x>=0;x--)
        {
            for(int y=0;y<=v2;y++)
            {
                if(c[x][y]>0)
                {
                    if(y==v2){cout<<"no"<<endl;goto fl2;}
                    while(c[x][y]>0)
                    op.emplace_back(2,x,y),c[x][y]-=2,c[x][y+1]+=1;
                }
                if(c[x][y]<0)
                {
                    if(x==0){cout<<"no"<<endl;goto fl2;}
                    op.emplace_back(3,x-1,y),c[x][y]+=1,c[x-1][y]-=3;
                }
            }
        }
        cout<<"Yes"<<endl;
        for(int x=0;x<n;x++)
        mpa[a[x]].insert(x+1);
        while(!op.empty())
        {
            auto [v,x,y]=op.back();
            op.pop_back();
            cout<<v<<' ';
            if(v==2)
            {
                long long nva=cv[x][y];
                auto it=mpa[nva].begin();
                int v0=*it;
                cout<<*it<<' ';
                it=mpa[nva].erase(it);
                cout<<*it<<endl;
                mpa[2*nva].insert(v0);
            }
            else
            {
                long long nva=cv[x][y];
                auto it=mpa[nva].begin();
                int v0=*it;
                cout<<*it<<' ';
                it=mpa[nva].erase(it);
                cout<<*it<<' ';
                it=mpa[nva].erase(it);
                cout<<*it<<endl;
                mpa[3*nva].insert(v0);
            }
        }
        fl2:;
    }
}