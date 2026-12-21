#include<bits/stdc++.h>
#define int long long
using namespace std;
using i128=__int128_t;
struct pt{
  int x,y;
  bool operator==(const pt& b)const{return x==b.x&&y==b.y;}
  bool operator!=(const pt& b)const{return x!=b.x||y!=b.y;}
};
pt operator-(pt a,pt b){return {a.x-b.x,a.y-b.y};}
i128 cr(pt a,pt b){return (i128)a.x*b.y-(i128)a.y*b.x;}
struct matt{int a[3][3];};
struct matt2{int a[2][2];};
matt g[3]={
  {{{-1,1,1},{0,1,0},{0,0,1}}},
  {{{1,0,0},{1,-1,1},{0,0,1}}},
  {{{1,0,0},{0,1,0},{1,1,-1}}}
};
matt2 h[3]={
  {{{-1,1},{0,1}}},
  {{{1,0},{1,-1}}},
  {{{0,-1},{-1,0}}}
};
matt mul(matt a,matt b){
  matt c={};
  for(int i=0;i<3;i++)
    for(int j=0;j<3;j++)
      for(int k=0;k<3;k++)
        c.a[i][j]+=a.a[i][k]*b.a[k][j];
  return c;
}
matt2 mul(matt2 a,matt2 b){
  matt2 c={};
  for(int i=0;i<2;i++)
    for(int j=0;j<2;j++)
      for(int k=0;k<2;k++)
        c.a[i][j]+=a.a[i][k]*b.a[k][j];
  return c;
}
bool check(pt a,pt b,pt t){
  i128 d=cr(a,b);
  i128 x=cr(t,b);
  i128 y=cr(a,t);
  if(x%d||y%d)return 0;
  return ((x/d-y/d)%3+3)%3==0;
}
signed main(){
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  matt id={{{1,0,0},{0,1,0},{0,0,1}}};
  matt2 id2={{{1,0},{0,1}}};
  vector<pair<matt,matt2>> v;
  set<tuple<int,int,int,int>> vis;
  queue<pair<matt,matt2>> q;
  q.push({id,id2});
  vis.insert({1,0,0,1});
  while(!q.empty()){
    auto [m,w]=q.front();
    q.pop();
    v.push_back({m,w});
    for(int i=0;i<3;i++){
      matt nm=mul(g[i],m);
      matt2 nw=mul(h[i],w);
      auto z=make_tuple(
        nw.a[0][0],nw.a[0][1],
        nw.a[1][0],nw.a[1][1]
      );
      if(vis.count(z))continue;
      vis.insert(z);
      q.push({nm,nw});
    }
  }
  int T;
  cin>>T;
  while(T--){
    pt p[3],r[3],s[3];
    for(int i=0;i<3;i++)
      cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;i++)
      cin>>s[i].x>>s[i].y;
    bool ans=0;
    pt a=p[0]-p[2],b=p[1]-p[2];
    for(auto [m,w]:v){
      for(int i=0;i<3;i++){
        r[i]={0,0};
        for(int j=0;j<3;j++){
          r[i].x+=m.a[i][j]*p[j].x;
          r[i].y+=m.a[i][j]*p[j].y;
        }
      }
      if(s[0]-s[2]!=r[0]-r[2])continue;
      if(s[1]-s[2]!=r[1]-r[2])continue;
      pt t=s[2]-r[2];
      if(check(a,b,t)){
        ans=1;
        break;
      }
    }
    cout<<(ans?"Yes":"No")<<'\n';
  }
}
