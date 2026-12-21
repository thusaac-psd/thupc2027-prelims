#include <bits/stdc++.h>
#define rep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i <= i##ABRACADABRA; i++)
#define drep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i >= i##ABRACADABRA; i--)
using namespace std;
using ll = long long;

int L[100010],R[100010];
char s[100010];

int main() {
  int n,m;
  scanf("%d",&n);
  m=(n+1)/2;
  rep(i,1,m)L[i]=max(1,2*(i-1)),R[i]=min(n-1,2*i);
  printf("%d\n",m);
  rep(i,1,m)printf("%d %d\n",L[i],R[i]);
  fflush(stdout);
  scanf("%s",s+1);
  int pos=n;
  rep(i,1,m)if (s[i]=='1')pos=L[i];
  rep(i,max(1,pos-5),min(n,pos+5)){
    bool ok=1;
    rep(j,1,m)if (s[j]-'0'!=(L[j]<=i&&i<=R[j]))ok=0;
    if (ok){
      printf("%d\n",i);
      fflush(stdout);
      return 0;
    }
  }
  assert(0);
  return 0;
}