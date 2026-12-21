#include<cstdio>
#include<algorithm>
#include<queue>
#include<vector>
using namespace std;
int T,n,cnt,ans[200005][4];
long long a[200005],sum,tot;
bool f;
struct P{
    int p;
    long long a;
    bool operator<(const P x)const{
        if(a==x.a)return p>x.p;
        return a>x.a;
    }
};
priority_queue<P>q;
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        while(!q.empty())q.pop();
        sum=cnt=0;
        f=true;
        for(int i=1;i<=n;i++){
            scanf("%lld",&a[i]);
            q.push((P){i,a[i]});
            sum+=a[i];
        }
        for(int i=1;i<=n;i++){
            if(sum%a[i])f=false;
            tot=sum/a[i];
            while(tot%2==0)tot/=2;
            while(tot%3==0)tot/=3;
            if(tot>1)f=false;
        }
        while((int)q.size()>1){
            long long t=q.top().a;
            vector<int>s;
            s.clear();
            while(!q.empty() && q.top().a==t){
                s.push_back(q.top().p);
                q.pop();
            }
            if((int)s.size()<2){
                f=false;
                break;
            }
            while((int)s.size()>0){
                if((int)s.size()!=2 && (int)s.size()!=4 && sum%(3*t)==0){
                    cnt++;
                    ans[cnt][0]=3;
                    ans[cnt][3]=s.back();
                    s.pop_back();
                    ans[cnt][2]=s.back();
                    s.pop_back();
                    ans[cnt][1]=s.back();
                    s.pop_back();
                    q.push((P){ans[cnt][1],t*3});
                }
                else{
                    cnt++;
                    ans[cnt][0]=2;
                    ans[cnt][2]=s.back();
                    s.pop_back();
                    ans[cnt][1]=s.back();
                    s.pop_back();
                    q.push((P){ans[cnt][1],t*2});
                }
            }
        }
        if(!f)printf("No\n");
        else{
            printf("Yes\n");
            printf("%d\n",cnt);
            for(int i=1;i<=cnt;i++){
                printf("%d ",ans[i][0]);
                for(int j=1;j<=ans[i][0];j++)printf("%d ",ans[i][j]);
                printf("\n");
            }
        }
    }
    return 0;
}