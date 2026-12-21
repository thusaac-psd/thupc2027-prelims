#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pll=pair<ll,ll>;
using i128=__int128;
const ll maxn=70;
multiset<pll> st;
ll n,flag,sum,a[200010],b[110][110],c[110][110],d[110];
ll cnt,pans1[200010],pans2[200010],pans3[200010];
ll idx,tans1[200010],tans2[200010],tans3[200010];
void addp(ll i,ll j,ll k)
{
    ++cnt,pans1[cnt]=i,pans2[cnt]=j,pans3[cnt]=k;
    if(cnt>n)
        flag=1;
    return;
}
void addt(ll i,ll j,ll k)
{
    ++idx;
    ll minid,tot=i+j+k;
    auto it=st.lower_bound({i,0ll});
    minid=(*it).second;
    tans1[idx]=(*it).second;
    st.erase(it);
    it=st.lower_bound({j,0ll});
    tans2[idx]=(*it).second;
    st.erase(it);
    if(k)
    {
        it=st.lower_bound({k,0ll});
        tans3[idx]=(*it).second;
        st.erase(it);
    }
    else
        tans3[idx]=0;
    st.insert({tot,minid});
    return;
}
int main()
{
    ll i,j,k,l,vis,tnum,tot1,tot2,max2,max3,T;
    scanf("%lld",&T);
    while(T--)
    {
        scanf("%lld",&n);
        sum=0,flag=0,cnt=idx=0;
        for(i=1;i<=n;++i)
        {
            scanf("%lld",&a[i]);
            sum+=a[i];
            st.insert({a[i],i});
        }
        max2=max3=0;
        for(i=1;i<=n;++i)
        {
            if(sum%a[i])
            {
                flag=1;
                break;
            }
            tnum=sum/a[i];
            tot1=0;
            while(tnum%2==0)
                tnum/=2,++tot1;
            tot2=0;
            while(tnum%3==0)
                tnum/=3,++tot2;
            if(tnum!=1)
            {
                flag=1;
                break;
            }
            ++b[tot1][tot2];
            max2=max(max2,tot1);
            max3=max(max3,tot2);
        }
        if(flag)
        {
            printf("No\n");
            st.clear();
            for(i=0;i<=maxn;++i)
                for(j=0;j<=maxn;++j)
                    b[i][j]=c[i][j]=0;
            for(i=0;i<=maxn;++i)
                d[i]=0;
            continue;
        }
        c[0][0]=sum;
        for(i=0;i<=maxn;++i)
        {
            if(i)
                c[i][0]=c[i-1][0]/2;
            for(j=1;j<=maxn;++j)
                c[i][j]=c[i][j-1]/3;
        }
        d[0]=1;
        for(i=0;i<=max2;++i)
        {
            for(j=max3;j>=0;--j)
            {
                while(b[i][j])
                {
                    vis=0;
                    for(k=j;k>=0;--k)
                    {
                        if(d[k])
                        {
                            for(l=k;l<j;++l)
                            {
                                addp(c[i][l+1],c[i][l+1],c[i][l+1]);
                                //printf("!!! %lld %lld %lld\n",i,j,l);
                                if(flag)
                                    break;
                                --d[l],d[l+1]+=3;
                            }
                            --d[j];
                            vis=1;
                            break;
                        }
                    }
                    if(!vis)
                    {
                        flag=1;
                        break;
                    }
                    --b[i][j];
                }
                //printf("??? %lld %lld %lld %lld\n",i,j,b[i][j],cnt);
                if(flag)
                    break;
            }
            if(flag)
                break;
            for(j=0;j<=max3;++j)
            {
                //printf("??? %lld %lld %lld\n",i,j,d[j]);
                for(k=1;k<=d[j];++k)
                    addp(c[i][j]/2,c[i][j]/2,0ll);
                if(flag)
                    break;
                d[j]*=2;
            }
        }
        for(i=0;i<=max3;++i)
        {
            if(d[i])
            {
                flag=1;
                break;
            }
        }
        if(flag)
        {
            printf("No\n");
            st.clear();
            for(i=0;i<=maxn;++i)
                for(j=0;j<=maxn;++j)
                    b[i][j]=c[i][j]=0;
            for(i=0;i<=maxn;++i)
                d[i]=0;
            continue;
        }
        for(i=cnt;i>=1;--i)
            addt(pans1[i],pans2[i],pans3[i]);
        printf("Yes\n");
        printf("%lld\n",idx);
        for(i=1;i<=idx;++i)
        {
            if(!tans3[i])
                printf("2 %lld %lld\n",tans1[i],tans2[i]);
            else
                printf("3 %lld %lld %lld\n",tans1[i],tans2[i],tans3[i]);
        }
        st.clear();
        for(i=0;i<=maxn;++i)
            for(j=0;j<=maxn;++j)
                b[i][j]=c[i][j]=0;
        for(i=0;i<=maxn;++i)
            d[i]=0;
    }
    return 0;
}