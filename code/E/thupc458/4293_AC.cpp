#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m,a[100005];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
    m=n/2+n%2;
	cout<<m<<"\n";
    cout.flush();
	for(int i=1;i<=m;i++){
        cout<<i<<" "<<i+m-1<<"\n";
		cout.flush();
	}
	for(int i=1;i<=m;i++){
        char x;
		cin>>x;
		a[i]=x-'0';
	}
	for(int i=1;i<=m;i++){
		if(a[i]){
			int ans;
			for(int j=i+1;j<=m;j++){
                if(!a[j]){
                    ans=j-1;
					cout<<ans<<"\n";
			        cout.flush();
			        return 0;
				}
			}
			cout<<i+m-1;
			return 0;
		}
	}
	cout<<n<<"\n";
	cout.flush();
	return 0;
}