#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
int m;
int l[100010],r[100010];
int md[20][100010];

void sol(int dep,int nl,int nr){
    if(nl>=nr) return;
    int mid=nl+(nr-nl)/2;
    int lmid=nl+(mid-nl)/2;
    int rmid=mid+1+(nr-mid-1)/2;
    if(nl<mid || mid+1<nr){
        ++m;
        l[m]=lmid+1,r[m]=rmid;
    }
    if(nl<mid) sol(dep+1,nl,mid);
    if(mid+1<nr) sol(dep+1,mid+1,nr);
    return;
}
string s;

int sm[100010];

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    cin >> n;
    ++m;
    l[m]=1;
    int mid=1+(n-1)/2;
    r[m]=mid;
    md[0][1]=mid;
    sol(0,1,n);
    cout << m << endl;
    for(int i=1;i<=m;++i){
        cout << l[i] << ' ' << r[i] << endl;
    }
    cin >> s;
    s=' '+s;
    for(int i=1;i<=m;++i){
        if(s[i]=='1'){
            sm[l[i]]++;
            sm[r[i]+1]--;
        }else{
            sm[1]++;
            sm[l[i]]--;
            sm[r[i]+1]++;
            sm[n+1]--;
        }
    }
    for(int i=1;i<=n;++i){
        sm[i]+=sm[i-1];
    }
    for(int i=1;i<=n;++i){
        if(sm[i]==m){
            cout << i << endl;
            break;
        }
    }
    return 0;
}