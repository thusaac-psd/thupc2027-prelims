#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

const int MAXL = 15000005;
const int MAXN = 150005;

int dep_[MAXL], tpar_[MAXL], fail_[MAXL], tot;
int hd[MAXL], nx_[MAXL], ech_[MAXL];
int que_[MAXL];
int stk_a[MAXL], stk_b[MAXL];
int tr_tin[MAXL], tr_tout[MAXL], ft_tin[MAXL], ft_tout[MAXL];
int vtf_tag[MAXL], vtr_tag[MAXL];
int term[MAXN], slen_[MAXN], n;
char buf_[MAXL];

inline int find_child(int x, int c) {
    for (int e = hd[x]; e != -1; e = nx_[e]) if (ech_[e] == c) return e;
    return -1;
}

void insert_song(const char *s, int len, int id) {
    int cur = 0;
    for (int i = 0; i < len; i++) {
        int c = s[i] - 'a';
        int nx = find_child(cur, c);
        if (nx == -1) {
            nx = ++tot;
            dep_[nx] = i + 1;
            hd[nx] = -1;
            tpar_[nx] = cur;
            ech_[nx] = c;
            nx_[nx] = hd[cur]; hd[cur] = nx;
        }
        cur = nx;
    }
    term[id] = cur;
}

void build_tr() {
    int tm = 0, sp = 0;
    stk_a[0]=0; stk_b[0]=hd[0]; tr_tin[0]=++tm; sp=1;
    while(sp>0){int&e=stk_b[sp-1];
        if(e!=-1){int v=e;e=nx_[e];tr_tin[v]=++tm;stk_a[sp]=v;stk_b[sp]=hd[v];sp++;}
        else{tr_tout[stk_a[sp-1]]=tm;sp--;}}
}

void build_fail() {
    int qh=0,qt=0;
    for(int e=hd[0];e!=-1;e=nx_[e]){fail_[e]=0;que_[qt++]=e;}
    while(qh<qt){int x=que_[qh++];
        for(int e=hd[x];e!=-1;e=nx_[e]){
            int c=ech_[e],f=fail_[x],found=-1;
            while(f){found=find_child(f,c);if(found!=-1)break;f=fail_[f];}
            if(found==-1)found=find_child(0,c);
            fail_[e]=(found!=-1&&found!=e)?found:0;
            que_[qt++]=e;
        }}
}

void build_ft() {
    memset(hd,0,sizeof(int)*(tot+2));
    for(int i=1;i<=tot;i++){int p=fail_[i];ech_[i]=i;nx_[i]=hd[p];hd[p]=i;}
    int tm=0,sp=0;
    stk_a[0]=0;stk_b[0]=hd[0];ft_tin[0]=++tm;sp=1;
    while(sp>0){int&e=stk_b[sp-1];
        if(e){int v=ech_[e];e=nx_[e];ft_tin[v]=++tm;stk_a[sp]=v;stk_b[sp]=hd[v];sp++;}
        else{ft_tout[stk_a[sp-1]]=tm;sp--;}}
}

struct P{int v,id;};
bool cmpP(const P&a,const P&b){return a.v<b.v;}
P tmp_[MAXN];
int tr_v_[MAXN],tr_id_[MAXN],ft_v_[MAXN],ft_id_[MAXN];

void build_sorted_and_ranges(){
    int N2=tot+2;
    for(int i=1;i<=n;i++) tmp_[i-1]={tr_tin[term[i]],i};
    sort(tmp_,tmp_+n,cmpP);
    for(int i=0;i<n;i++){tr_v_[i]=tmp_[i].v;tr_id_[i]=tmp_[i].id;}
    {int ptr=0;for(int t=1;t<=N2;t++){while(ptr<n&&tr_v_[ptr]<t)ptr++;que_[t]=ptr;}que_[0]=0;}
    for(int x=0;x<=tot;x++) tr_tin[x]=que_[tr_tin[x]];
    {int ptr=n-1;for(int t=N2;t>=0;t--){while(ptr>=0&&tr_v_[ptr]>t)ptr--;stk_a[t]=ptr;}}
    for(int x=0;x<=tot;x++) tr_tout[x]=stk_a[tr_tout[x]];

    for(int i=1;i<=n;i++) tmp_[i-1]={ft_tin[term[i]],i};
    sort(tmp_,tmp_+n,cmpP);
    for(int i=0;i<n;i++){ft_v_[i]=tmp_[i].v;ft_id_[i]=tmp_[i].id;}
    {int ptr=0;for(int t=1;t<=N2;t++){while(ptr<n&&ft_v_[ptr]<t)ptr++;que_[t]=ptr;}que_[0]=0;}
    for(int x=0;x<=tot;x++) ft_tin[x]=que_[ft_tin[x]];
    {int ptr=n-1;for(int t=N2;t>=0;t--){while(ptr>=0&&ft_v_[ptr]>t)ptr--;stk_a[t]=ptr;}}
    for(int x=0;x<=tot;x++) ft_tout[x]=stk_a[ft_tout[x]];
}

