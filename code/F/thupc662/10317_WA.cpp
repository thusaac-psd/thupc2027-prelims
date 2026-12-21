#include <bits/stdc++.h>
using namespace std;
#define int long long
int pw2[70],pw3[70];
int pw[70][70];
int a[201000];
int rc[70][70],dc[70][70];
int v[70][70];
stack<int> xh[70][70];
void clear1(int n,int m)
{
    for (int i=0;i<=n;i++){
        for(int j=0;j<=m;j++) {
            rc[i][j]=dc[i][j]=v[i][j]=0;
            while (!xh[i][j].empty()) xh[i][j].pop();
        }
    }
}
bool dfs(int n,int m)
{
    /*
    cerr<<n<<' '<<m<<'\n';
    for (int i=0;i<=n;i++){
        for (int j=0;j<=m;j++) cerr<<v[i][j]<<' ';
        cerr<<'\n';
    }
        */
    if(n==0){
        if (m==0){
            if (v[0][0]==0) return true;
            return false;
        }
        for (int i=0;i<m;i++){
            if (v[0][i]<0) return false;
            if (v[0][i]%3==0){
                rc[0][i]+=v[0][i]/3;
                v[0][i+1]+=v[0][i]/3;
            }
            else return false;
        }
        if (v[0][m]==0) return true;
        return false;
    }
    if (m==0){
        if (n==0){
            if (v[0][0]==0) return true;
            return false;
        }
        for (int i=0;i<n;i++){
            if (v[i][0]<0) return false;
            if (v[i][0]%3==0){
                dc[i][0]+=v[i][0]/3;
                v[i+1][0]+=v[i][0]/3;
            }
            else return false;
        }
        if (v[n][0]==0) return true;
        return false;
    }
    for (int i=0;i<m;i++){
        if (v[n][i]!=0) {
            if (v[n][i]<0){
                dc[n-1][i]-=v[n][i];
                v[n-1][i]+=2ll*v[n][i];
            }
            else{
                int ad=0;
                if (v[n][i]%3==1) ad=2;
                if (v[n][i]%3==2) ad=1;
                dc[n-1][i]+=ad;
                v[n-1][i]-=2*ad;
                v[n][i]+=ad;
                rc[n][i]+=v[n][i]/3;
                v[n][i+1]+=v[n][i]/3;
            }
        }
    }
    for (int i=0;i<n;i++){
        if (v[i][m]!=0) {
            if (v[i][m]<0){
                rc[i][m-1]-=v[i][m];
                v[i][m-1]+=3ll*v[i][m];
            }
            else{
                int ad=0;
                if (v[i][m]%2==1) ad=1;
                rc[i][m-1]+=ad;
                v[i][m-1]-=3*ad;
                v[i][m]+=ad;
                dc[i][m]+=v[i][m]/2;
                v[i+1][m]+=v[i][m]/2;
            }
        }
    }
    if (v[n][m]>0) return false;
    v[n-1][m-1]+=v[n][m]*6;
    rc[n-1][m-1]-=2*v[n][m];
    dc[n-1][m]-=v[n][m];
    return dfs(n-1,m-1);
}
void solve()
{
    int n;
    cin>>n;
    int g=0;
    for (int i=1;i<=n;i++) {
        cin>>a[i];
        g=__gcd(a[i],g);
    }
    int sum=0;
    int mxx=0,mxy=0;
    for(int i=1;i<=n;i++){
        a[i]/=g;
        sum+=a[i];
        int x=0,y=0;
        while (a[i]%2==0) {
            x++;
            a[i]/=2;
        }
        while (a[i]%3==0){
            y++;
            a[i]/=3;
        }
        mxx=max(mxx,x);
        mxy=max(mxy,y);
        xh[x][y].push(i);
        v[x][y]++;
        if (a[i]!=1) {
            cout<<"No\n";
            clear1(69,69);
            return ;
        }
    }
    //cout<<sum<<'\n';
    int N=0,M=0;
    while (sum%2==0) {
        N++;
        sum/=2;
    }
    while (sum%3==0){
        M++;
        sum/=3;
    }
    //cout<<N<<' '<<M<<'\n';
    v[N][M]=-1;
    if (sum!=1){
        cout<<"No\n";
        clear1(69,69);
        return ;
    }
    if (N<mxx||M<mxy){
        cout<<"No\n";
        clear1(69,69);
        return ;
    }
    if (dfs(N,M)) {
        cout<<"Yes\n";
        int ct=0;
        for (int i=0;i<=N;i++){
            for (int j=0;j<=M;j++) ct+=rc[i][j]+dc[i][j];
        }
        cout<<ct<<'\n';
        for (int k=0;k<=N+M;k++){
            for (int i=0;i<=k;i++){
                int j=k-i;
                //cerr<<rc[i][j]<<' '<<dc[i][j]<<' '<<xh[i][j].size()<<'\n';
                for (int t=0;t<rc[i][j];t++){
                    vector<int> seq;
                    for (int tt=0;tt<3;tt++) {
                        seq.push_back(xh[i][j].top());
                        xh[i][j].pop();
                    }
                    sort(seq.begin(),seq.end());
                    cout<<3<<' '<<seq[0]<<' '<<seq[1]<<' '<<seq[2]<<'\n';
                    xh[i][j+1].push(seq[0]);
                }
                for (int t=0;t<dc[i][j];t++){
                    vector<int> seq;
                    for (int tt=0;tt<2;tt++) {
                        seq.push_back(xh[i][j].top());
                        xh[i][j].pop();
                    }
                    sort(seq.begin(),seq.end());
                    cout<<2<<' '<<seq[0]<<' '<<seq[1]<<'\n';
                    xh[i+1][j].push(seq[0]);
                }
            }
        }
        clear1(69,69);
        return ;
    }
    else {
        cout<<"No\n";
        clear1(69,69);
        return ;
    }
}
signed main()
{
    //cerr<<6<<'\n';
    pw2[0]=1;
    for (int i=1;;i++){
        pw2[i]=pw2[i-1]*2ll;
        if (pw2[i]>1e18) break;
    }
    pw3[0]=1;
    for (int i=1;;i++){
        pw3[i]=pw3[i-1]*3ll;
        if (pw3[i]>1e18) break;
    }
    //cerr<<6<<'\n';
    for (int i=0;i<70;i++){
        if (pw2[i]==0||pw2[i]>1e18) break;
        for (int j=0;j<70;j++){
            int x=pw2[i]*pw3[j];
            pw[i][j]=x;
            if (pw[i][j]>1e18) break;
        }
    }
    int T;
    cin>>T;
    while (T--) solve();
    return 0;
}