#include<bits/stdc++.h>
using namespace std;
struct node_num{
	int id;
	int lst;
	long long val;
	bool operator <(const node_num x)const{
		if(val==x.val)
			return id<x.id;
		return val<x.val;
	}
};
set<node_num>st2,sta;
int ans[200001][4];
int vis[200001];
void era(node_num x){
	if(x.lst==0)
		sta.erase(x);
	else
		sta.erase(x),st2.erase(x);
}
void ins(node_num x){
	if(x.lst==0)
		sta.insert(x);
	else
		sta.insert(x),st2.insert(x);
}
int main(){
	int t;
	cin>>t;
	while(t--){
		st2.clear();
		sta.clear();
		int n;
		cin>>n;
		for(int i=1;i<=n;i++){
			vis[i]=0;
			long long x;
			cin>>x;
			sta.insert(node_num{i,0,x});
		}
		int cnt=0;
		while(cnt!=n-1){
			node_num x=*sta.begin();era(x);
			node_num y=*sta.begin();
//			if(x.val==y.val){
//				era(y);
//				ans[++cnt][0]=2,ans[cnt][1]=min(x.id,y.id),ans[cnt][2]=max(x.id,y.id);
//				ins(node_num{min(x.id,y.id),cnt,x.val*2});
//			}else{
			set<node_num>::iterator it=st2.lower_bound(node_num{0,0,x.val*2});
			if(it!=st2.end()&&(*it).val==x.val*2){
				node_num z=*it;
				era(z);
				vis[z.lst]=1;
				ans[++cnt][0]=3;
				int ls[3];
				ls[0]=ans[z.lst][1],ls[1]=ans[z.lst][2],ls[2]=x.id;
				sort(ls,ls+3);
				for(int i=1;i<=3;i++)
					ans[cnt][i]=ls[i-1];
				ins(node_num{ls[0],0,x.val*3});					
			}else if(x.val==y.val){
				era(y);
				ans[++cnt][0]=2,ans[cnt][1]=min(x.id,y.id),ans[cnt][2]=max(x.id,y.id);
				ins(node_num{min(x.id,y.id),cnt,x.val*2});				
			}else
				break;
			//}
		}
		if(cnt<n-1)
			cout<<"No"<<endl;
		else{
			cout<<"Yes"<<endl;
			vis[0]=0;
			for(int i=1;i<n;i++)
				vis[0]+=vis[i];
			cout<<n-1-vis[0]<<endl;
			for(int i=1;i<n;i++){
				if(vis[i])
					continue;
				if(ans[i][0]==3)
					cout<<"3 "<<ans[i][1]<<" "<<ans[i][2]<<" "<<ans[i][3]<<endl;
				else
					cout<<"2 "<<ans[i][1]<<" "<<ans[i][2]<<endl;
			}
		}
	}
	return 0;
}