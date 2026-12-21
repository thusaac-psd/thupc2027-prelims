#include<iostream>
#include<vector>
#include<cstring>
using namespace std;
const int N=6;
int T,n,p[4000010],f[1<<N][4000010],F[4000010],s[4000010];
vector<int> P[8000010];
inline void update(int I,int v,int J,int S)
{
    // cout<<I<<" "<<v-n<<" "<<J<<" "<<S<<endl;
    int s=S&(1<<11)-(1<<N);
    for(int i=s;;i=i-1&s)
    {
        int j=J|i;
        for(int k=N;k<11;k++)
        {
            if(i&(1<<k))
            {
                j|=1<<I-1-k;
            }
        }
        // cout<<j<<endl;
        for(int k=0;k<P[v].size();k++)
        {
            int t=P[v][k];
            if(t-j>=1)
            {
                // cout<<t<<" "<<j<<" "<<(S&(1<<N)-1)<<endl;
                f[S&(1<<N)-1][t-j]++;
            }
        }
        if(!i)
        {
            break;
        }
    }
}
void dfs(int now,int I,int v,int J,int S)
{
    if((now<<1)==I)
    {
        update(I,v,J,S);
        return;
    }
    if((now<<1)+1==I)
    {
        update(I,v,J,S|(1<<now));
        return;
    }
    dfs(now+1,I,v,J,S|(1<<now));
    dfs(now+1,I,v+(1<<I-1-now)-(1<<now),J|(1<<now),S);
    dfs(now+1,I,v-(1<<I-1-now)+(1<<now),J|(1<<I-1-now),S);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>T;
    while(T--)
    {
        cin>>n;
        for(int i=0;i<=(n<<1);i++)
        {
            P[i].clear();
        }
        for(int i=1;i<=n;i++)
        {
            cin>>p[i];
            s[i]=s[i-1]+(p[i]==i);
            P[i-p[i]+n].emplace_back(p[i]);
        }
        int ans=0;
        for(int i=0;(1<<i)<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                for(int k=0;k<(1<<N);k++)
                {
                    f[k][j]=0;
                }
                F[j]=0;
            }
            dfs(0,i,n,0,0);
            // cout<<f[4][1]<<endl;
            for(int l=0;l<N;l++)
            {
                for(int k=0;k<(1<<N);k++)
                {
                    if(k&(1<<l))
                    {
                        for(int j=1;j<=n;j++)
                        {
                            f[k^(1<<l)][j]+=f[k][j];
                            // if(f[j][k]) cout<<i<<" "<<j<<" "<<k<<" "<<(k^(1<<l))<<endl;
                        }
                    }
                }
            }
            for(int k=0;k<(1<<N)&&k<(1<<i);k++)
            {
                int s=0;
                for(int l=0;l<N&&l<i;l++)
                {
                    if(k&(1<<l))
                    {
                        s|=(1<<l)|(1<<i-1-l);
                    }
                }
                // if(i==2&&k<=1) cout<<k<<" "<<s<<endl;
                // if(i==2&&k==0) cout<<" "<<s<<endl;
                for(int j=s+1;j<=n;j++)
                {
                    // if(i==2&&k==1) cout<<j<<" "<<k<<" "<<f[j][k]<<endl;
                    F[j-s]+=f[k][j];
                    // cout<<f[j][k]<<" ";
                }
                // cout<<endl;
            }
            // return 0;
            for(int j=1;j<=n-(1<<i)+1;j++)
            {
                // if(i==2&&j==1)
                // {
                //     cout<<F[j]<<endl;
                //     return 0;
                // }
                ans=max(ans,F[j]+s[j-1]+s[n]-s[j+(1<<i)-1]);
            }
            // cout<<ans<<endl;
        }
        cout<<ans<<'\n';
    }
    return 0;
}