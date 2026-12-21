#include<bits/stdc++.h>
#define ll long long
#define fr(i,j,k) for(register int i=j;i<=k;++i)
#define rf(i,j,k) for(register int i=j;i>=k;--i)
#define foredge(i,j) for(register int i=head[j];i;i=e[i].nxt)
#define pb push_back
#define Times printf("Time:%.3lf\n",clock()/CLOCKS_PER_SEC)
#define pii pair<int,int>
#define mk make_pair
using namespace std;
inline int read(){
	int x=0;
	bool f=0;
	char c=getchar();
	while(!isdigit(c)) f|=(c=='-'),c=getchar();
	while(isdigit(c)) x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x>9)write(x/10);
    putchar(x%10+'0');
}
inline void writeln(int x){write(x); puts("");}
inline void writepl(int x){write(x); putchar(' ');}
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
inline int randfind(int l,int r){return rnd()%(r-l+1)+l;}
const int Maxn=1e6+10;
char c[Maxn],s[Maxn];
int numc[30],nums[30];
inline void work(){
    scanf("%s%s",c+1,s+1);
    int n=strlen(c+1);
    int m=strlen(s+1);
    memset(numc,0,sizeof(numc));
    memset(nums,0,sizeof(nums));
    fr(i,1,n) numc[c[i]-'a']++;
    fr(i,1,m) nums[s[i]-'a']++;
    
    fr(i,0,25){
        if((numc[i]-nums[i])%2!=0){putchar('0');return;}
    }
    putchar('1');
}
inline void init(){
	int t=read();
	while(t--) work();
    // puts("");
}
signed main(){
	// freopen("input.in","r",stdin);
	// freopen("output.out","w",stdout);
    init();
    // printf("\nTIME:%.3lf",(double)clock()/CLOCKS_PER_SEC);
	return 0;
}