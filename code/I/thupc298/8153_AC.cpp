#include<bits/stdc++.h>
#define ll long long
#define stg string
#define Cn const
using namespace std;
long long read() {
    long long r=0,flag=1;char c = getchar();
    while(c<'0'||c>'9') {if(c=='-') flag=-1;c=getchar();}
    while(c<='9'&&c>='0') {r=(r<<1)+(r<<3)+(c-'0');c=getchar();}
    return r*flag;
}
long long a,b,c,d,e,f;
long long u,v,w,x,y,z;
struct node {
    ll x,y;
    ll tn() {if(y==0) return 1e18;return x/y;};
    pair<ll,ll> hs() {return make_pair(x*133+y,x*173+y);}
    ll dis(node &o) {return (o.x-x)*(o.x-x)+(o.y-y)*(o.y-y);}
    node operator *(Cn ll p) Cn {
        return {x*p,y*p};
    }
    node operator /(Cn ll p) Cn {
        return {x/p,y/p};
    }
    node operator +(Cn node p) Cn {
        return {x+p.x,y+p.y};
    }
    node operator -(Cn node p) Cn {
        return {x-p.x,y-p.y};
    }
    node operator -() Cn {
        return {-x,-y};
    }
    bool operator <(Cn node p) Cn {
        return (x==p.x)?(y<p.y):(x<p.x);
    }
    bool operator ==(Cn node p) Cn {
        return (x==p.x)&&(y==p.y);
    }
} P[10],Q[10],X[10],Y[10],G0,p,q;
struct tp {
    node dot[10];
    bool operator <(Cn tp p) Cn {
        if(dot[1]==p.dot[1]) {
            if(dot[2]==p.dot[2]) return dot[3]<p.dot[3];
            else return dot[2]<p.dot[2];
        } else return dot[1]<p.dot[1];
    }
};
struct syz {
    long long dat[10];
};
signed main() {
    long long T=read();
    while(T--) {
        cin>>a>>b>>c>>d>>e>>f;
        P[1]={a,b};P[2]={c,d};P[3]={e,f};
        cin>>u>>v>>w>>x>>y>>z;
        Q[1]={u,v};Q[2]={w,x};Q[3]={y,z};
        G0=(P[1]+P[2]+P[3]);
        for(long long i=1;i<=3;i++) X[i]=P[i]*3-G0;
        // if(X[1].tn()==X[2].tn()) {
        //     swap(X[2],X[3]);
        //     swap(P[2],P[3]);
        //     swap(Q[2],Q[3]);
        // }
        p=X[1],q=X[2];
        //cout<<p.x<<" "<<p.y<<endl;
        //cout<<q.x<<" "<<q.y<<endl;
        ll D=p.x*q.y-p.y*q.x;
        //cout<<D<<endl;
        map<tp,long long> mp;vector<tp> sta;
        vector<syz> vec;vector<tp> del;
        tp st;
        st.dot[1]=X[1],st.dot[2]=X[2],st.dot[3]=X[3];
        mp[st]=0;sta.push_back(st);
        for(long long id=0;id<sta.size();id++) {
            //cout<<id<<endl;
            tp nw=sta[id];
            syz pos;tp nxt;
            for(long long i=1;i<=3;i++) {
                long long j=(i+1)%3+1,k=i%3+1;
                tp nx;
                nx.dot[i]=-nw.dot[i];nx.dot[j]=-nw.dot[k];nx.dot[k]=-nw.dot[j];
                if(!mp.count(nx)) {
                    mp[nx]=sta.size();
                    sta.push_back(nx);
                }
                pos.dat[i]=mp[nx];
                node w=-nw.dot[i];
                ll un=w.x*q.y-w.y*q.x,vn=p.x*w.y-p.y*w.x;
                nxt.dot[i]={un/D,vn/D};
            }
            vec.push_back(pos);
            del.push_back(nxt);
        }
        long long n=sta.size();
        vector<vector<vector<long long>>> vis(n,vector<vector<long long>>(3,vector<long long>(3,0)));
        queue<tuple<long long,long long,long long>> que;
        vis[0][0][0]=1;
        que.push({0,0,0});
        while(!que.empty()) {
            auto [id,ru,rv]=que.front();que.pop();
            for(long long i=1;i<=3;i++) {
                long long nid=vec[id].dat[i];
                ll du=del[id].dot[i].x,dv=del[id].dot[i].y;
                ll nu=((du+ru)%3+3)%3,nv=((dv+rv)%3+3)%3;
                if(!vis[nid][nu][nv]) {
                    vis[nid][nu][nv]=1;
                    que.push({nid,nu,nv});
                }
            }
        }
        Y[1]=Q[1]*2-Q[2]-Q[3];
        Y[2]=Q[2]*2-Q[1]-Q[3];
        Y[3]=Q[3]*2-Q[1]-Q[2];
        tp tg;
        tg.dot[1]=Y[1];tg.dot[2]=Y[2];tg.dot[3]=Y[3];
        if(!mp.count(tg)) {
            cout<<"No"<<endl;
            continue;
        }
        ll aid=mp[tg];
        node S1=P[1]+P[2]+P[3],S2=Q[1]+Q[2]+Q[3];
        node ch=S2-S1;
        ll au=ch.x*q.y-ch.y*q.x;
        ll av=ch.y*p.x-ch.x*p.y;
        if(au%D!=0||av%D!=0) {
            cout<<"No"<<endl;
            continue;
        }
        ll uu=au/D,vv=av/D;
        uu=((uu%3)+3)%3,vv=((vv%3)+3)%3;
        if(vis[aid][uu][vv]) cout<<"Yes";
        else cout<<"No";
        cout<<endl;
    }
}