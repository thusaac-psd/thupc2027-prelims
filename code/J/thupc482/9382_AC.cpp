#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=300005;
int n,i,j,l,r,ans[N],len;
int t;
char c[N],b[N];
inline void expa(char o='0'){
	while(l>1&&c[l-1]==o) l--;
	while(r<n&&c[r+1]==o) r++;
}
int mian()
{
	scanf("%d%s",&n,c+1);
	//for(int j=1;j<=n;j++) c[j]=48+(t>>j-1&1);
	//printf("%s\n",c+1);
	len=l=r=0;
	c[0]=c[n+1]=0;
	if(c[1]==c[2]) l=1,r=2;
	if(c[n-1]==c[n]) l=n-1,r=n;
	for(i=2;i<n;i++) if(c[i]==c[i-1]&&c[i]==c[i+1]) l=i-1,r=i+1;
	if(!l){return puts("-1"),0;}
	expa(c[l]);
	if(c[l]=='1'){
		if(r==2){
			ans[++len]=1;
			c[1]^=1,c[2]^=1;
		}
		else{
			ans[++len]=l+1;
			c[l]^=1,c[l+1]^=1,c[l+2]^=1;
		}
		r=l;expa();
	}
	if(r==2&&c[3]==c[4]){
		ans[++len]=1,ans[++len]=3,ans[++len]=1;
		c[3]^=1,c[4]^=1;
		expa();
	}
	if(l==n-1&&c[n-2]==c[n-3]){
		ans[++len]=n,ans[++len]=n-2,ans[++len]=n;
		c[n-2]^=1,c[n-3]^=1;
		expa();	
	}
	while(l^1||r^n){
		if(r+3<=n&&c[r+1]==c[r+2]&&c[r+1]==c[r+3]&&c[r+1]=='1'){
			ans[++len]=r+2;
			c[r+1]^=1,c[r+2]^=1,c[r+3]^=1;
			expa();
		}
		else if(l-3>=1&&c[l-1]==c[l-2]&&c[l-1]==c[l-3]&&c[l-1]=='1'){
			ans[++len]=l-2;
			c[l-1]^=1,c[l-2]^=1,c[l-3]^=1;
			expa();
		}
		else if(l==1){
			if(c[r+1]==c[r+2]){
				if(r+2==n){
					ans[++len]=n;
					break;
				}
				ans[++len]=2;
				ans[++len]=1;
				ans[++len]=r+1;
				c[r+1]^=1;
				c[r+2]^=1;
				expa();
			}
			else{
				ans[++len]=r-1;
				ans[++len]=r;
				c[r+1]^=1;
				expa();
			}
		}
		else if(r==n){
			if(c[l-1]==c[l-2]){
				if(l-2==1){
					ans[++len]=1;
					break;
				}
				ans[++len]=n-1;
				ans[++len]=n;
				ans[++len]=l-1;
				c[l-1]^=1;
				c[l-2]^=1;
				expa();
			}
			else{
				ans[++len]=l+1;
				ans[++len]=l;
				c[l-1]^=1;
				expa();
			}
		}
		else if(c[r+1]==c[r+2]||(c[l-1]^c[l-2]&&n-r<l-1)){
			ans[++len]=l+1;
			c[l]^=1,c[l+1]^=1,c[r]^=1;
			l+=2,r-=1;
		}
		else{
			ans[++len]=r-1;
			c[l]^=1,c[r-1]^=1,c[r]^=1;
			l+=1,r-=2;
		}
	}
	printf("%d\n",len);
	for(i=len;i;i--){
		printf("%d ",ans[i]);
	}
	puts("");
	return 0;
}
int main()
{
	scanf("%d",&t);
	while(t--) mian();
	return 0;
}

