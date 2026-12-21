#include<bits/stdc++.h>
using namespace std;
stack<int>a[110][50];
int tmp[110][50];
long long val[200010];
long long gcd(long long i,long long j){
	return j?gcd(j,i%j):i;
}
struct op{
	int tp,x,y,z;
};
vector<op>ans;
int pop(stack<int>&s,int c){
	if(c==2){
		int u=s.top();
		s.pop();
		int v=s.top();
		s.pop();
		ans.push_back({2,u,v,0});
		return min(u,v);
	}else{
		int u=s.top();
		s.pop();
		int v=s.top();
		s.pop();
		int w=s.top();
		s.pop();
		ans.push_back({3,u,v,w});
		return min(u,min(v,w));
	}
}
signed main(){
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		for(int i=0;i<=60;i++){
			for(int j=0;j<=40;j++){
				tmp[i][j]=0;
				while(!a[i][j].empty())a[i][j].pop();
			}
		}
		long long g=0,sum=0;
		for(int i=1;i<=n;i++){
			cin>>val[i];
			g=gcd(g,val[i]);
		}
		int ok=1;
		for(int i=1;i<=n;i++){
			val[i]/=g; 
			sum+=val[i];
			int c1=0,c2=0;
			while(val[i]%2==0)val[i]/=2,c1++;
			while(val[i]%3==0)val[i]/=2,c2++;
			if(val[i]!=1)ok=0;
			a[c1][c2].push(i);
		}
		int s1=0,s2=0;
		while(sum%2==0)s1++,sum/=2;
		while(sum%3==0)s2++,sum/=3;
		if(sum!=1)ok=0;
		if(!ok){
			cout<<"No"<<endl;
			continue;
		}
		ans.clear();
		for(int i=0;i<=60;i++){
			if(i==s1){
				for(int j=0;j<s2;j++){
					if(a[i][j].size()%3)ok=0;
					else while(a[i][j].size())a[i][j+1].push(pop(a[i][j],3));
				}
				break;
			}
			long long rq=0;
			for(int j=40;j>=0;j--){
				if(a[i][j].size()>=rq){
					int d=(a[i][j].size()-rq)/2;
					while(d--)a[i+1][j].push(pop(a[i][j],2));
					rq=(a[i][j].size()-rq)%2;
				}else rq-=a[i][j].size();
				tmp[i][j]=rq;
				rq*=3;
				if(rq>n)ok=0;
			}
			if(rq)ok=0;
			if(!ok)break;
			for(int j=0;j<40;j++){
				int d=tmp[i][j+1];
				while(d--)a[i][j+1].push(pop(a[i][j],3));
//				cout<<i<<' '<<j<<' '<<a[i][j].size()<<endl;
				if(!a[i][j].empty())a[i+1][j].push(pop(a[i][j],2));//,cout<<i<<' '<<j<<endl;
			}
		}
		if(ok){
			cout<<"Yes"<<endl;
			for(auto j:ans){
				if(j.tp==2){
					if(j.x>j.y)swap(j.x,j.y);
					cout<<2<<' '<<j.x<<' '<<j.y<<endl;
				}else{
					if(j.x>j.y)swap(j.x,j.y);
					if(j.y>j.z)swap(j.z,j.y);
					if(j.x>j.y)swap(j.x,j.y);
					cout<<3<<' '<<j.x<<' '<<j.y<<' '<<j.z<<endl;
				}
			}
		}else cout<<"No"<<endl;
	}
	return 0;
}