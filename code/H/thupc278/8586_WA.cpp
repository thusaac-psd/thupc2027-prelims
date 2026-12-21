#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
int head[N],cnt;
long long a[N];
struct edge{
    int v,next;
}e[N<<1];
void add_edge(int u,int v){
    e[cnt]=edge{v,head[u]};
    head[u]=cnt++;
}
long long ans;
pair<long long,long long> DFS(int u,int fa){
    vector<long long> zheng,fu;
    for(int i=head[u];~i;i=e[i].next){
        const int v=e[i].v;
        if(v==fa) continue;
        auto P=DFS(v,u);
        zheng.push_back(P.first);
        fu.push_back(P.second);
    }
    sort(zheng.begin(),zheng.end());
    sort(fu.begin(),fu.end());
    long long num1,num2;
    if(zheng.empty())
	{
    	num1=max(0LL,-a[u]);num2=max(0LL,a[u]);
		return make_pair(num1,num2);
	}
    if(zheng.size()==1)
    {
    	num1=max(0LL,-a[u]);num2=max(0LL,a[u]);
    	long long p=zheng.back(),q=fu.back();
    	if(num1<=p&&num2<=q)
    	{
    		long long t=min(p-num1,q-num2);
    		num1+=t;num2+=t;
		}
    	ans+=zheng.back()-min(zheng.back(),num1);
    	ans+=fu.back()-min(fu.back(),num2);
    	return make_pair(num1,num2);
	}
	int sz=zheng.size();
	long long p,U=zheng[sz-2],v=zheng[sz-1]
	,q,w=fu[sz-2],x=fu[sz-1],t;
	if(sz>=3) {p=zheng[sz-3];q=fu[sz-3];}
	else p=q=0;
	if(w-a[u]>=v) {num1=w-a[u];num2=w;}
	else if(w-a[u]>=U)
	{
		t=min(x-w,v-w+a[u]);
		num1=w-a[u]+t;num2=w+t;
	}
	else
	{
		num1=w-a[u];num2=w;
		t=max(0LL,U-w+a[u]);
		num1+=t;num2+=t;
		t=max(0LL,min(x-num1,v-num2));
		num1+=t;num2+=t;
	}
	for(long long val:zheng)
		ans+=val-min(val,num1);
	for(long long val:fu)
		ans+=val-min(val,num2);
	return make_pair(num1,num2);
}
int main(){
//    freopen("H.in","r",stdin);
    int T;
    cin >> T;
    while(T--){
        int n;
        cin >> n;
        for(int i=0;i<n;++i) head[i]=-1;
        cnt=0;
        for(int i=0;i<n;++i) cin >> a[i];
        for(int i=0,u,v;i<n-1;++i){
            cin >> u >> v;
            --u;
            --v;
            add_edge(u,v);
            add_edge(v,u);
        }
        ans=0;
        auto P=DFS(0,-1);
        cout << ans+P.first+P.second << '\n';
    }
    return 0;
}