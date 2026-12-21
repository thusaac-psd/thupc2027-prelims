#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,a[200010],cnt[62][62],_gcd,s,cnt1,cnt2,ans[200010][4],c2[62][62];
vector<int> v[62][62];
signed main()
{ios::sync_with_stdio(0);cin.tie(0);
 int t;cin>>t;
 while(t--)
 {cin>>n;_gcd=s=cnt1=cnt2=0;bool ac=1;
  for(int i=1;i<=n;i++) {cin>>a[i];_gcd=__gcd(_gcd,a[i]);}
  for(int i=1;i<=n;i++) {a[i]/=_gcd;s+=a[i];}
  while(s%3==0) s/=3,cnt1++;
  while(s%2==0) s/=2,cnt2++;
  if(s!=1) {cout<<"No\n";continue;}
  for(int i=0;i<=50;i++)for(int j=0;j<=60;j++) {cnt[i][j]=0;v[i][j].clear();}
  for(int i=1;i<=n;i++)
  {int cnt11=0,cnt22=0;
   while(a[i]%3==0) a[i]/=3,cnt11++;
   while(a[i]%2==0) a[i]/=2,cnt22++;
   if(cnt11>cnt1||cnt22>cnt2||a[i]!=1) {ac=0;break;}
   cnt[cnt11][cnt22]++;v[cnt11][cnt22].emplace_back(i);
  }
  if(!ac) {cout<<"No\n";continue;}
  int tt=0;
  //cout<<cnt1<<' '<<cnt2<<'\n';
  for(int i=0;i<cnt1;i++)
  {int jy=0;
   for(int j=cnt2;j>=0;j--)
   {jy*=2;
    if(jy>cnt[i][j])
    {c2[i][j]=0;jy-=cnt[i][j];continue;}
    cnt[i][j]-=jy;
    c2[i][j]=(cnt[i][j]+2)/3;
    cnt[i+1][j]+=c2[i][j];
    if(cnt[i][j]%3==0) {jy=0;continue;}
    jy=3-cnt[i][j]%3;
   }
   for(int j=0;j<=cnt2;j++)
   {for(int ii=1;ii<=c2[i][j];ii++)
    {ans[++tt][0]=3;
     ans[tt][1]=v[i][j][ii*3-3],ans[tt][2]=v[i][j][ii*3-2],ans[tt][3]=v[i][j][ii*3-1];
     v[i+1][j].emplace_back(min(min(ans[tt][1],ans[tt][2]),ans[tt][3]));
    }
    for(int ii=c2[i][j]*3;ii<v[i][j].size();ii+=2)
    {ans[++tt][0]=2;
     ans[tt][1]=v[i][j][ii],ans[tt][2]=v[i][j][ii+1];
     v[i][j+1].emplace_back(min(ans[tt][1],ans[tt][2]));
    }
   }
   if(jy){ac=0;break;}
  }
  //最后一列
  if(ac)
  {int jy=1-cnt[cnt1][cnt2],i=cnt1;
   for(int j=cnt2;j>=0;j--)
   {jy*=2;if(jy==0) break;
    if(jy>=cnt[i][j])
    {jy-=cnt[i][j];continue;}
    assert(0);
   }
   if(jy) ac=0;
   for(int j=0;j<=cnt2;j++)
   {for(int ii=0;ii<v[i][j].size();ii+=2)
    {ans[++tt][0]=2;
     ans[tt][1]=v[i][j][ii],ans[tt][2]=v[i][j][ii+1];
     v[i][j+1].emplace_back(min(ans[tt][1],ans[tt][2]));
    }
   }
  }
  if(!ac) {cout<<"No\n";continue;}
  cout<<"Yes\n";
  for(int i=1;i<=tt;i++)
  {cout<<ans[i][0]<<' '<<ans[i][1]<<' '<<ans[i][2]<<' ';
   if(ans[i][0]==3) cout<<ans[i][3];
   cout<<'\n';
  }
 }
}