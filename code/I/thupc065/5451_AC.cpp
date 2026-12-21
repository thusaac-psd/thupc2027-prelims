#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
long long T;
struct ab{
    long long x,y;
};
ab t1,t2;
long long t;
ab a[3],b[3];
int f(ab r){
    ab r1;
    r1.x=t1.x*r.x+t2.x*r.y;
    r1.y=t1.y*r.x+t2.y*r.y;
    if(abs(r1.x)%t!=0||abs(r1.y)%t!=0)return -1;
    r1.x/=t;
    r1.y/=t;
    long long res=r1.x+r1.y;
    res%=3;
    if(res<0)res+=3;
    return res;
}
long long dis(ab x,ab y){
    long long res=(x.x-y.x)*(x.x-y.x)+(x.y-y.y)*(x.y-y.y);
    return res;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--){
        for(int i=0;i<3;i++){
            cin>>a[i].x>>a[i].y;
        }
        for(int i=0;i<3;i++){
            cin>>b[i].x>>b[i].y;
        }
        vector<long long>v1,v2;
        for(int i=0;i<3;i++){
            for(int j=i+1;j<3;j++){
                v1.pb(dis(a[i],a[j]));
            }
        }
        for(int i=0;i<3;i++){
            for(int j=i+1;j<3;j++){
                v2.pb(dis(b[i],b[j]));
            }
        }
        sort(v1.begin(),v1.end());
        sort(v2.begin(),v2.end());
        ab qwq=a[0];
        for(int i=0;i<3;i++){
            a[i].x-=qwq.x;
            a[i].y-=qwq.y;
        }
        for(int i=0;i<3;i++){
            b[i].x-=qwq.x;
            b[i].y-=qwq.y;
        }
        t1.x=a[1].x-a[0].x;
        t1.y=a[1].y-a[0].y;
        t2.x=a[2].x-a[1].x;
        t2.y=a[2].y-a[1].y;
        t=t1.x*t2.y-t1.y*t2.x;
        swap(t1.x,t2.y);
        t1.y=-t1.y;
        t2.x=-t2.x;
        if(f(b[0])==0&&f(b[1])==1&&f(b[2])==2&&v1==v2){
            cout<<"Yes\n";
        }else{
            cout<<"No\n";
        }
    }
    return 0;
}
