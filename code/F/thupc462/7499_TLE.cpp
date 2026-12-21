#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5,M=70;
int a[N],x[N],y[N];
int w[M][M];
int X,Y;
int n,fd;
int calc(int x){
  while(x%2==0)x/=2;
  while(x%3==0)x/=3;
  return x;
}
struct OP{
  int x,y,op,cnt;
};
OP stk[N];
OP fin[N];
int top,t;
void dfs(int i,int j,int op){
  // cerr<<i<<' '<<j<<'\n';
  if(fd)return;
  if(i==X&&j==Y){
    // cerr<<"?"<<'\n';
    fd=1,t=top;
    for(int i=1;i<=top;i++)fin[i]=stk[i];
    return;
  }
  if(i==X){
    if(w[i][j]%3!=0)return;
    stk[++top]={i,j,0,w[i][j]/3};
    w[i][j+1]+=w[i][j]/3;
    if(op!=-1)dfs(i,j+1,-op);
	else dfs(i,j+1,0);
    w[i][j+1]-=w[i][j]/3;
    top--;
    return;
  }
  if(j==Y){
    if(w[i][j]%2!=0)return;
    // if(w[i][j])
    stk[++top]={i,j,1,w[i][j]/2};
    w[i+1][j]+=w[i][j]/2;
    dfs(i+1,0,0);
    w[i+1][j]-=w[i][j]/2;
    top--;
    return;
  }
  if(op){
    if(w[i][j]%3!=0)return;
    stk[++top]={i,j,0,w[i][j]/3};
    w[i][j+1]+=w[i][j]/3;
    if(op==1)dfs(i,j+1,-1);
	else dfs(i,j+1,0);
    w[i][j+1]-=w[i][j]/3;
    top--;
    return;
  }
  for(int x=0;x<=w[i][j]/3;x++){
    if(fd)return;
    if((w[i][j]-x*3)%2!=0)continue;
    int t=w[i][j]-x*3;
    stk[++top]={i,j,0,x},stk[++top]={i,j,1,t/2};
    w[i][j+1]+=x,w[i+1][j]+=t/2;
    dfs(i,j+1,x>1);
    w[i][j+1]-=x,w[i+1][j]-=t/2;
    top--,top--;
  }
}
vector<int>W[M][M];
void solve(){
  cin>>n;
  int sum=0;
  for(int i=1;i<=n;i++)cin>>a[i],sum+=a[i];
  int z=calc(a[1]);
  for(int i=2;i<=n;i++)if(calc(a[i])!=z)return cout<<"No\n",void();
  if(calc(sum)!=z)return cout<<"No\n",void();
  for(int i=1;i<=n;i++){
    a[i]/=z,x[i]=y[i]=0;
    while(a[i]%3==0)a[i]/=3,y[i]++;
    while(a[i]%2==0)a[i]/=2,x[i]++;
  }
  X=0,Y=0;
  sum/=z;
  while(sum%3==0)sum/=3,Y++;
  while(sum%2==0)sum/=2,X++;;
  // cerr<<11111<<'\n';
  for(int i=0;i<=X;i++)for(int j=0;j<=Y;j++)w[i][j]=0,W[i][j].clear();
  for(int i=1;i<=n;i++)w[x[i]][y[i]]++,W[x[i]][y[i]].push_back(i);
  for(int i=1;i<=n;i++)if(x[i]>X||y[i]>Y)return cout<<"No\n",void();
  fd=0,top=0;
  dfs(0,0,0);
  if(!fd)return cout<<"No\n",void();
  int cntt=0;
  for(int i=1;i<=t;i++)cntt+=fin[i].cnt;
  cout<<"Yes\n";
  cout<<cntt<<'\n';
  for(int i=1;i<=t;i++){
    // cerr<<fin[i].x<<' '<<fin[i].y<<' '<<fin[i].cnt<<'\n';
    for(int j=1;j<=fin[i].cnt;j++){
      if(fin[i].op==0){
      int I=fin[i].x,J=fin[i].y;
      int a=W[I][J].back();W[I][J].pop_back();
      int b=W[I][J].back();W[I][J].pop_back();
      int c=W[I][J].back();W[I][J].pop_back();
      if(b<a)swap(a,b);
      if(c<b)swap(b,c);
      if(b<a)swap(a,b);
      cout<<3<<' '<<a<<' '<<b<<' '<<c<<'\n';
      W[I][J+1].push_back(a);
    }else{
      int I=fin[i].x,J=fin[i].y;
      int a=W[I][J].back();W[I][J].pop_back();
      int b=W[I][J].back();W[I][J].pop_back();
      if(b<a)swap(a,b);
      cout<<2<<' '<<a<<' '<<b<<'\n';
      W[I+1][J].push_back(a);
    }
  }
}
}
signed main(){
  ios::sync_with_stdio(false);
  cin.tie(0);
  int T;cin>>T;
  while(T--)solve();
  return 0;
}