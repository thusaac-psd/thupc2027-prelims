#include<bits/stdc++.h>
using namespace std;
const int N=3e5+5;long long t,n,a[N],b[N],flag=0;queue<int> q;
int main(){
    ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
    cin>>t;while(t--){
        cin>>n;char cc;for(int i=1;i<=n;i++) cin>>cc,a[i]=(cc=='1'),b[i]=0;
		while(q.size()) q.pop();
		// int sum=0;for(int i=1;i<=n;i++) sum+=a[i];
		// if(sum>n/2){
		// 	for(int i=2;i<=n;i=min((int)n,i+3)){
		// 		q.push(i);if(i==n) break;
		// 	}
		// 	for(int i=1;i<=n;i++) a[i]^=1;
		// }
		if(!a[1]&&a[n]){flag=1;for(int i=1;i<=n/2;i++) swap(a[i],a[n-i+1]);}
		if(a[1]){
			int tot=1;while(tot<n&&a[tot+1]) tot++;
			if(tot%3==2) b[1]=b[2]=1,q.push(1);
		}
        for(int i=1;i<n;i++) if(a[i]!=b[i]){
            int l=i,r=i;while(r<n&&a[r+1]) r++;
            while(r-l+1>=3) q.push(l+1),b[l]=b[l+1]=b[l+2]=1,l+=3;
            while(l<=r) q.push(l+1),(l+2<=n?(q.push(l+2),1):b[n]=1),b[l]=1,l++;
            i=r+1;
        }
        // for(int i=1;i<=n;i++) cout<<i<<":"<<b[i]<<" "<<a[i]<<"\n";cout<<"\n";
        if(b[n]!=a[n]||q.size()>=n){cout<<"-1\n";continue;}
        cout<<q.size()<<"\n";while(q.size()) cout<<(flag?n-q.front()+1:q.front())<<" ",q.pop();cout<<"\n";
    }
    return 0;
}
