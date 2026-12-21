#include<cstdio>
#include<algorithm>
#include<cstring>
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
typedef long long ll;
using namespace std;

const int N=1e6+10;
int T;
char A[N],B[N];
char s[(int)(1e5+10)];
int t[30],t2[30];

int main(){
//	freopen("1.in","r",stdin);
	scanf("%d",&T);
	while(T--){
		int n,m;
		rep(i,0,25){
			t[i]=t2[i]=0;
		}
		scanf("%s",A+1);
		n=strlen(A+1);
		rep(i,1,n){
			t[A[i]-'a']++;
		}
		scanf("%s",B+1);m=strlen(B+1);
		rep(i,1,m){
			t2[B[i]-'a']++;
		}
		bool flag=1;
		rep(i,0,25){
			int d=max(t2[i],t[i])-min(t2[i],t[i]);
			if(d&1){
				putchar('0');
				flag=0;
				break;
			}
		}
		if(flag)putchar('1');
	}
	return 0;
}
