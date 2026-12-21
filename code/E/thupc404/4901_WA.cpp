#include <cstdio>
using namespace std;
int n;
int acnt;
int ansl[100005],ansr[100005];
int dy[400005];
bool fx[400005];
void dfs1(int l,int r,int id){
	if(r-l+1<=2){
		return;
	}
	int mid=(l+r)>>1;
	acnt++;
	ansl[acnt]=((l+mid)>>1)+1;
	ansr[acnt]=(mid+1+r)>>1;
	dy[id<<1]=acnt;
	fx[id<<1]=false;
	dy[(id<<1)|1]=acnt;
	fx[(id<<1)|1]=true;
	dfs1(l,mid,id<<1);
	dfs1(mid+1,r,(id<<1)|1);
}
char hd[100005];
void print_ans(){
	printf("%d\n",acnt);
	for(int i=1;i<=acnt;i++){
		printf("%d %d\n",ansl[i],ansr[i]);
	}
	fflush(stdout);
	scanf("%s",hd+1);
}
void dfs2(int id,int l,int r){
	if(l==r){
		printf("%d\n",l);
		fflush(stdout);
		return;
	}
	int mid=(l+r)>>1;
	if(fx[id]){
		if(hd[dy[id]]=='0'){
			dfs2((id<<1)|1,mid+1,r);
		}
		else{
			dfs2(id<<1,l,mid);
		}
	}
	else{
		if(hd[dy[id]]=='0'){
			dfs2(id<<1,l,mid);
		}
		else{
			dfs2((id<<1)|1,mid+1,r);
		}
	}
}
signed main(){
	scanf("%d",&n);
	acnt++;
	ansl[acnt]=1;
	ansr[acnt]=(1+n)>>1;
	dy[1]=1;
	fx[1]=true;
	dfs1(1,n,1);
	print_ans();
	dfs2(1,1,n);
	return 0;
}
