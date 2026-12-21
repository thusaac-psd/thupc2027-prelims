using namespace std;
# include<bits/stdc++.h>
# define int long long
struct aqua{
    int x,y;
    friend aqua operator -(aqua a,aqua b){
        return {a.x-b.x,a.y-b.y};
    }
    friend bool operator !=(aqua a,aqua b){
        return !(a.x==b.x && a.y==b.y);
    }
    friend bool operator ==(aqua a,aqua b){
        return !(a!=b);
    }
    int len(){
        return x*x+y*y;
    }
}p[3],q[3];

aqua calc(aqua A,aqua B,aqua T){
    int x1 = A.x,x2=B.x;
    int y1 = A.y,y2=B.y;
    int x = T.x ,y=T.y;
    auto Q = (x*y1-x1*y), P = (x2*y1-x1*y2);
    
    if(Q%P) return {LONG_LONG_MIN,LONG_LONG_MAX};
    auto b = Q/P;
    
    Q = (x*y2-x2*y), P = (y2*x1-y1*x2);
    if(Q%P) return {LONG_LONG_MIN,LONG_LONG_MAX};
    auto a = Q/P;
    return {a,b};
}

void NO(){cout<<"No\n";}
void YES(){cout<<"Yes\n";}

template<typename T>
vector<T> Lo(vector<T> v){
    return {v[1],v[2],v[0]};
}
template<typename T>
vector<T> Lo(vector<T> v,int g){
    while(g--) v = Lo(v);
    return v;
}

void solve(){
    for(int i=0;i<3;i++) cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;i++) cin>>q[i].x>>q[i].y;
    for(int i=0;i<3;i++) q[i] = q[i] - p[0];
    for(int i=2;i>=0;i--) p[i] = p[i] - p[0];
    for(int i=0;i<3;i++){
        q[i] = calc(p[1],p[2],q[i]);
        if(q[i].x==LONG_LONG_MIN) return NO();
    }
    p[1] = {1,0};
    p[2] = {0,1};
    vector<int>v;
    v.emplace_back((q[0]-q[1]).len());
    v.emplace_back((q[1]-q[2]).len());
    v.emplace_back((q[2]-q[0]).len());
    sort(v.begin(),v.end());
    if(v != (std::vector<int>){1,1,2}) return NO();
    int mx=LONG_LONG_MAX,my = LONG_LONG_MAX;
    for(int i=0;i<3;i++) {
        mx = min(mx, q[i].x);
        my = min(my, q[i].y);
    }
    // cerr<<mx<<' '<<my<<endl;
    int tmx=(mx%3+3)%3,tmy=(my%3+3)%3;
    vector<aqua>ve={p[0],p[1],p[2]};
    
    // cerr<<"sa";
    // for(int i=0;i<=2;i++) cerr<<Lo(ve)[i].x<<' '<<Lo(ve)[i].y<<endl;
    while(tmx --) ve = Lo(ve,2);
    while(tmy --) ve = Lo(ve);
    // cerr<<"sa";
    // for(int i=0;i<=2;i++) cerr<<ve[i].x<<' '<<ve[i].y<<endl;
    for(int i=0;i<3;i++){
        q[i] = q[i] - (aqua){mx,my};
        if(q[i]==(aqua){1,1}) q[i] = {0,0};
    }
    // cerr<<"sa";
    // for(int i=0;i<=2;i++) cerr<<q[i].x<<' '<<q[i].y<<endl;
    vector<aqua>ve2={q[0],q[1],q[2]};
    if(ve==ve2) YES();
    else NO();
}
# undef int
int main(){
    ios::sync_with_stdio(0),cin.tie(0);
    int t;cin>>t;while(t--)
    solve();
    return 0;
}/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

1 
0 0 1 0 0 1
0 0 0 -1 1 -1

*/