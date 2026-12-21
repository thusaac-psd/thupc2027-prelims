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

void sol0(string _s,int ql,int qr,int zl,int zr){
	n=_s.size();for(int i=1;i<=n;++i)s[i]=_s[i-1];

	int l=0,r=0;

	if(!l){
		// s[0]=s[n+1]='0';
		for(int i=1;i+3-1<=n;++i)
			if(s[i]=='0'&&s[i+1]=='0'&&s[i+2]=='0'){
				l=max(1,i),r=min(n,i);while(r+1<=n&&s[r+1]=='0')++r;
				break;
			}
	}
	if(!l){
		// s[0]=s[n+1]='1';
		for(int i=1;i+3-1<=n;++i)
			if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='1'){
				mkop(i,i+1,i+2);
				l=max(1,i),r=min(n,i+2);break;
			}
	}
	// if(!l){
	// 	s[0]=s[n+1]='1';
	// 	for(int i=0;i+3-1<=n+1;++i)
	// 		if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='1'){
	// 			mkop(i,i+1,i+2);
	// 			l=max(1,i),r=min(n,i+2);break;
	// 		}
	// }
	// if(!l){
	// 	s[0]=s[n+1]='0';
	// 	for(int i=0;i+3-1<=n+1;++i)
	// 		if(s[i]=='0'&&s[i+1]=='0'&&s[i+2]=='0'){
	// 			l=max(1,i),r=min(n,i);while(r+1<=n&&s[r+1]=='0')++r;
	// 			break;
	// 		}
	// }
	// if(!l){cout<<"-1\n";return;}
	if(!l)return ops.resize(n);
	s[0]=s[n+1]=0;

	while(ql+1<=l||r<=qr-1){
		// deb(l,r,s+1);//cin.get();	

		while(l-1>=1&&s[l-1]=='0')--l;
		while(r+1<=n&&s[r+1]=='0')++r;

		if(ql+1<=l||r<=qr-1);else break;

		// if(l==3&&r==n){mkop(0,1,2);break;}
		// if(l==1&&r==n-2){mkop(n-1,n,n+1);break;}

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
			int nl=l;if(zl>0)nl-=l==1;
			if(nl>=r-1)return ops.resize(n);
			if(len==1){mkop(nl,r-1,r);l=nl+1,r=r-1-1;--zl;continue;}		
		}{
			int len=0;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			int nr=r;if(zr>0)nr+=r==n;
			if(l+1>=nr)return ops.resize(n);
			if(len==1){mkop(l,l+1,nr);l=l+2,r=zr-1;--zr;continue;}
		}

		{
			int len=0;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			if(r+len+1<=n&&s[r+len+1]=='1')++len;
			int nl=l;if(zl>0)nl-=l==1;
			if(nl>=r-1)return ops.resize(n);
			if(len==2){mkop(nl,nl+1,r);l=nl+2,r=r-1;--zl;continue;}//
		}{
			int len=0;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			if(l-len-1>=1&&s[l-len-1]=='1')++len;
			int nr=r;if(zr>0)nr+=r==n;
			if(l+1>=nr)return ops.resize(n);
			if(len==2){mkop(l,nr-1,nr);l=l+1,r=zr-2;--zr;continue;}//
		}

	}
}

void sol0(string _s,int ql,int qr){
	for(int zl:{0,1,2,3,4,5,6,7,qr-ql+1})for(int zr:{0,1,2,3,4,5,6,7,qr-ql+1}){
		ops={};sol0(_s,ql,qr,zl,zr);if(ops.size()<qr-ql+1)return;
	}
}

void dc(){for(int&i:ops)--i;}

void sol1(int n,string S){
	for(int cas:{0,1}){
	ops={};sol0(S,1,n);if(ops.size()<n)return;
	ops={};sol0('0'+S,2,n+1);if(ops.size()<n)return dc();
	ops={};sol0(S+'0',1,n);if(ops.size()<n)return;
	ops={};sol0('1'+S,2,n+1);if(ops.size()<n)return dc();
	ops={};sol0(S+'1',1,n);if(ops.size()<n)return;

	// ops={};sol0("00"+S,3,n+2);if(ops.size()<n)return dc(),dc();
	// ops={};sol0(S+"00",1,n);if(ops.size()<n)return;
	// ops={};sol0("11"+S,3,n+2);if(ops.size()<n)return dc(),dc();
	// ops={};sol0(S+"11",1,n);if(ops.size()<n)return;

	reverse(S.begin(),S.end());
	}
}

void sol(){
	ops={};
	string S;int n;cin>>n>>S;
	// deb(n,S);
	sol1(n,S);
	if(ops.size()>=n){
		S=' '+S;
		assert(S[1]!=S[2]&&S[n-1]!=S[n]);
		for(int i=1;i+2<=n;++i)assert(S[i]!=S[i+1]||S[i]!=S[i+2]);
		// assert(ops.size()==n+11);
		cout<<"-1\n";return;
		// assert(ops.size()==)
		// deb(n,S),exit(0);
	}
	// ops.erase(remove_if(ops))
	assert(ops.size()<n);
	// cin>>n>>(char(&)[maxn])s[2];
	// n+=2;s[1]=s[2],s[n]=s[n-1];s[n+1]=0;
	// deb(n,s+1);
	// string _s(s+1,s+n+1);
	// sol0();for(int i=1;i<=n;++i)s[i]=_s[i-1];
	// if(ops.size()>=n){
	// 	ops={};reverse(s+1,s+n+1);sol0();
	// }
	// // reverse(s+1,s+n+1);

	// n-=2;for(int&i:ops)--i;

	// assert((int)ops.size()<n);
	cout<<ops.size()<<'\n';for(int i=ops.size();i--;)cout<<ops[i]<<' ';
	cout<<'\n';
}

signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	int T;cin>>T;while(T--)sol();
	deb("!");
}
