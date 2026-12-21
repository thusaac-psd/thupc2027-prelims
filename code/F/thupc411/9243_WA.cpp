#include<bits/stdc++.h>
using namespace std;
#define int long long
int sum,T,n,a[200010],cnt[200010],use1[200010],use2[200010];
vector<int>v,d;
bool check(int x){
	int pos=lower_bound(d.begin(),d.end(),x)-d.begin();
	if(pos==(long long)d.size()||d[pos]!=x)
		return false;
	return true;
}
int Find(int x){
	int pos=lower_bound(v.begin(),v.end(),x)-v.begin();
	if(pos<v.size()&&v[pos]==x)
		return pos;
	return (long long)v.size();
}
queue<int> q[200010];
struct node{
	int k;
	vector<int> id;
};
vector<node>ans;
void Clear(){
	for(int i=0;i<v.size();i++){
        use1[i]=use2[i]=0;
        cnt[i]=0;
        while(!q[i].empty())
            q[i].pop();
    }
	v.clear();
	ans.clear();
	sum=0;
    

}
void solve(){
	Clear();
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>a[i],sum+=a[i];
	
	for(int i=1;i<=n;i++){
		if(sum%a[i]||!check(sum/a[i])){
			cout<<"No\n";
			return ;
		}
	}
	for(int i=0;i<d.size();i++){
		if(d[i]>sum)
			break;
		if(sum%d[i]==0){
            // cout<<"!!!"<<sum/d[i]<<"\n";
			v.push_back(sum/d[i]);
        }
			
	}
    sort(v.begin(),v.end());
	for(int i=1;i<=n;i++){
		int pos=Find(a[i]);
		if(pos==(long long)v.size()||v[pos]!=a[i]){
			cout<<"No\n";
			return ;
		}
        // cout<<"!!!";
        // cout<<"!!!"<<pos<<"\n";
		cnt[pos]++;
	}
	for(int i=1;i<=n;i++)
		q[Find(a[i])].push(i);
	// cout<<"!!!\n";
	
	for(int i=0;i<v.size();i++){
        // cout<<"qwqawa"<<i<<" "<<cnt[3]<<"\n";
		if(v[i]>=sum)
			break;
		int pos=Find(v[i]);
		if(cnt[pos]==0)
			continue;
		if(cnt[pos]==1){
			cout<<"No\n";
			return ;
		}
        // cout<<"!!!!"<<i<<" ";
		int pos2=Find(v[i]*2),pos3=Find(v[i]*3);
        // cout<<v[pos2]<<" "<<pos2<<" "<<cnt[pos2]<<"\n";
		bool flag2=0,flag3=0,awa=0;
		int ans1=-1,ans2=-1;
		if(pos2!=(long long)v.size()&&v[pos2]==v[i]*2)
			flag2=1;
		if(pos3!=(long long)v.size()&&v[pos3]==v[i]*3)
			flag3=1;
        // cout<<"qwq"<<flag2<<" "<<flag3<<"\n";
		if(!flag2&&!flag3){
			cout<<"No\n";
			return ;
		}
		if(flag2&&flag3){
			int qwq=2*cnt[pos]%3;
			for(int x=qwq;2*x<=cnt[pos];x+=3){
				int y=(cnt[pos]-2*x)/3;
				if(y<0)
					break;
				bool flag=1;
				if(v[pos2]<sum&&cnt[pos2]+x==1)
					flag=0;
				if(v[pos3]<sum&&cnt[pos3]+y==1){
					bool Flag=0;
					if((3*v[i])%2==0){
						int pwq=3*v[i]/2;
						int rnf=Find(pwq);
						if(rnf!=v.size()&&cnt[rnf]){
							Flag=1;	
						}
					}
					if(flag)
						flag=Flag;
				}
                // cout<<"qwq"<<x<<" "<<y<<" "<<cnt[pos2]+x<<" "<<cnt[pos3]+y<<" "<<flag<<"\n";
				if(flag){
					ans1=x,ans2=y;
					awa=1;
					break;
				}
			}
		}
		else if(flag2){
			if(cnt[pos]%2){
				cout<<"No\n";
				return ;
			}
			// cout<<cnt[pos2]<<" "<<cnt[pos]/2<<"\n";
			bool flag=1;
			if(v[pos2]<sum&&cnt[pos2]+cnt[pos]/2==1)
				flag=0;
            // cout<<"!!!"<<flag<<"\n";
			if(flag){
				ans1=cnt[pos]/2;
				ans2=0;
				awa=1;
			}
		}
		else{
			if(cnt[pos]%3){
				cout<<"No\n";
				return ;
			}
			bool flag=1;
			if(v[pos3]<sum&&cnt[pos3]+cnt[pos]/3==1){
				bool Flag=0;
				if((3*v[i])%2==0){
					int pwq=3*v[i]/2;
					int rnf=Find(pwq);
					if(rnf!=v.size()&&cnt[rnf])
						Flag=1;	
				}
				if(flag)
					flag=Flag;
			}
			if(flag){
				ans1=0;
				ans2=cnt[pos]/3;
				awa=1;
			}
		}
        // cout<<awa<<" "<<i<<"\n";
		if(!awa){
			cout<<"No\n";
			return ;
		}
        // cout<<i<<" "<<ans1<<" "<<ans2<<" "<<pos2<<" "<<pos3<<"\n";
		use1[i]=ans1;
		use2[i]=ans2;
		if(flag2)
			cnt[pos2]+=ans1;
		if(flag3)
			cnt[pos3]+=ans2;
	}
	// cout<<"!!!\n";
	int rt=Find(sum);
	if(rt==v.size()||cnt[rt]!=1){
		cout<<"No\n";
		return ;
	}
//	cout<<"!!!\n";
	for(int i=0;i<v.size();i++){
		if(v[i]==sum)
			break;
		int pos2=Find(2*v[i]);
		int pos3=Find(3*v[i]);
		if(pos2!=v.size()&&v[pos2]==v[i]*2)
			for(int j=0;j<use1[i];j++){
				if(q[i].size()<2){
					cout<<"No\n";
					return ;
				}
				int tmp1=q[i].front();
				q[i].pop();
				int tmp2=q[i].front();
				q[i].pop();
				int qwq=min(tmp1,tmp2);
				ans.push_back({2,{tmp1,tmp2}});
				q[pos2].push(qwq); 
			}
		if(pos3!=v.size()&&v[pos3]==v[i]*3)
			for(int j=0;j<use2[i];j++){
				if(q[i].size()<3){
					cout<<"No\n";
					return ;
				}
				int tmp1=q[i].front();
				q[i].pop();
				int tmp2=q[i].front();
				q[i].pop();
				int tmp3=q[i].front();
				q[i].pop();
				int qwq=min({tmp3,tmp1,tmp2});
				ans.push_back({3,{tmp1,tmp2,tmp3}});
				q[pos3].push(qwq); 
			}
	}
	if(q[rt].size()!=1){
		cout<<"No\n";
		return ;
	}
	cout<<"Yes\n";
	cout<<ans.size()<<"\n";
	for(auto x:ans){
		cout<<x.k<<" ";
		for(auto y:x.id)
			cout<<y<<" ";
		cout<<"\n";
	}
}
signed main(){
	for(int i=1;i<=1000000000000000000ll;i*=2){
		
		for(int j=1;j<=1000000000000000000ll;j*=3){
			if(i>1000000000000000000ll/j)
				break;
			d.push_back(i*j);
		}
	}
	sort(d.begin(),d.end());
    // cout<<v[0]<<" "<<v[1]<<" "<<v[2]<<" "<<v[3]<<"\n";
	cin>>T;
	while(T--)
		solve();
	
	return 0;
}