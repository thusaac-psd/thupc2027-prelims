#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 $* -o ${0%.*} && ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
#define i64 int64_t
using namespace std;
#define deb(a...) [](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)

const int maxn=3e5+10;

int n;char S[maxn];


basic_string<int> ops;
void mkop(int i,int j,int k){
	assert(i<j&&j<k);
	assert(1<=j&&j<=n);
	ops+=j;
	if(1<=i&&i<=n)S[i]^='0'^'1';
	if(1<=j&&j<=n)S[j]^='0'^'1';
	if(1<=k&&k<=n)S[k]^='0'^'1';
}



void sol(){
	cin>>n>>(char(&)[maxn])S[1];
	bool bad=1;
	bad&=(S[1]!=S[2]&&S[n-1]!=S[n]);
	for(int i=1;i+2<=n;++i)bad&=(S[i]!=S[i+1]||S[i]!=S[i+2]);
	if(bad){cout<<"-1\n";return;}
	
	int l=0,r=0;
	for(int i=1;i+2<=n;++i){
		if(S[i]==S[i+1]&&S[i]==S[i+2]){
			if(S[i]=='1'){
				mkop(i,i+1,i+2);
			}
			l=i,r=i+2;break;
		}
	}
	if(!l){
		if(S[1]=='1'&&S[2]=='1'){
			mkop(0,1,2),l=1,r=3;
		}else if(S[n-1]=='1'&&S[n]=='1'){
			mkop(n-1,n,n+1),l=n-2,r=n;
		}else if(S[1]=='0'&&S[2]=='0'){
			mkop(0,1,2);
			//S[3]=='1'
			if(S[4]=='0')mkop(1,2,3),l=1,r=4;
			else mkop(2,3,4),l=2,r=5;
		}else if(S[n-1]=='0'&&S[n]=='0'){
			mkop(n-1,n,n+1);
			if(S[n-3]=='0')mkop(n-2,n-1,n),l=n-3,r=n;
			else mkop(n-3,n-2,n-1),l=n-4,r=n-1;
		}else assert(0);
	}

	assert(1<=l&&l<=r&&r<=n);
	for(int k=l;k<=r;++k)assert(S[k]=='0');

	while(1<l||r<n){
		while(l-1>=1&&S[l-1]=='0')--l;
		while(r+1<=n&&S[r+1]=='0')++r;
		if(1<l||r<n);else break;
		// deb(l,r,1,n,S+1);cin.get();

		int cl=0;while(cl+1<=3&&l-cl-1>=1&&S[l-cl-1]=='1')++cl;
		int cr=0;while(cr+1<=3&&r+cr+1<=n&&S[r+cr+1]=='1')++cr;

		// deb(cl,cr);

		if(cl==3){mkop(l-3,l-2,l-1),l-=3;continue;}
		if(cr==3){mkop(r+1,r+2,r+3),r+=3;continue;}
		
		if(cl==0){
			if(cr==1){
				if(r+1==n){mkop(0,n-2,n-1),mkop(n-2,n-1,n);break;}
				mkop(0,r-1,r);mkop(r-1,r,r+1);r+=2;
			}else if(cr==2){
				if(r+2==n){mkop(n-1,n,n+1);break;}
				mkop(0,1,r);mkop(r,r+1,r+2);++l,r+=3;
			}
		}else if(cr==0){
			if(cl==1){
				mkop(l,l+1,n+1);mkop(l-1,l,l+1);l-=2;
			}else if(cl==2){
				if(l-2==1){mkop(0,1,2);break;}
				mkop(l,n,n+1),mkop(l-2,l-1,l);l-=3,--r;
			}
		}else if(cl==1&&cr==1){
			mkop(l,l+1,r);
			mkop(l-1,l,l+1);l-=2;
		}else if(cl==1&&cr==2){
			mkop(l,l+1,r);l+=2,r-=1;
		}else if(cl==2&&cr==1){
			mkop(l,r-1,r);l+=1,r-=2;
		}else if(cl==2&&cr==2){
			mkop(l,r-1,r);
			l+=1,r-=2;
			//mkop(r-1,r,r+1);
		}
	}

	assert((int)ops.size()<n);
	cout<<ops.size()<<'\n';for(int i=ops.size();i--;)cout<<ops[i]<<' ';
	cout<<'\n';
}

signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	int T;cin>>T;while(T--)sol();
}
