#include <iostream>
#include <vector>
#define ll long long
#define R(a,b,c) for(ll a=b;a<=c;a++)
#define E(a,b,c) for(ll a=b;a>=c;a--)
using namespace std;
ll cf[100025];

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll n;
	cin>>n;
	if(n%2==0){
		cout<<n/2<<endl;
		R(i,1,n/2)cout<<i<<" "<<i+n/2-1<<endl;
		bool y=1;
		R(i,1,n/2){
			char x;
			cin>>x;
			if(x=='1'){
				cf[i]++;
				cf[i+n/2]--;
				y=0;
			}
			else{
				cf[i]-=1e5;
				cf[i+n/2]+=1e5;
			} 
		}
		if(y){
			cout<<n<<endl;
			return 0;
		}
		R(i,1,n)cf[i]+=cf[i-1];
		ll ma=0,mid=0;
		R(i,1,n){
			if(cf[i]>ma){
				ma=cf[i];
				mid=i;
			}
		}
		cout<<mid<<endl;
	}
	else{
		cout<<n/2+1<<endl;
		R(i,1,n/2+1)cout<<i<<" "<<i+n/2<<endl;
		R(i,1,n/2+1){
			char x;
			cin>>x;
			if(x=='1'){
				cf[i]++;
				cf[i+n/2+1]--;
			}
			else{
				cf[i]-=1e5;
				cf[i+n/2+1]+=1e5;
			} 
		}
		R(i,1,n)cf[i]+=cf[i-1];
		ll ma=0,mid=0;
		R(i,1,n){
			if(cf[i]>ma){
				ma=cf[i];
				mid=i;
			}
		}
		cout<<mid<<endl;
	}
	return 0;
}
