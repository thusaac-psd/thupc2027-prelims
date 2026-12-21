#include <bits/stdc++.h>
using namespace std;
const int N=4e5+99;
int n, m, a[N];
char s[N];
int main(){
    scanf("%d",&n);
    cout<<(n>>1)+(n&1)<<endl;
    int l=(n>>1);
    for(int i=1;i<=l;i++)
        cout<<i<<' '<<i+l-1<<endl;
    if(n&1)cout<<n<<' '<<n<<endl;
    scanf(" %s",s+1);
    for(int i=1;i<=(n>>1);i++){
    	if(s[i]=='1'){
	        a[i]++,a[i+l]--;
	    }else{
	    	a[i]--,a[i+l]++;
	    }
    }
//    for(int i=1;i<=n;i++)cout << a[i] << ' ';
//    cout << '\n';
	if(n&1){
		if(s[l+1]=='1'){
			return cout << n,0;
		}
	}
    int mx=0,now=n-(n&1);
    for(int i=1;i<=n;i++){
        a[i]+=a[i-1];
        if(a[i]>mx)mx=a[i],now=i;
        //cout << a[i] << ' ';
    }
    //cout << '\n';
    cout<<now<<endl;
    return 0;
}