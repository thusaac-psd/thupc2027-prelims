#include<stdio.h>
#include<algorithm>
#define M 300005
using namespace std;
char s[M];
int n,a[M],ans[M],at;
bool FL=1;
bool solve1(){
	for(int i=1;i<=n;++i) a[i]=s[i]-'0';
	a[0]=a[1],a[n+1]=a[n];
	int p=0;
	for(int i=1;i<=n&&!p;++i) if(a[i]==a[i-1]&&a[i]==a[i+1]) p=i;
	if(!p) return FL=0,0;
	for(int i=1;i<=n;++i) if(!a[i]&&!a[i-1]&&!a[i+1]) p=i;
	if(a[p]){
		a[0]=a[n+1]=1;
		bool fl=0;
		for(int i=2;i<n;++i) if(a[i]&&a[i-1]&&a[i+1]&&(!a[i-2]||!a[i+2])) p=i,fl=1;
		if(!fl){
			for(int i=2;i<n;++i) if(a[i]&&a[i-1]&&a[i+1]) p=i;
		}
	}
	at=0;
	if(a[p]) a[p-1]=a[p]=a[p+1]=0,ans[++at]=p;
	int l=p,r=p;
	while(l>1&&a[l-1]==a[l]) --l;
	while(r<n&&a[r+1]==a[r]) ++r;
	int tl=l-1,tr=r+1;
	while(tl>1&&a[tl-1]==a[tl]) --tl;
	while(tr<n&&a[tr+1]==a[tr]) ++tr;
	while(l>1||r<n){
		if(l>1){
			int c=l-tl;
			if(r==n){
				if(tl==1){
					if(c==1) ans[++at]=3,ans[++at]=2;
					else{
						if(c%3==2) ans[++at]=l-2,l-=2;
						else if(c%3==1){
							ans[++at]=l-2,l-=2;
							ans[++at]=l-2,l-=2;
						}
						for(int i=2;i<l;i+=3) ans[++at]=i;
					}
					l=1;
				}else{
					if(c%3==1) ans[++at]=l+1,a[l]=a[l+1]=1,l+=2;
					else if(c%3==2){
						if(r-l+1>3) ans[++at]=r-1,a[l]=a[r]=a[r-1]=1,++l,r-=2;
						else ans[++at]=r,a[l]=a[r]=1,++l,--r;
					}
					for(int i=tl+1;i<l;i+=3) ans[++at]=i;
					for(int i=tl;i<l;++i) a[i]=0;
					l=tl;
					while(l>1&&a[l-1]==a[l]) --l;
					tl=l-1;
					while(tl>1&&a[tl-1]==a[tl]) --tl;
				}
			}else{
				if(c%3==1) ans[++at]=l+1,a[l]=a[l+1]=a[r]=1,l+=2,--r;
				else if(c%3==2) ans[++at]=r-1,a[l]=a[r]=a[r-1]=1,++l,r-=2;
				for(int i=tl+1;i<l;i+=3) ans[++at]=i;
				for(int i=tl;i<l;++i) a[i]=0;
				l=tl;
				while(l>1&&a[l-1]==a[l]) --l;
				tl=l-1;
				while(tl>1&&a[tl-1]==a[tl]) --tl;
			}
		}else{
			int c=tr-r;
			if(tr==n){
				if(c==1) ans[++at]=n-2,ans[++at]=n-1;
				else{
					if(c%3==2) ans[++at]=r+2,r+=2;
					else if(c%3==1){
						ans[++at]=r+2,r+=2;
						ans[++at]=r+2,r+=2;
					}
					for(int i=n-1;i>r;i-=3) ans[++at]=i;
				}
				r=n;
			}else{
				if(c%3==1) ans[++at]=r-1,a[r]=a[r-1]=1,r-=2;
				else if(c%3==2){
					if(r-l+1>3) ans[++at]=l+1,a[l]=a[l+1]=a[r]=1,l+=2,--r;
					else ans[++at]=l,a[l]=a[r]=1,++l,--r;
				}
				for(int i=tr-1;i>r;i-=3) ans[++at]=i;
				for(int i=tr;i>r;--i) a[i]=0;
				r=tr;
				while(r<n&&a[r+1]==a[r]) ++r;
				tr=r+1;
				while(tr<n&&a[tr+1]==a[tr]) ++tr;
			}
		}
	}
	// printf("%d\n",at);
	if(at>=n){
		return 0;
		puts(s+1);
		/*
1111101
0001101
1011101
1000001

		*/
	}
	return 1;
	// printf("%d\n",at);
	// while(at) printf("%d ",ans[at--]);
	// puts("");
}
void solve(){
	scanf("%d",&n);
	scanf("%s",s+1);
	FL=1;
	if(solve1());
	else{
		if(!FL) return puts("-1"),void();
		reverse(s+1,s+n+1);
		if(!solve1()) printf("??? %s\n",s+1);
		for(int i=1;i<=at;++i) ans[i]=n-ans[i]+1;
	}
	printf("%d\n",at);
	while(at) printf("%d ",ans[at--]);
	puts("");
}
int main(){
	// freopen("in.txt","r",stdin);
	int T;scanf("%d",&T);
	while(T--) solve();
}