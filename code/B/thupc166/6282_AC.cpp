#include<bits/stdc++.h>
const int N=1.5e5,M=1.5e7+17;
int n;
char st[M+5];
int sl[N+5],sr[N+5];
int tx[M+5],ty[M+5];
struct hash{
    int x;
    unsigned int y;
}lt[M+5];
int ans=M;
const hash mod={15000017,1000000007},Base={97,131};
hash operator*(hash A,hash B){return (hash){1ll*A.x*B.x%mod.x,A.y*B.y};}
hash operator+(hash A,hash B){return (hash){(A.x+B.x)%mod.x,A.y+B.y};}
struct hstable{
    int first[M+5],nxt[M+5],num,le[M+5];
    unsigned int to[M+5];
    void add(int x,unsigned int y,int sle){
        to[++num]=y,nxt[num]=first[x],first[x]=num,le[num]=sle;
    }
    int qry(int x,unsigned int y){
        for(int i=first[x];i;i=nxt[i])if(to[i]==y){
            return i;
        }
        return 0;
    }
    int inst(int x,unsigned int y,int sle){
        for(int i=first[x];i;i=nxt[i])if(to[i]==y){
            return i;
        }
        add(x,y,sle);
        return num;
    }
}mp;
int vis[M+5];
int vt[N+5];
int first[M+5],to[M+5],nxt[M+5],num;
int firstt[M+5],too[M+5],nxtt[M+5],numm;
void add(int x,int y){
    to[++num]=y,nxt[num]=first[x],first[x]=num;
}
int q[N+5],head,tail;
void work(){
    if(ans==0)return;
    for(int i=1;i<=n;++i)vt[i]=0;
    for(int i=1;i<=M;++i)first[i]=firstt[i]=vis[i]=0;
    numm=0;
    num=0;
    for(int i=1;i<=n;++i){
        for(int j=sl[i];j<=sr[i];++j)if(ty[j]){
            too[++numm]=i,nxtt[numm]=firstt[ty[j]],firstt[ty[j]]=numm;
        }
    }
    head=tail=0;
    q[tail++]=1;
    vt[1]=1;
        while(1){
            if(tail==n)break;
            while(head==tail){
                --ans;
                if(ans==0)return;
                for(int i=first[ans];i;i=nxt[i]){
                    int x=to[i];
                    for(int j=firstt[x];j;j=nxtt[j])if(!vt[too[j]]){
                        q[tail++]=too[j];
                        vt[too[j]]=1;
                    }
                }
            }
            int u=q[head++];
            for(int i=sl[u];i<=sr[u];++i)if(tx[i]&&!vis[tx[i]]){
                vis[tx[i]]=1;
                if(i-sl[u]+1>=ans){
                    for(int j=firstt[tx[i]];j;j=nxtt[j])if(!vt[too[j]]){
                        q[tail++]=too[j];
                        vt[too[j]]=1;
                    }
                }
                add(i-sl[u]+1,tx[i]);
            }
        }
}
std::mt19937 rnd((unsigned long long)(new char));
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        sl[i]=sr[i-1]+1;
        scanf("%s",st+sl[i]);
        sr[i]=strlen(st+sl[i])+sl[i]-1;
        hash x={0,0};
        for(int j=sl[i];j<=sr[i];++j){
            x=x*Base+(hash){(st[j]-'a'+1),(st[j]-'a'+1)};
            tx[j]=mp.inst(x.x,x.y,j-sl[i]+1);
        }
        ans=std::min(ans,sr[i]-sl[i]+1);
    }
    lt[0]={1,1};
    for(int i=1;i<=M;++i)lt[i]=lt[i-1]*Base;
    for(int i=1;i<=n;++i){
        hash x={0,0};
        for(int j=sr[i];j>=sl[i];--j){
            x=x+(hash){(st[j]-'a'+1),(st[j]-'a'+1)}*lt[sr[i]-j];
            //printf("%d %d\n",x.x,x.y);
            ty[j]=mp.qry(x.x,x.y);
        }
    }
    //return 0;
    work();
    //printf("%d\n",ans);
    for(int i=1;i<=n;++i){
        for(int j=sl[i];j<=sr[i];++j){
            std::swap(tx[j],ty[sr[i]-(j-sl[i])]);
        }
    }
    // for(int i=1;i<=n;++i){
    //     for(int j=sl[i];j<=sr[i];++j){
    //         //printf("%c",st[j]);
    //         printf("%d %d %d\n",i,tx[j],ty[j]);
    //     }
    //     printf("\n");
    // }
    work();
    printf("%d",ans);
    return 0;
}