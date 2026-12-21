#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,p[6],q[6];
int m3(int x){
    return (x%3+3)%3;
}
int Q(int a,int b,int c){
    return a*a+b*b+c*c-a*b-b*c-c*a;
}
int gc(int a,int b,int c){
    return __gcd(abs(a),__gcd(abs(b),abs(c)));
}
struct Node{
    int a[6];
    bool operator<(const Node&o)const{
        for(int i=0;i<6;i++)
            if(a[i]!=o.a[i])
                return a[i]<o.a[i];
        return 0;
    }
};
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--){
        for(int i=0;i<6;i++)cin>>p[i];
        for(int i=0;i<6;i++)cin>>q[i];
        if(Q(p[0],p[2],p[4])!=Q(q[0],q[2],q[4])||Q(p[1],p[3],p[5])!=Q(q[1],q[3],q[5])){
            cout<<"No\n";
            continue;
        }
        if(gc(p[0],p[2],p[4])!=gc(q[0],q[2],q[4])||gc(p[1],p[3],p[5])!=gc(q[1],q[3],q[5])){
            cout<<"No\n";
            continue;
        }
        Node st,ed;
        for(int i=0;i<6;i++)st.a[i]=m3(p[i]),ed.a[i]=m3(q[i]);
        queue<Node>qu;
        set<Node>vis;
        qu.push(st);
        vis.insert(st);
        int f=0;
        while(!qu.empty()){
            Node u=qu.front();qu.pop();
            if(!(u<ed)&&!(ed<u)){
                f=1;break;
            }
            Node v1={m3(-u.a[0]+u.a[2]+u.a[4]),m3(-u.a[1]+u.a[3]+u.a[5]),u.a[2],u.a[3],u.a[4],u.a[5]};
            if(!vis.count(v1)){
                vis.insert(v1);
                qu.push(v1);
            }
            Node v2={u.a[0],u.a[1],m3(u.a[0]-u.a[2]+u.a[4]),m3(u.a[1]-u.a[3]+u.a[5]),u.a[4],u.a[5]};
            if(!vis.count(v2)){
                vis.insert(v2);
                qu.push(v2);
            }
            Node v3={u.a[0],u.a[1],u.a[2],u.a[3],m3(u.a[0]+u.a[2]-u.a[4]),m3(u.a[1]+u.a[3]-u.a[5])};
            if(!vis.count(v3)){
                vis.insert(v3);
                qu.push(v3);
            }
        }
        cout<<(f?"Yes\n":"No\n");
    }
    return 0;
}