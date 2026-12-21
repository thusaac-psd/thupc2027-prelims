#include <bits/stdc++.h>
#define rep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i <= i##ABRACADABRA; i++)
#define drep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i >= i##ABRACADABRA; i--)
using namespace std;
using ll = long long;

int n,m,cnt[60][80],X2[60][80],X3[60][80];
ll a[200010];
vector<int>vec[60][80];

void solve(){
  memset(cnt,0,sizeof(cnt));
  rep(i,0,59)rep(j,0,79)vec[i][j]={};
  scanf("%d",&n);
  rep(i,1,n)scanf("%lld",&a[i]);
  ll d=0,tar=0;
  rep(i,1,n)d=gcd(a[i],d);
  rep(i,1,n)a[i]/=d,tar+=a[i];
  a[n+1]=tar;
  rep(i,1,n+1){
    int c2=0,c3=0;
    while (a[i]%2==0)a[i]/=2,++c2;
    while (a[i]%3==0)a[i]/=3,++c3;
    if (a[i]>1){
      puts("No");
      return ;
    }
    if (i<=n)++cnt[c3][c2],vec[c3][c2].push_back(i);
    else n=c3,m=c2;
  }
  // rep(i,0,n)rep(j,0,m)cout<<cnt[i][j]<<" \n"[j==m];
  // cout<<n<<' '<<m<<'\n';
  rep(i,0,n){
    X2[i][m]=0;
    drep(j,m,0){
      int now=cnt[i][j]+(!i?0:X3[i-1][j])-2*X2[i][j]-(i==n&&j==m),need=0;
      // cout<<now<<' '<<cnt[i][j]+X3[i-1][j]<<'\n';
      while (now%3||now<0)++need,++now;
      X3[i][j]=now/3;
      // cout<<"?? "<<i<<' '<<j<<' '<<now<<' '<<need<<'\n';
      if (!j){
        if (need){
          puts("No");
          return ;
        }
        break;
      }
      X2[i][j-1]=need;
    }
  }
  puts("Yes");
  vector<vector<int>>ans;
  rep(i,0,n)rep(j,0,m){
    rep(k,1,X2[i][j]){
      int p=vec[i][j].back();
      vec[i][j].pop_back();
      int q=vec[i][j].back();
      vec[i][j].pop_back();
      ans.push_back({p,q});
      vec[i][j+1].push_back(min(p,q));
    }
    rep(k,1,X3[i][j]){
      int p=vec[i][j].back();
      vec[i][j].pop_back();
      int q=vec[i][j].back();
      vec[i][j].pop_back();
      int r=vec[i][j].back();
      vec[i][j].pop_back();
      ans.push_back({p,q,r});
      vec[i+1][j].push_back(min({p,q,r}));
    }
  }
  printf("%d\n",(int)ans.size());
  for (auto vc:ans){
    printf("%d ",(int)vc.size());
    for (auto v:vc)printf("%d ",v);
    puts("");
  }
}

int main() {
  int tt;
  scanf("%d",&tt);
  while (tt--)solve();
  return 0;
}