bool vs_f[MAXN],vs_r[MAXN];
int vtf_cur,vtr_cur;
int dfs_ty[2*MAXN+5],dfs_id_[2*MAXN+5],dfs_st[2*MAXN+5],dfs_en[2*MAXN+5];

void fwd_dfs(int L){
    memset(vs_f,0,sizeof(bool)*(n+2));
    vtf_cur++;
    int sp=0; vs_f[1]=true;
    int u=term[1];
    if(dep_[u]>=L){dfs_ty[sp]=0;dfs_id_[sp]=1;dfs_st[sp]=u;sp++;}
    while(sp>0){
        int typ=dfs_ty[sp-1]; int &st=dfs_st[sp-1];
        if(typ==0){
            int tn=st; if(tn==-1){sp--;continue;}
            int fx=fail_[tn]; st=(dep_[fx]>=L)?fx:-1;
            if(vtf_tag[tn]==vtf_cur)continue;
            vtf_tag[tn]=vtf_cur;
            int lo=tr_tin[tn],hi=tr_tout[tn];
            if(lo<=hi){dfs_ty[sp]=1;dfs_st[sp]=lo;dfs_en[sp]=hi;dfs_id_[sp]=tn;sp++;}
        }else{
            if(st>dfs_en[sp-1]){sp--;continue;}
            int pos=st;st++;
            int sn=tr_id_[pos];
            if(vs_f[sn])continue;
            vs_f[sn]=true;
            int uu=term[sn];
            if(dep_[uu]>=L){dfs_ty[sp]=0;dfs_id_[sp]=sn;dfs_st[sp]=uu;sp++;}
        }
    }
}

void rev_dfs(int L){
    memset(vs_r,0,sizeof(bool)*(n+2));
    vtr_cur++;
    int sp=0; vs_r[1]=true;
    int u=term[1];
    if(dep_[u]>=L){dfs_ty[sp]=0;dfs_id_[sp]=1;dfs_st[sp]=u;sp++;}
    while(sp>0){
        int typ=dfs_ty[sp-1]; int &st=dfs_st[sp-1];
        if(typ==0){
            int tn=st; if(tn==-1){sp--;continue;}
            int pn=tpar_[tn]; st=(dep_[pn]>=L)?pn:-1;
            if(vtr_tag[tn]==vtr_cur)continue;
            vtr_tag[tn]=vtr_cur;
            int lo=ft_tin[tn],hi=ft_tout[tn];
            if(lo<=hi){dfs_ty[sp]=1;dfs_st[sp]=lo;dfs_en[sp]=hi;dfs_id_[sp]=tn;sp++;}
        }else{
            if(st>dfs_en[sp-1]){sp--;continue;}
            int pos=st;st++;
            int sn=ft_id_[pos];
            if(vs_r[sn])continue;
            vs_r[sn]=true;
            int uu=term[sn];
            if(dep_[uu]>=L){dfs_ty[sp]=0;dfs_id_[sp]=sn;dfs_st[sp]=uu;sp++;}
        }
    }
}

bool is_sc(int L){
    fwd_dfs(L);
    for(int i=1;i<=n;i++)if(!vs_f[i])return false;
    rev_dfs(L);
    for(int i=1;i<=n;i++)if(!vs_r[i])return false;
    return true;
}

int main(){
    scanf("%d",&n);
    hd[0]=-1;dep_[0]=fail_[0]=tpar_[0]=0;tot=0;
    for(int i=1;i<=n;i++){
        scanf("%s",buf_);
        slen_[i]=strlen(buf_);
        insert_song(buf_,slen_[i],i);
    }
    if(n==1){printf("%d\n",slen_[1]);return 0;}

    build_tr();
    build_fail();
    build_ft();
    build_sorted_and_ranges();

    int maxL=slen_[1];
    for(int i=2;i<=n;i++)if(slen_[i]<maxL)maxL=slen_[i];

    int lo=1,hi=maxL,ans=0;
    while(lo<=hi){
        int mid=(lo+hi)/2;
        if(is_sc(mid)){ans=mid;lo=mid+1;}
        else hi=mid-1;
    }
    printf("%d\n",ans);
    return 0;
}
