#include <bits/stdc++.h>
#ifdef bfp
#define log(...) fprintf(stderr,__VA_ARGS__)
#else
#define log(...) void(0)
#define endl '\n'
#endif
using namespace std;
using ll=long long;
using lf=long double;
using ull=unsigned long long;
const int N=3e5+10;
int T,n;
int a[N],ca[N];
vector<int>ans;
void Add(int x,int y,int z){
	log("Add %d\n",y);
	ans.push_back(y);
	a[y]^=1;
	if(x)a[x]^=1;
	if(z)a[z]^=1;
}
void Adjl(int&l){
	while(l>1&&!a[l-1])--l;
}
void Adjr(int&r){
	while(r<n&&!a[r+1])++r;
}
void Go_r(int&l,int&r){
	int tr=r+1;
	while(tr<=n&&tr<=r+3&&a[tr])++tr;
	if(tr-r==4){
		Add(r+1,r+2,r+3);
	}else if(tr-r==3){
		if(l>1){
			Add(l,l+1,r);
			Add(r,r+1,r+2);
		}else{
			Add(0,l,r);
			++l;
			Add(r,r+1,r+2);
		}
	}else if(tr-r==2){
		if(l>1){
			Add(l,r-1,r);
			++l;
			Add(r-1,r,r+1);
		}else{
			Add(0,r-1,r);
			Add(r-1,r,r+1);
		}
	}
	Adjr(r);
}
void Go_l(int&l,int&r){
	int tl=l-1;
	while(tl>=1&&tl>=l-3&&a[tl])--tl;
	if(l-tl==4){
		Add(l-3,l-2,l-1);
	}else if(l-tl==3){
		if(r<n){
			Add(l,r-1,r);
			Add(l-2,l-1,l);
		}else{
			Add(l,r,0);
			--r;
			Add(l-2,l-1,l);
		}
	}else if(l-tl==2){
		if(r<n){
			Add(l,l+1,r);
			++l;
			Add(l-1,l,l+1);
		}else{
			Add(l,l+1,0);
			Add(l-1,l,l+1);
		}
	}
	Adjl(l);
}
void Solve(int tn,string s){
	log("Solve %s\n",s.c_str());
	vector<int>().swap(ans);
	n=tn;
	for(int i=1;i<=n;++i)ca[i]=a[i]=s[i-1]-'0';
	int tl=0,tr=0;
	if(a[1]==a[2]){
		if(a[1])Add(0,1,2);
		tl=1,tr=2;
	}else if(a[n]==a[n-1]){
		if(a[n])Add(n-1,n,n+1);
		tl=n-1,tr=n;
	}else{
		for(int i=2;i<n;++i)if(a[i-1]==a[i]&&a[i]==a[i+1]){
			if(a[i])Add(i-1,i,i+1);
			tl=i-1,tr=i+1;
		}
	}
	if(!tl){
		cout<<"-1\n";
		return;
	}
	Adjl(tl),Adjr(tr);
	log("tl=%d tr=%d\n",tl,tr);
	int dir=0;
	while((tl>1||tr<n)){
		if(tr==n)dir=0;
		if(tl==1)dir=1;
		if(dir)Go_r(tl,tr);
		else Go_l(tl,tr);
		// if(ans.size()>=n)break;
		log("cur(%d,%d):",tl,tr);
		// for(int i=1;i<=n;++i)log("%d",a[i]);
		log("\n");
	}
	assert(ans.size()<n);
	cout<<ans.size()<<"\n";
	if(ans.size())reverse(ans.begin(),ans.end());
	for(int i:ans)cout<<i<<" ";
	cout<<"\n";
}
string s;
int main(){
	cin.tie(0)->sync_with_stdio(0);
	#ifdef bfp
	freopen("J.in","r",stdin);
	#endif
	cin>>T;
	while(T--){
		cin>>n>>s;
		Solve(n,s);
	}
	return 0;
}