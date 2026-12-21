#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 $* -o ${0%.*} && ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
#define i64 int64_t
using namespace std;
#define deb(a...) [](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)

const int maxn=3e5+10;
int n;
char s[maxn];

basic_string<int> ops;
void mkop(int i,int j,int k){
	assert(i<j&&j<k);
	assert(1<=j&&j<=n);
	ops+=j;
	if(1<=i&&i<=n)s[i]^='0'^'1';
	if(1<=j&&j<=n)s[j]^='0'^'1';
	if(1<=k&&k<=n)s[k]^='0'^'1';
}

void sol0(){

	int l=0,r=0;

	if(!l){
		s[0]=s[n+1]='1';
		for(int i=1;i+3-1<=n;++i)
			if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='1'){
				mkop(i,i+1,i+2);
				l=max(1,i),r=min(n,i+2);break;
			}
	}
	if(!l){
		s[0]=s[n+1]='0';
		for(int i=1;i+3-1<=n;++i)
			if(s[i]=='0'&&s[i+1]=='0'&&s[i+2]=='0'){
				l=max(1,i),r=min(n,i);while(r+1<=n&&s[r+1]=='0')++r;
				break;
			}
	}
	if(!l){
		s[0]=s[n+1]='1';
		for(int i=0;i+3-1<=n+1;++i)
			if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='1'){
				mkop(i,i+1,i+2);
				l=max(1,i),r=min(n,i+2);break;
			}
	}
	if(!l){
		s[0]=s[n+1]='0';
		for(int i=0;i+3-1<=n+1;++i)
			if(s[i]=='0'&&s[i+1]=='0'&&s[i+2]=='0'){
				l=max(1,i),r=min(n,i);while(r+1<=n&&s[r+1]=='0')++r;
				break;
			}
	}
	if(!l){cout<<"-1\n";return;}
	s[0]=s[n+1]=0;

	while(l!=1||r!=n){
		// deb(l,r,s+1);//cin.get();	

		while(l-1>=1&&s[l-1]=='0')--l;
		while(r+1<=n&&s[r+1]=='0')++r;

		if(l==3&&r==n){mkop(0,1,2);break;}
		if(l==1&&r==n-2){mkop(n-1,n,n+1);break;}

		{
			int len=0;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(len==3){mkop(r+1,r+2,r+3);continue;}
		}{
			int len=0;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(len==3){mkop(l-3,l-2,l-1);continue;}		
		}


		{
			int len=0;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(len==1){mkop(l-(l==1),r-1,r);l=l-(l==1)+1,r=r-1-1;continue;}		
		}{
			int len=0;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(len==1){mkop(l,l+1,r+(r==n));l=l+2,r=r+(r==n)-1;continue;}
		}

		{
			int len=0;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(len==2){mkop(l-(l==1),l-(l==1)+1,r);l=l-(l==1)+2,r=r-1;continue;}//
		}{
			int len=0;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(len==2){mkop(l,r+(r==n)-1,r+(r==n));l=l+1,r=r+(r==n)-2;continue;}//
		}

	}
}

void sol(){
	ops={};

	cin>>n>>(char(&)[maxn])s[1];
	// deb(n,s+1);
	string _s(s+1,s+n+1);
	sol0();for(int i=1;i<=n;++i)s[i]=_s[i-1];
	if(ops.size()>=n){
		ops={};reverse(s+1,s+n+1);sol0();
	}
	// reverse(s+1,s+n+1);


	assert((int)ops.size()<n);
	cout<<ops.size()<<'\n';for(int i=ops.size();i--;)cout<<ops[i]<<' ';
	cout<<'\n';
}

signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	int T;cin>>T;while(T--)sol();
}
