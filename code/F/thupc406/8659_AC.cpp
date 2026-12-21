#include<iostream>
#include<cstring>
#define int long long
using namespace std;
const int N=2e5+10;
int n,a[N],cntu[N],cntv[N],cnt[110][110],start[110][110],pos[110][110],fl[N];
int arr[110][N],len[110],odd[110],xt[110],ct[110];
int od[N],o1[N],o2[N],o3[N],tot;
int solve(){
    int S=0,g=-1;bool ff=1;
    cin>>n;
    for(int i=1;i<=n;i++){
        cntu[i]=cntv[i]=0;
        cin>>a[i];S+=a[i];
        int t=a[i];
        while(t%2==0){t/=2,cntu[i]++;}
        while(t%3==0){t/=3,cntv[i]++;}
        if(g==-1) g=t;
        else if(g!=t){ff=0;}
    }
    if(!ff){cout<<"No\n";return 0;}
    int R=0,C=0;
    int t=S;
    while(t%2==0){t/=2,R++;}
    while(t%3==0){t/=3,C++;}
    if(t!=g){cout<<"No\n";return 0;}
    for(int i=1;i<=n;i++){
        if(cntu[i]>R||cntv[i]>C){
            cout<<"No\n";
            return 0;
        }
    }
    for(int i=0;i<=R;i++) memset(cnt[i],0,(C+1)<<3);
    for(int i=1;i<=n;i++) cnt[cntu[i]][cntv[i]]++;
    t=0;
    for(int i=0;i<=R;i++){
        for(int j=0;j<=C;j++){
            start[i][j]=pos[i][j]=t;
            t+=cnt[i][j];
        }
    }
    for(int i=1;i<=n;i++) fl[(int)pos[cntu[i]][cntv[i]]++]=i+1;
    memset(len,0,sizeof(len));tot=0;bool f=0;
    for(int i=0;i<=R&&!f;i++){
        for(int j=0;j<=C;j++){
            ct[j]=len[j]+cnt[i][j];
            for(int k=start[i][j];k<start[i][j]+cnt[i][j];k++) arr[j][(int)len[j]++]=fl[k];
        }
        if(i<R){
            odd[0]=0;
            for(int j=0;j<C;j++) odd[j+1]=(ct[j]+odd[j])%2;
            xt[C+1]=0;
            for(int j=C;j>=0;j--){
                int v=3*xt[j+1]-ct[j];
                if(v<odd[j])v=odd[j];
                if((v&1)!=odd[j]) v++;
                xt[j]=v;
            }
            if((xt[0])||((ct[C]+xt[C])&1)){f=1;break;}
            for(int j=0;j<=C&&!f;j++){
                int t3=(j<C?xt[j+1]:0),su=ct[j]+xt[j],p=0,t2;
                if(len[j]!=su){f=1;break;}
                t2=(su-3*t3)>>1;
                for(int k=0;k<t3;k++){
                    int b=arr[j][p],c=arr[j][p+1],d=arr[j][p+2];p+=3;
                    int mn=min(d,min(b,c));
                    od[tot]=3,o1[tot]=b,o2[tot]=c,o3[tot]=d;tot++;
                    arr[j+1][len[j+1]++]=mn;
                }
                for(int k=0;k<t2;k++){
                    int b=arr[j][p],c=arr[j][p+1];p+=2;
                    od[tot]=2,o1[tot]=b,o2[tot]=c;tot++;
                    arr[j][k]=min(b,c);
                }
                len[j]=t2;
            }
        }
        else{
            xt[0]=0;
            for(int j=0;j<C;j++){
                int su=xt[j]+ct[j];
                if(su%3){f=1;break;}
                xt[j+1]=su/3;
            }
            if(!f&&xt[C]+ct[C]!=1) f=1;
            for(int j=0;j<C&&!f;j++){
                int su=xt[j]+ct[j],p=0;
                if(len[j]!=su){f=1;break;}
                for(int k=0;k<xt[j+1];k++){
                    int b=arr[j][p],c=arr[j][p+1],d=arr[j][p+2];p+=3;
                    int mn=min(d,min(b,c));
                    od[tot]=3,o1[tot]=b,o2[tot]=c,o3[tot]=d;tot++;
                    arr[j+1][len[j+1]++]=mn;
                }
                len[j]=0;
            }
        }
    }
    if(f){cout<<"No\n";return 0;}
    cout<<"Yes\n"<<tot<<'\n';
    for(int k=0;k<tot;k++){
        if(od[k]==3)cout<<"3 "<<o1[k]-1<<' '<<o2[k]-1<<' '<<o3[k]-1<<'\n';
        else cout<<"2 "<<o1[k]-1<<' '<<o2[k]-1<<'\n';
    }
    return 0;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--) solve();
    return 0;
}