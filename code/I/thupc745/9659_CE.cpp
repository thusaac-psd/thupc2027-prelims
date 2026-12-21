#include <bits/stdc++.h>
using namespace std;
struct pt{
    long long x,y;
    pt operator-(pt o){
        pt r;
        r.x=x-o.x;
        r.y=y-o.y;
        return r;
    }
    bool operator<(pt o){
        if(x!=o.x){
            return x<o.x;
        }
        return y<o.y;
    }
    bool operator==(pt o){
        return x==o.x&&y==o.y;
    }
};
long long cr(pt a,pt b){
    return a.x*b.y-a.y*b.x;
}
bool sv(){
    pt p1,p2,p3;
    pt q1,q2,q3;
    cin>>p1.x>>p1.y>>p2.x>>p2.y>>p3.x>>p3.y;
    cin>>q1.x>>q1.y>>q2.x>>q2.y>>q3.x>>q3.y;
    array<pt,3> ep;
    array<pt,3> eq;
    ep[0]=p2-p3;
    ep[1]=p3-p1;
    ep[2]=p1-p2;
    eq[0]=q2-q3;
    eq[1]=q3-q1;
    eq[2]=q1-q2;
    sort(ep.begin(),ep.end());
    sort(eq.begin(),eq.end());
    if(!(ep==eq)){
        return 0;
    }
    pt e1=p2-p1;
    pt e2=p3-p1;
    pt d=q1-p1;
    long long dd=cr(e1,e2);
    long long na=cr(d,e2);
    long long nb=cr(e1,d);
    if(na%dd!=0||nb%dd!=0){
        return 0;
    }
    long long a=na/dd;
    long long b=nb/dd;
    bool r=0;
    if((a%3-b%3)%3==0){
        r=1;
    }
    return r;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if(!(cin>>t)){
        return 0;
    }
    while(t--){
        if(sv()){
            cout<<"Yes"<<endl;
        }else{
            cout<<"No"<<endl;
        }
    }
    return 0;
}