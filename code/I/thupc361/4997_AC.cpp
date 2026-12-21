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
        int x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3;
        cin>>x1>>y1>>x2>>y2>>x3>>y3>>u1>>v1>>u2>>v2>>u3>>v3;
        {
            pair<int,int>ve1[3]={{x1-x2,y1-y2},{x2-x3,y2-y3},{x3-x1,y3-y1}};
            pair<int,int>ve2[3]={{u1-u2,v1-v2},{u2-u3,v2-v3},{u3-u1,v3-v1}};
            sort(ve1,ve1+3),sort(ve2,ve2+3);
            if(ve1[0]!=ve2[0]||ve1[1]!=ve2[1]||ve1[2]!=ve2[2]){cout<<"No"<<endl;continue;}
        }
        x2-=x1,x3-=x1,u1-=x1,u2-=x1,u3-=x1;
        y2-=y1,y3-=y1,v1-=y1,v2-=y1,v3-=y1;
        if((1ll*u1*y2-1ll*v1*x2)%(1ll*x3*y2-1ll*x2*y3)!=0){cout<<"NO"<<endl;continue;}
        __int128 b1=(1ll*u1*y2-1ll*v1*x2)/(1ll*x3*y2-1ll*x2*y3);
        if((1ll*v1*x3-1ll*u1*y3)%(1ll*x3*y2-1ll*x2*y3)!=0){cout<<"NO"<<endl;continue;}
        __int128 a1=(1ll*v1*x3-1ll*u1*y3)/(1ll*x3*y2-1ll*x2*y3);
        if((1ll*u2*y2-1ll*v2*x2)%(1ll*x3*y2-1ll*x2*y3)!=0){cout<<"NO"<<endl;continue;}
        __int128 b2=(1ll*u2*y2-1ll*v2*x2)/(1ll*x3*y2-1ll*x2*y3);
        if((1ll*v2*x3-1ll*u2*y3)%(1ll*x3*y2-1ll*x2*y3)!=0){cout<<"NO"<<endl;continue;}
        __int128 a2=(1ll*v2*x3-1ll*u2*y3)/(1ll*x3*y2-1ll*x2*y3);
        if((1ll*u3*y2-1ll*v3*x2)%(1ll*x3*y2-1ll*x2*y3)!=0){cout<<"NO"<<endl;continue;}
        __int128 b3=(1ll*u3*y2-1ll*v3*x2)/(1ll*x3*y2-1ll*x2*y3);
        if((1ll*v3*x3-1ll*u3*y3)%(1ll*x3*y2-1ll*x2*y3)!=0){cout<<"NO"<<endl;continue;}
        __int128 a3=(1ll*v3*x3-1ll*u3*y3)/(1ll*x3*y2-1ll*x2*y3);
        int m[3]={((a1-b1)%3+3)%3,((a2-b2)%3+3)%3,((a3-b3)%3+3)%3};
        // sort(m,m+3);
        // cerr<<a1<<','<<b1<<','<<a2<<','<<b2<<','<<a3<<','<<b3<<','<<m[0]<<','<<m[1]<<','<<m[2]<<endl;
        if(m[0]==0&&m[1]==1&&m[2]==2){cout<<"Yes"<<endl;}
        else cout<<"nO"<<endl;
    }
}