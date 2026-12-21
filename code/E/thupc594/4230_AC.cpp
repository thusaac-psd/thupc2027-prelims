#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pa pair<int,int> 
#define mkp make_pair
#define FI first
#define SE second
const int mod1=1e9+7,mod2=998244353;
#define clr fflush(stdout)
const int MAXSIZE = 1 << 20;
char buf[MAXSIZE], *p1, *p2;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, MAXSIZE, stdin), p1 == p2)? EOF: *p1++)
int rd() {
  int ak = 0, ioi = 1;
  char c = gc();
  while (!isdigit(c)) {
    if (c == '-') ioi = -1;
    c = gc();
  }
  while (isdigit(c)) ak = ak * 10 + (c ^ 48), c = gc();
  return ak * ioi;
}
int n,hsh[100005][2],m,ans1,ans2,er[100005],thr[100005]; 
pa ans[100005];
char ch;
signed main(){
	cin>>n;
	m=(n+1)/2;
	for(int i=1;i<=m;i++)ans[i]=mkp(i,i+m-1);
	cout<<m<<"\n";
	clr;
	er[0]=thr[0]=1;
	for(int i=1;i<=n;i++)er[i]=er[i-1]*2%mod1;
	for(int i=1;i<=n;i++)thr[i]=thr[i-1]*3%mod2;
	for(int i=1;i<=m;i++){
		cout<<ans[i].FI<<" "<<ans[i].SE<<"\n";
	}
	clr;
	for(int i=1,now=1;i<=m;i++){
		hsh[i][0]=(hsh[i-1][0]+er[i-1])%mod1;
		hsh[i][1]=(hsh[i-1][1]+thr[i-1])%mod2;
	} 
	if(n%2){
		for(int i=n-m+2,now=1;i<=n;i++){
			hsh[i][0]=(hsh[i-1][0]-er[i-(n-m+2)]+mod1)%mod1;
			hsh[i][1]=(hsh[i-1][1]-thr[i-(n-m+2)]+mod2)%mod2;
		}	
	}else{
		for(int i=n-m+1,now=1;i<=n;i++){
			hsh[i][0]=(hsh[i-1][0]-er[i-(n-m+1)]+mod1)%mod1;
			hsh[i][1]=(hsh[i-1][1]-thr[i-(n-m+1)]+mod2)%mod2;
		}
	} 
	
	for(int i=1,now=1;i<=m;i++){
		cin>>ch;
		if(ch=='1'){
			ans1=(ans1+er[i-1])%mod1;
			ans2=(ans2+thr[i-1])%mod2;
		}
	}
	for(int i=1;i<=n;i++){
		if(hsh[i][0]==ans1&&hsh[i][1]==ans2){
			cout<<i<<"\n";
			clr;
			return 0;
		}
	}
	return 0;
} 