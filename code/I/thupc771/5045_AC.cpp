#include<bits/stdc++.h>
using namespace std;
#define ll __int128
#define pii pair<ll,ll>
#define fi first 
#define se second
pii operator+(pii a,pii b){
    return make_pair(a.fi+b.fi,a.se+b.se);
}
pii operator-(pii a,pii b){
    return make_pair(a.fi-b.fi,a.se-b.se);
}
int chk(vector<pii> v1,vector<pii> v2,int t){
    if(t<0)return 0;
    int fl=1;
    for(int i=0;i<3;++i)
        if(v2[i]-v1[i]!=v2[0]-v1[0])
            fl=0;
    if(fl){
        pii vc1,vc2,d;
        vc1=v1[0]+v1[1]-v1[2]-v1[2];
        vc2=v1[1]+v1[2]-v1[0]-v1[0];
        d=v2[0]-v1[0];
        ll ds=vc1.fi*vc2.se-vc1.se*vc2.fi;
        if((d.fi*vc2.se-d.se*vc2.fi)%ds==0&&(d.fi*vc1.se-d.se*vc1.fi)%ds==0)
            return 1;
    }
    for(int i=0;i<3;++i){
        pii now=v1[0]+v1[1];
        now=now+v1[2];
        now=now-v1[i],now=now-v1[i];
        pii buf=v1[i];
        v1[i]=now;
        if(chk(v1,v2,t-1))
            return 1;
        v1[i]=buf;
    }
    return 0;
}
void slv(){
    vector<pii>v1,v2;
    for(int i=0;i<3;++i){
        int x,y;
        scanf("%d%d",&x,&y);
        v1.push_back(make_pair(x,y));
    }
    for(int i=0;i<3;++i){
        int x,y;
        scanf("%d%d",&x,&y);
        v2.push_back(make_pair(x,y));
    }
    if(chk(v1,v2,2))puts("Yes");
    else puts("No");
}
int main(){
    int t;cin>>t;
    while(t--)slv();
    return 0;
}