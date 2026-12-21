#include<bits/stdc++.h>
#define rep(i,a,b) for(long long (i)=(a);(i)<=(b);(i)++)
#define req(i,a,b) for(long long (i)=(a);(i)>=(b);(i)--)
#define ll long long
#define ull unsigned ll
using namespace std;
#define i128 __int128_t
ll T;
ll a[10],b[10];
ll _a[10];
map<tuple<ll,ll,ll,ll>,bool> mp;
bool flag;
bool quandeng(){ // 这个是用来测试是否全等
	ll tmp1=b[1]-a[1],tmp2=b[3]-a[3],tmp3=b[5]-a[5];
	if(tmp1==tmp2&&tmp2==tmp3){
		tmp1=b[2]-a[2],tmp2=b[4]-a[4],tmp3=b[6]-a[6];
		if(tmp1==tmp2&&tmp2==tmp3){
			return true;
		}
		return false;
	}
	return false;
}
i128 abs(i128 x){
	if(x>0)return x;
	else return -x;
}
i128 gcd(i128 a,i128 b){
	return a%b==0?b:gcd(b,a%b);
}
bool pingyi(){ // 这些是平移计算
	i128 tmpk1=(b[1]-a[1]),tmpk2=(b[2]-a[2]);
	i128 tmpx1=(_a[1]+_a[3]-2*_a[5]);
	i128 tmpx2=(_a[2]+_a[4]-2*_a[6]);
	i128 tmpy1=(_a[1]+_a[5]-2*_a[3]);
	i128 tmpy2=(_a[2]+_a[6]-2*_a[4]);
	i128 tmpz1=(_a[3]+_a[5]-2*_a[1]);
	i128 tmpz2=(_a[4]+_a[6]-2*_a[2]);
	i128 delta1=abs(tmpy1*tmpx2-tmpx1*tmpy2); // 这里把b, c用A表示成一个式子
	i128 delta2=abs(tmpz1*tmpx2-tmpz2*tmpx1);
	i128 delta3=abs(tmpk1*tmpx2-tmpk2*tmpx1);
	if(delta3==0)return true; // 这里就是裴蜀定理
	if(delta1==0&&delta2==0){
		return false;
	}
	if(delta1==0)delta1=delta2;
	else if(delta2==0)delta2=delta1;
	i128 tmp=gcd(delta1,delta2);
	return (delta3 % tmp == 0);
}
bool chk(tuple<i128,i128,i128,i128,i128,i128> tmp){ // 这里是用来检查是否可能平行的
	auto [_1,_2,_3,_4,_5,_6]=tmp;
	a[1]=_1,a[2]=_2,a[3]=_3,a[4]=_4,a[5]=_5,a[6]=_6;
	if(quandeng()){
		if(pingyi()){
			return true;
		}
		return false;
	}
	return false;
}
tuple<i128,i128,i128,i128,i128,i128> calc1(tuple<i128,i128,i128,i128,i128,i128> tmp){ // 改变A
	auto [gyg,wzy,c,d,e,f]=tmp;
	gyg=c+e-gyg,wzy=d+f-wzy;
	return make_tuple(gyg,wzy,c,d,e,f);
}
tuple<i128,i128,i128,i128,i128,i128> calc2(tuple<i128,i128,i128,i128,i128,i128> tmp){ // 改变B
	auto [gyg,wzy,c,d,e,f]=tmp;
	c=gyg+e-c,d=wzy+f-d;
	return make_tuple(gyg,wzy,c,d,e,f);
}
tuple<i128,i128,i128,i128,i128,i128> calc3(tuple<i128,i128,i128,i128,i128,i128> tmp){ // 改变C
	auto [gyg,wzy,c,d,e,f]=tmp;
	e=gyg+c-e,f=wzy+d-f;
	return make_tuple(gyg,wzy,c,d,e,f);
}
tuple<ll,ll,ll,ll> _calc(tuple<i128,i128,i128,i128,i128,i128> tmp){
	auto [_1,_2,_3,_4,_5,_6]=tmp;
//	cout<<_1<<" "<<_2<<" "<<_3<<" "<<_4<<" "<<_5<<" "<<_6<<"\n";
	return make_tuple(_3-_1,_4-_2,_5-_1,_6-_2);
}
void dfs(tuple<i128,i128,i128,i128,i128,i128> tmp){
	// dfs的逻辑大概就是说如果说改图形和原图形平行则结束
	// 否则遍历单纯的变化
	if(flag)return;
	if(chk(tmp)){
		flag=1;
		return;
	}
	if(mp[_calc(tmp)])return;
	mp[_calc(tmp)]=1;
	dfs(calc1(tmp));
	dfs(calc2(tmp));
	dfs(calc3(tmp));
}
int main(){
//	freopen("qwq.txt","r",stdin);
//准确率+=10000%
//准确率+=10000%
//准确率+=10000%
//准确率+=10000%
//准确率+=10000%
	cin>>T;
	while(T--){
		rep(i,1,6)cin>>_a[i];
		rep(i,1,6)cin>>b[i];
		mp.clear();
		flag=false;
		tuple<i128,i128,i128,i128,i128,i128> now=make_tuple(_a[1],_a[2],_a[3],_a[4],_a[5],_a[6]);
		dfs(now);
		if(flag)cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}