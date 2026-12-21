/*
    Author: YZB
    Problem:
    Status:
*/
#include <bits/stdc++.h>
//#define int long long
//#define FILE
using namespace std;
int n,a[300005],O,b[300005];
void R(int x){a[x]^=1;}
vector<int> ans;
void calc(int oo){
	int ln=1;
	while(ln<n&&a[ln+1]==a[ln])ln++;
	if(oo){
		if(ln%3==0){
			for(int i=ln-1;i>=2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
		}
		else if(ln%3==2){
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
		else{
			ans.push_back(ln-1);
			R(ln-1),R(ln);
			ln-=2;
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
	}
	while(ln<n&&a[ln+1]==a[ln])ln++;
	while(ln<n){
		while(ln<n&&a[ln+1]==a[ln])ln++;
		if(ln==n)break;
		int l=ln+1,r=l;
		while(r<n&&a[l]==a[r+1])r++;
		if(r==n&&a[1]){
			if(ln%3==0){
				for(int i=ln-1;i>=2;i-=3){
					ans.push_back(i);
					R(i-1),R(i),R(i+1);
				}
			}
			else if(ln%3==2){
				for(int i=ln-1;i>2;i-=3){
					ans.push_back(i);
					R(i-1),R(i),R(i+1);
				}
				ans.push_back(1),R(1),R(2);
			}
			else{
				ans.push_back(ln-1);
				R(ln-1),R(ln);
				ln-=2;
				for(int i=ln-1;i>2;i-=3){
					ans.push_back(i);
					R(i-1),R(i),R(i+1);
				}
				ans.push_back(1),R(1),R(2);
			}
			return ;
		}
		if((r-l+1)%3==0){
			for(int i=l+1;i<r;i+=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ln=r;
		}
		else if((r-l+1)%3==2){
			while(r-l+1>=3)ans.push_back(l+1),R(l),R(l+1),R(l+2),l+=3;
			ans.push_back(l-2);
			ans.push_back(l-1);
			ans.push_back(l-1);
			ans.push_back(l);
			R(l),R(r),ln=r;
		}
		else{
			while(r-l+1>=3)ans.push_back(l+1),R(l),R(l+1),R(l+2),l+=3;
			ans.push_back(l-2),ans.push_back(l-1);
			R(l),ln=r;
		}
	}
	if(a[1]){
		if(ln%3==0){
			for(int i=ln-1;i>=2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
		}
		else if(ln%3==2){
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
		else{
			ans.push_back(ln-1);
			R(ln-1),R(ln);
			ln-=2;
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
	}
	return ;
}
void solve(){
	cin>>n,O=0;
	ans.clear();
	for(int i=1;i<=n;i++){
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	if(a[n-1]==a[n]){
		O=1;
		reverse(a+1,a+n+1);
	}
	if(a[1]!=a[2]){
		for(int i=4;i<=n;i++)if(a[i]==a[i-1]&&a[i-1]==a[i-2]){
			int pt=i-2;
			if(i>n/2+1){
				O=1;
				reverse(a+1,a+n+1);
				pt=n-i+1;
			}
			while(pt>1){
				ans.push_back(pt+1);
				a[pt]^=1,a[pt+1]^=1,a[pt+2]^=1;
				while(pt>1&&a[pt-1]==a[pt])pt--;
			}
			break;
		}
		if(a[1]!=a[2]){
			cout<<"-1\n";
			return ;
		}
	}
	int siz=(int)ans.size();
	for(int i=1;i<=n;i++)b[i]=a[i];
	calc(0);
	if((int)ans.size()>=n){
		while(ans.size()>siz)ans.pop_back();
		for(int i=1;i<=n;i++)a[i]=b[i];
		calc(1);
	}
	if(O){
		for(int &x:ans)x=n-x+1;
	}
	reverse(ans.begin(),ans.end());
	cout<<(int)ans.size()<<'\n';
	for(int x:ans)cout<<x<<' ';
	cout<<'\n';
}
signed main(){
#ifdef FILE
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int tc;
    cin>>tc;
    while(tc--)solve();
    return 0;
}
/*
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
*/
