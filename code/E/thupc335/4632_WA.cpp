#include<bits/stdc++.h>
using namespace std;
const int N=100010;
int n,a[N][18],x,l[N],r[N],dir[N],tot;
char s[N];
struct cjhakioi{
	int l,r,pre,add;
}f[N<<2];
void build_tree(int now,int l,int r){
	f[now].l=l;f[now].r=r;
	if(l==r){f[now].pre=0;return;}
	int mid=(l+r)>>1;
	build_tree(now<<1,l,mid);
	build_tree(now<<1|1,mid+1,r);
	f[now].pre=f[now<<1].pre+f[now<<1|1].pre; 
}
void number_down(int now){
	if(f[now].add){
		f[now<<1].pre+=f[now].add*(f[now<<1].r-f[now<<1].l+1);
		f[now<<1|1].pre+=f[now].add*(f[now<<1|1].r-f[now<<1|1].l+1);
		f[now<<1].add+=f[now].add;
		f[now<<1|1].add+=f[now].add;
		f[now].add=0;
	}
	return;
}
void add_num(int now,int l,int r,int num){
    if(l>r)return;
	if(l<=f[now].l&&r>=f[now].r){
		f[now].pre+=num*(f[now].r-f[now].l+1);
		f[now].add+=num;
		return;
	}
	number_down(now);
	int mid=f[now].l+f[now].r>>1;
	if(l<=mid)add_num(now<<1,l,r,num);
	if(r>mid)add_num(now<<1|1,l,r,num);
	f[now].pre=f[now<<1].pre+f[now<<1|1].pre;
}
int ask(int now,int l,int r){
	if(l<=f[now].l&&r>=f[now].r)return f[now].pre;
	number_down(now);
	int mid=f[now].l+f[now].r>>1,ans=0;
	if(l<=mid)ans+=ask(now<<1,l,r);
	if(r>mid)ans+=ask(now<<1|1,l,r);
	return ans;
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;++i){
        x=(i>>1)^i;
        for(int j=0;j<17;++j){
            a[i][j]=x&1;
            x>>=1;
        }
    }
    build_tree(1,1,n);
    for(int j=0;j<17;++j){
        int st=0,lb=0;
        for(int i=0;i<=n;++i){
            if(a[i][j]&&!st)st=1,lb=i;
            else if(!a[i][j]&&st)l[++tot]=lb+1,r[tot]=i,st=0;
        }
    }
    printf("%d\n",tot);
    fflush(stdout);
    for(int i=1;i<=tot;++i){
        printf("%d %d\n",l[i],r[i]);
        fflush(stdout);
    }
    scanf("%s",s+1);
    for(int i=1;i<=tot;++i){
        if(s[i]=='1')add_num(1,l[i],r[i],1);
        else add_num(1,1,l[i]-1,1),add_num(1,r[i]+1,n,1);
    }
    for(int i=1;i<=n;++i)if(ask(1,i,i)==tot){printf("%d",i);fflush(stdout);return 0;}
    return 0;
}