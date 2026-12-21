#include<iostream>
#include<map>
#include<cassert>
#include<stack>
#include<queue>
using namespace std;
long long T;
long long n;
long long mp[100][100];
long long pre[100][100];
long long a[200010];
struct node2 {
    long long num;
    vector<long long>v;
};
queue<node2>q;
long long gcd(long long x,long long y) {
    if (x%y==0) return y;
    return gcd(y,x%y);
}
long long qpow(long long x,long long y) {
    long long res=1;
    while (y) {
        if (y&1) res*=x;
        x*=x;
        y>>=1;
    }
    return res;
}
struct node {
    long long num2,num3,cnt,dir;
};
stack<node>s1,s2;
map<long long,stack<long long>>mmp;
void clear() {
    while (!q.empty()) q.pop();
    for (long long i=0;i<=90;i++) {
        for (long long j=0;j<=90;j++) {
            pre[i][j]=mp[i][j]=0;
        }
    }
    while (!s1.empty()) s1.pop();
    while (!s2.empty()) s2.pop();
    mmp.clear();
}
void print() {
    for (int i=0;i<=5;i++) {
        for (int j=0;j<=5;j++) {
            cout<<mp[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<endl;
}
void work(long long x,long long y) {
    // cout<<"------------------"<<x<<" "<<y<<endl;


    // print();
    for (long long i=0;i<=x;i++) {
        for (long long j=0;j<=y;j++) {
            pre[i][j]=mp[i][j];
        }
    }
    for (long long i=x-1;i>=0;i--) {
        mp[i][y]+=2*mp[i+1][y];
        mp[i+1][y]=0;
    }
    for (long long i=1;i<=x;i++) {
        if (mp[i-1][y]-pre[i-1][y]*(pre[i-1][y]>0)>0) {
            mp[i][y]+=(mp[i-1][y]-pre[i-1][y]*(pre[i-1][y]>0))/2;
            // s2.push({i-1,y,mp[i-1][y]/2});
            mp[i-1][y]=pre[i-1][y]*(pre[i-1][y]>0)+(mp[i-1][y]-pre[i-1][y]*(pre[i-1][y]>0))%2;
        }
    }
    for (long long i=x-1;i>=0;i--) {
        s1.push({i,y,2*(pre[i+1][y]-mp[i+1][y]),2});
        pre[i][y]+=2*(pre[i+1][y]-mp[i+1][y]);
        pre[i+1][y]=mp[i+1][y];
    }

    // print();
    for (long long i=0;i<=x;i++) {
        for (long long j=0;j<=y;j++) {
            pre[i][j]=mp[i][j];
        }
    }
    for (long long i=y-1;i>=0;i--) {
        mp[x][i]+=3*mp[x][i+1];
        mp[x][i+1]=0;
    }
    for (long long i=1;i<=y;i++) {
        if ((mp[x][i-1]-pre[x][i-1]*(pre[x][i-1]>0))>0){
            mp[x][i]+=(mp[x][i-1]-pre[x][i-1]*(pre[x][i-1]>0))/3;
            // s2.push({x,i-1,mp[x][i-1]/3});
            mp[x][i-1]=pre[x][i-1]*(pre[x][i-1]>0)+(mp[x][i-1]-pre[x][i-1]*(pre[x][i-1]>0))%3;
        }
    }
    for (long long i=y-1;i>=0;i--) {
        s1.push({x,i,3*(pre[x][i+1]-mp[x][i+1]),3});
        pre[x][i]+=3*(pre[x][i+1]-mp[x][i+1]);
        pre[x][i+1]=mp[x][i+1];
    }


    // print();
    if (x>0&&y>0) {
        mp[x-1][y-1]+=mp[x][y]*6;
        s1.push({x-1,y,mp[x][y]*2,2});
        s1.push({x-1,y-1,mp[x][y]*6,3});
        for (long long i=0;i<x;i++) {
            if (mp[i][y]<0) continue;
            mp[i][y-1]+=mp[i][y]*3;
            s2.push({i,y-1,mp[i][y]*3,3});
            mp[i][y]=0;
        }
        for (long long i=0;i<y;i++) {
            if (mp[x][i]<0) continue;
            mp[x-1][i]+=mp[x][i]*2;
            s2.push({x-1,i,mp[x][i]*2,2});
            mp[x][i]=0;
        }
        mp[x][y]=0;
        while (!s2.empty()) {
            s1.push(s2.top());
            s2.pop();
        }
        work(x-1,y-1);
    }else if (x>0) {
        for (long long i=0;i<=y;i++) {
            if (mp[x][i]<0) continue;
            mp[x-1][i]+=mp[x][i]*2;
            s2.push({x-1,i,mp[x][i]*2,2});
            mp[x][i]=0;
        }
        while (!s2.empty()) {
            s1.push(s2.top());
            s2.pop();
        }
        work(x-1,y);
    }else if (y>0) {
        for (long long i=0;i<=x;i++) {
            if (mp[i][y]<0) continue;
            mp[i][y-1]+=mp[i][y]*3;
            s2.push({i,y-1,mp[i][y]*3,3});
            mp[i][y]=0;
        }
        while (!s2.empty()) {
            s1.push(s2.top());
            s2.pop();
        }
        work(x,y-1);
    }
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>T;
    while (T--){
        clear();
        long long g=0;
        cin>>n;
        long long sum=0;
        for (long long i=1;i<=n;i++) {
            cin>>a[i];
            if (g==0) g=a[i];
            else g=gcd(a[i],g);
        }
        for (long long i=1;i<=n;i++) {
            a[i]/=g;
            mmp[a[i]].push(i);
            sum+=a[i];
            // cout<<a[i]<<" ";
        }
        // cout<<endl;
        long long flag=0;
        for (long long i=1;i<=n;i++) {
            long long p=sum/a[i];
            long long cnt2=0,cnt3=0;
            while (p%2==0) p/=2,cnt2++;
            while (p%3==0) p/=3,cnt3++;
            if (p!=1) {
                cout<<"No\n";
                flag=1;
                break;
            }
            cnt2=0,cnt3=0;
            while (a[i]%2==0) a[i]/=2,cnt2++;
            while (a[i]%3==0) a[i]/=3,cnt3++;
            if (a[i]!=1) {
                cout<<"No\n";
                flag=1;
                break;
            }
            mp[cnt2][cnt3]--;
        }
        if (flag) continue;
        long long cnt2=0,cnt3=0;
        while (sum%2==0) sum/=2,cnt2++;
        while (sum%3==0) sum/=3,cnt3++;
        mp[cnt2][cnt3]++;
        // print();
        work(cnt2,cnt3);
        // print();
        for (long long i=0;i<=90;i++) {
            for (long long j=0;j<=90;j++) {
                if (mp[i][j]) flag=1;
            }
        }
        if (flag) {
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        while (!s1.empty()) {
            node now=s1.top();
            s1.pop();
            if (now.cnt==0) continue;
            long long number=qpow(2,now.num2)*qpow(3,now.num3);
            // cout<<now.num2<<" "<<now.num3<<" "<<now.cnt<<":"<<number<<" - "<<now.dir<<endl;
            for (long long k=now.dir;k<=now.cnt;k+=now.dir) {
                long long qmin=1e15;
                node2 ans;
                ans.num=now.dir;
                for (long long i=1;i<=now.dir;i++) {
                    // if (!mmp[number].empty()) {
                    //     cout<<"LLL\n";
                    //     cout<<now.cnt<<" "<<number<<endl;
                    // }
                    // assert(!mmp[number].empty());
                    if (mmp[number].empty()) {
                        cout<<"LLL";
                        return 0;
                    }
                    qmin=min(qmin,mmp[number].top());
                    ans.v.push_back(mmp[number].top());
                    mmp[number].pop();
                }
                mmp[number*now.dir].push(qmin);
                q.push(ans);
            }
        }
        cout<<q.size()<<"\n";
        while (!q.empty()) {
            node2 now=q.front();
            q.pop();
            cout<<now.num<<" ";
            for (long long i=1;i<=now.num;i++) {
                cout<<now.v[i-1]<<" ";
            }
            cout<<"\n";
        }
    }
    return 0;
}
/*
2
8
1 1 1 2 2 2 3 6

6
1 1 1 1 1 1

1
3
1 2 3

1
18
1 1 1 1 1 1
1 1 1 1 1 1
1 1 1 1 1 1

1
9
1 1 1 1 1 1 3 9 18

1
12
1 1 1 3 3 3 3 3 12 12 12 18
*/