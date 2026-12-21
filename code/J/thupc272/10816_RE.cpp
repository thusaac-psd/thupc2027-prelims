#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=3e5+10;
int n,a[N],s[N];
int lx,rx;
int ans[N],top;
void turn(int x){
	ans[++top]=x;
	for(int i=x-1;i>=1;i--)if(a[i]==a[x]){
		a[i]^=1;
		break;
	}
	for(int i=x+1;i<=n;i++)if(a[i]==a[x]){
		a[i]^=1;
		break;
	}
	a[x]^=1;
}
bool work(){
	for(int i=1;i<lx;i++){
		if(a[i]!=s[i]){
			if(a[i]==a[i+1]){
				turn(i+1);
			}else{
				turn(i+2);
				turn(i+1);
			}
		}	
	}
	for(int i=n;i>rx;i--){
		if(a[i]!=s[i]){
			if(a[i]==a[i-1]){
				turn(i-1);
			}else{
				turn(i-2);
				turn(i-1);
			}
		}	
	}
	if(a[lx+1]!=s[lx+1])turn(lx+1);
	for(int i=1;i<=n;i++)if(a[i]!=s[i])return false;
	if(top<=n-1){ 
		cout<<top<<endl;
		for(int i=1;i<=top;i++)cout<<ans[i]<<" ";cout<<endl;
		return true;
	}
	return false;
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		char ch;cin>>ch;
		s[i]=ch-'0';
	}
	lx=rx=0;
	if(s[1]==s[2])lx=0,rx=2;
	else if(s[n]==s[n-1])lx=n-1,rx=n+1;
	else{
		for(int i=1;i<=n;i++){
			int j=i;
			while(j<=n&&s[i]==s[j])j++;
			if(j-i>=3){
				lx=i,rx=i+2;
				break;
			}
			i=j-1;
		}
	}	
	if(!(lx+rx)){
		cout<<"-1\n";
		return;
	}
	{
		for(int i=0;i<=n+1;i++)a[i]=0;
		top=0;
		if(work())return;
	}
	{
		for(int i=0;i<=n+1;i++)a[i]=0;
		top=0;
		turn(1);
		if(work())return;
	}
	
	{
		for(int i=0;i<=n+1;i++)a[i]=0;
		top=0;
		turn(1),turn(n);
		if(work())return;
	}
	{
		for(int i=0;i<=n+1;i++)a[i]=0;
		top=0;
		turn(n);
		if(work())return;
	}
	
	{
		for(int i=0;i<=n+1;i++)a[i]=0;
		top=0;
		turn(n),turn(1);
		if(work())return;
	}
	exit(1);
}
signed main(){
//	freopen("1.in","r",stdin);
//	freopen("1.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T;cin>>T;
	while(T--)solve();
}

