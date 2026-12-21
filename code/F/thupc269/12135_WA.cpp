#include<bits/stdc++.h>
using namespace std;
// #define fileio
#define IOS
void ___()
{
#ifdef fileio
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
#ifdef IOS
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    #define endl '\n'
#endif
}
#define ll long long
#define fi first
#define se second
typedef pair<int,int> pii;
const int _mxn=2e5+5;
int n;
ll a[_mxn];
pair<ll,pii> del23(ll x)
{
    int c2=0,c3=0;
    while(x%2==0)
        x/=2,c2++;
    while(x%3==0)
        x/=3,c3++;
    return make_pair(x,make_pair(c2,c3));
}
ll qpow(ll x,ll n)
{
    ll res=1;
    while(n>0)
    {
        if(n&1)
            res=res*x;
        x=x*x;
        n>>=1;
    }
    return res;
}
struct answer{int op,i,j,k;};
int main()
{
    ___();
    int _;
    cin>>_;
    while(_--)
    {
        cin>>n;
        ll sum=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            sum+=a[i];
        }
        auto tmp=del23(sum);
        ll dsum=tmp.fi;
        int x=tmp.se.fi,y=tmp.se.se;//sum=dsum*2^x*3^y
        while(dsum%2==0)
            dsum/=2,x++;
        while(dsum%3==0)
            dsum/=3,y++;
        bool ok=true;
        for(int i=1;i<=n;i++)
        {
            auto tmpa=del23(a[i]);
            if(tmpa.fi!=dsum||sum%a[i]!=0||del23(sum/a[i]).fi!=1||tmpa.se.fi>x||tmpa.se.se>y)
            {
                ok=false;
                break;
            }
        }
        if(!ok)
        {
            cout<<"No"<<endl;
            continue;
        }
        vector<ll> val;
        for(int i=0;i<=x;i++)
            for(int j=0;j<=y;j++)
                val.push_back(dsum*qpow(2,i)*qpow(3,j));
        sort(val.begin(),val.end());
        val.erase(unique(val.begin(),val.end()),val.end());
        int vn=val.size();
        vector<vector<ll> > buc(vn);
        for(int i=1;i<=n;i++)
        {
            int idx=lower_bound(val.begin(),val.end(),a[i])-val.begin();
            buc[idx].push_back(i);
        }
        vector<answer> ans;
        bool ansed=false;
        for(int i=0;i<vn;i++)
        {
            int bn=buc[i].size();
            if(bn>0)
                sort(buc[i].begin(),buc[i].end());
            if(val[i]==sum)
            {
                if(bn==1)
                {
                    ansed=true;
                    cout<<"Yes"<<endl;
                    cout<<ans.size()<<endl;
                    for(auto it:ans)
                    {
                        cout<<it.op<<" ";
                        if(it.op==2)
                            cout<<it.i<<" "<<it.j<<endl;
                        else
                            cout<<it.i<<" "<<it.j<<" "<<it.k<<endl;
                    }
                    break;
                }
                else
                {
                    ansed=true;
                    cout<<"No"<<endl;
                    break;
                }
            }
            if(bn==0)
                continue;
            if(bn==1)
            {
                    ansed=true;
                cout<<"No"<<endl;
                break;
            }
            int p=-1,q=-1;
            for(int pp=0;pp<=min(bn/2,67);pp++)
            {
                int r=bn-2*pp;
                if(r<0)
                    break;
                if(r%3!=0)
                    continue;
                int qq=r/3;
                if(2*val[i]>sum&&pp>0||3*val[i]>sum&&qq>0)
                    continue;
                bool ok=true;
                if(pp==1)
                {
                    if(2*val[i]!=sum)
                    {
                        int sz2=0;
                        if(2*val[i]<=sum)
                        {
                            int idx2=lower_bound(val.begin(),val.end(),2*val[i])-val.begin();
                            sz2=buc[idx2].size();
                        }
                        if(sz2==0)
                            ok=false;
                    }
                }
                if(ok&&qq==1)
                {
                    if(3*val[i]!=sum)
                    {
                        int sz3=0;
                        if(3*val[i]<=sum)
                        {
                            int idx3=lower_bound(val.begin(),val.end(),3*val[i])-val.begin();
                            sz3=buc[idx3].size();
                        }
                        if(sz3==0)
                            ok=false;
                    }
                }
                if(ok)
                {
                    p=pp,q=qq;
                    break;
                }
            }
            if(p==-1)
            {
                    ansed=true;
                cout<<"No"<<endl;
                break;
            }
            int ptr=0;
            while(p--)
            {
                int ii=buc[i][ptr],jj=buc[i][ptr+1];
                ptr+=2;
                ans.push_back({2,ii,jj,0});
                int idx2=lower_bound(val.begin(),val.end(),2*val[i])-val.begin();
                buc[idx2].push_back(ii);
            }
            while(q--)
            {
                int ii=buc[i][ptr],jj=buc[i][ptr+1],kk=buc[i][ptr+2];
                ptr+=3;
                ans.push_back({3,ii,jj,kk});
                int idx3=lower_bound(val.begin(),val.end(),3*val[i])-val.begin();
                buc[idx3].push_back(ii);
            }
        }
        if(!ansed)
        {
            cout<<"No"<<endl;
        }
    }
    return 0;
}