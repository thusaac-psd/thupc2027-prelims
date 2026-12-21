#include<bits/stdc++.h>
using namespace std;
long long a[200005];
queue<int> g[105][105];
int cn[105][105];
int n;
int m2,m3;
int op1[200005],op2[200005],op3[200005],op4[200005],opn;
void merge2(int i,int j)
{
    cn[i][j]-=2;
    cn[i+1][j]++;
    opn++;
    op1[opn]=2;
    op2[opn]=g[i][j].front(),g[i][j].pop();
    op3[opn]=g[i][j].front(),g[i][j].pop();
    g[i+1][j].push(min(op2[opn],op3[opn]));
}
void merge3(int i,int j)
{
    cn[i][j]-=3;
    cn[i][j+1]++;
    opn++;
    op1[opn]=3;
    op2[opn]=g[i][j].front(),g[i][j].pop();
    op3[opn]=g[i][j].front(),g[i][j].pop();
    op4[opn]=g[i][j].front(),g[i][j].pop();
    g[i][j+1].push(min(op2[opn],min(op3[opn],op4[opn])));
}
int main()
{
    //freopen("2.in","r",stdin);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        cin>>n;
        memset(cn,0,sizeof(cn));
        long long sum=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            sum+=a[i];
        }
        m2=0,m3=0;
        while(sum%2==0)
        {
            sum/=2;
            m2++;
        }
        while(sum%3==0)
        {
            sum/=3;
            m3++;
        }
        for(int i=0;i<=m2;i++)
            for(int j=0;j<=m3;j++)
                while(!g[i][j].empty())
                    g[i][j].pop();
        bool flag=1;
        for(int i=1;i<=n;i++)
        {
            int cn2=0,cn3=0;
            long long x=a[i];
            while(x%2==0)
                x/=2,cn2++;
            while(x%3==0)
                x/=3,cn3++;
            if(x!=sum || cn2>m2 || cn3>m3)
                flag=0;
            g[cn2][cn3].push(i);
            cn[cn2][cn3]++;
        }
        if(!flag)
        {
            cout<<"No\n";
            continue;
        }
        opn=0;
        for(int i=0;i<m2;i++)
        {
            for(int j=m3;j>=0;j--)
            {
                if(cn[i][j]%2)
                {
                    long long lft=1;
                    for(int k=j-1;k>=0;k--)
                    {
                        lft*=3;
                        if(lft<=cn[i][k])
                        {
                            for(int s=1;s<=lft/3;s++)
                                merge3(i,k);
                            for(int s=k+1;s<j;s++)
                                while(cn[i][s]>=3)
                                    merge3(i,s);
                            lft=0;
                            break;
                        }
                        lft-=cn[i][k];
                    }
                }
                while(cn[i][j]>=2)
                    merge2(i,j);
                if(cn[i][j])
                    flag=0;
            }
        }
        for(int i=0;i<m3;i++)
        {
            while(cn[m2][i]>=3)
                merge3(m2,i);
            if(cn[m2][i])
                flag=0;
        }
        if(flag==0)
        {
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        cout<<opn<<'\n';
        for(int i=1;i<=opn;i++)
        {
            if(op1[i]==2)
                cout<<op1[i]<<' '<<op2[i]<<' '<<op3[i]<<'\n';
            else
                cout<<op1[i]<<' '<<op2[i]<<' '<<op3[i]<<' '<<op4[i]<<'\n';
        }
    }
    return 0;
}
