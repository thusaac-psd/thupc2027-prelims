#include<bits/stdc++.h>
using namespace std;

int T,n;
string s;
vector<int>ans;
vector<array<int,3>>vec;

void Getvec()
{
    vec.clear();
    int cnt=1;
    for(int i=2;i<=n;i++)
        if(s[i]!=s[i-1])
            vec.push_back({s[i-1]-'0',i-cnt,cnt}),
            cnt=1;
        else
            ++cnt;
    vec.push_back({s[n]-'0',n-cnt+1,cnt});
}

int main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>T;
    while(T--)
    {
        ans.clear();
        vec.clear();
        cin>>n>>s;
        s=" "+s;
        int flag=(s[1]==s[2]|s[n]==s[n-1]);
        for(int i=3;i<=n;i++)
            flag|=s[i-2]==s[i-1]&&s[i-1]==s[i];
        if(!flag)
        {
            cout<<"-1\n";
            continue;
        }
        int irev=0;
        Getvec();
        if(s[1]!=s[2]&&s[n]!=s[n-1])
        {
            int p=0;
            for(int i=0;i<vec.size();i++)
                if(vec[i][2]>=3)
                {
                    p=vec[i][1]+1;
                    break;
                }
            for(int i=p;i>=3;i--)
                ans.push_back(i),
                s[i]^=1,
                s[i-1]^=1,
                s[i+1]^=1;
            Getvec();
        }
        if(s[1]!=s[2])
        {
            irev=1;
            reverse(s.begin(),s.end());
            s.pop_back();
            s=" "+s;
            Getvec();
        }
        reverse(vec.begin(),vec.end());
        while(vec.size()>1)
        {
            int m=vec.size();
            if(vec[m-2][2]==3)
            {
                int c=vec[m-1][0],now=vec[m-1][2];
                vec.pop_back();
                vec.pop_back();
                ans.push_back(now+2);
                if(!vec.size())
                {
                    vec.push_back({c,1,now+3});
                    break;
                }
                else
                    vec[m-3][2]+=now+3;
                continue;
            }
            if(vec[m-2][2]>3)
            {
                ans.push_back(vec[m-1][2]+2);
                vec[m-1][2]+=3;
                vec[m-2][2]-=3;
                continue;
            }
            if(vec[m-2][2]==2)
            {
                int c=vec[m-1][0],now=vec[m-1][2];
                if(now==n-2)
                {
                    ans.push_back(n);
                    vec.pop_back();
                    vec[0][0]=c;
                    vec[0][1]=1;
                    vec[0][2]=n;
                    break;
                }
                if(now<=4)
                {
                    vec.pop_back();
                    vec.pop_back();
                    if(now==2)
                        ans.push_back(1);
                    if(now==3)
                        ans.push_back(2);
                    if(now==4)
                        ans.push_back(2),
                        ans.push_back(2),
                        ans.push_back(3);
                    vec.push_back({c^1,1,now+2});
                    continue;
                }
                ans.push_back(now-1);
                ans.push_back(now);
                --vec[m-1][2];
                ++vec[m-2][2];
                continue;
            }
            int c=vec[m-1][0],now=vec[m-1][2];
            vec.pop_back();
            vec.pop_back();
            ans.push_back(now-1);
            ans.push_back(now);
            if(!vec.size())
            {
                vec.push_back({c,1,now+1});
                break;
            }
            else
                vec[m-3][2]+=now+1;
        }
        if(vec[0][0])
        {
            int p=1;
            if(n%3==1)
                ans.push_back(1),
                p=3;
            while(p+1<=n)
                ans.push_back(p+1),
                p+=3;
        }
        if(irev)
            for(int&x:ans)
                x=n-x+1;
        reverse(ans.begin(),ans.end());
        cout<<ans.size()<<"\n";
        for(int x:ans)
            cout<<x<<" ";
        cout<<"\n";
    }
}