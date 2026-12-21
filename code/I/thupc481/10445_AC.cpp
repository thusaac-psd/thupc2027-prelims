#include<bits/stdc++.h>
using namespace std;
typedef long long li;
li t;
bool chk(li px1,li py1,li px2,li py2,li px3,li py3,li pu1,li pv1,li pu2,li pv2,li pu3,li pv3){
    li ly=px1-pu1;
    li lx=py1-pv1;
    if(px2-pu2!=ly)return 0;
    if(px3-pu3!=ly)return 0;
    if(py2-pv2!=lx)return 0;
    if(py3-pv3!=lx)return 0;
    ly=-ly;
    lx=-lx;
    //接下来问题转化：px1-py1 看一维算到 pu1-pv1
    //先找好关系：
    li ps2=px2-px1+px2-px3,pd2=py2-py1+py2-py3;
    li ps3=px3-px1+px3-px2,pd3=py3-py1+py3-py2;
    //我们重新推理可能的 1 坐标 (x1,y1) 表达式
    //它的两种走法: 1-2 + 3-2， 1-3 + 2-3
    //设第一种走 a 步，第二种走 b 步
    //坐标变化量：1-2 *a + 3-2 *a + 1-3 *b + 2-3 *b
    //对应就是 (px2-px1+px2-px3)*a+(px3-px1+px3-px2)*b=ly
    //
    //则增量基于 ps2 & ps3 计算出一组数值
    //pd2 & pd3 再算出一组
    //这里有如果 ps2-ps3 成倍 (6-2)；
    //(4,6) (8,3)
    //ps2a+ps3b,pd2a+pd3b
    //ly,lx
    //(ly*pd3-lx*ps3)/(ps2pd3-pd2ps3) 应该是 a
    if((ly*pd3-lx*ps3)%(ps2*pd3-pd2*ps3))return 0;
    __int128 a=(ly*pd3-lx*ps3)/(ps2*pd3-pd2*ps3);
    // __int128 bb1=a;
    // int ss=0;
    // while(bb1){
    //     bb1/=10;
    //     ss++;
    // }
    // cerr<<ss<<" ";
    //ps2*pd3=pd2*ps3 - 共线
    __int128 b=(ly-a*ps2);
    // bb1=b;
    // ss=0;
    // while(bb1){
    //     bb1/=10;
    //     ss++;
    // }
    // cerr<<ss<<" ";
    __int128 b2=(lx-a*pd2);
    // bb1=b2;
    // ss=0;
    // while(bb1){
    //     bb1/=10;
    //     ss++;
    // }
    // cerr<<ss<<" ";
    if(ps3==0){
        if(b2%pd3)return 0;
        b=b2/pd3;
    }
    else{
        if(b%ps3)return 0;
        b/=ps3;
    }
    if(ps2*a+ps3*b==ly)if(pd2*a+pd3*b==lx){
        // cout<<a<<" "<<b<<" ";
        return 1;
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin>>t;
    while(t--){
        li px1,px2,px3,py1,py2,py3;
        li pu1,pu2,pu3,pv1,pv2,pv3;
        cin>>px1>>py1;
        cin>>px2>>py2;
        cin>>px3>>py3;
        cin>>pu1>>pv1;
        cin>>pu2>>pv2;
        cin>>pu3>>pv3;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px3=px1+px2-px3,py3=py1+py2-py3;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px3=px1+px2-px3,py3=py1+py2-py3;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px3=px1+px2-px3,py3=py1+py2-py3;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px3=px1+px2-px3,py3=py1+py2-py3;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px2=px1+px3-px2,py2=py1+py3-py2;
        // px3=px1+px2-px3,py3=py1+py2-py3;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px3=px1+px2-px3,py3=py1+py2-py3;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // px1=px2+px3-px1,py1=py2+py3-py1;
        // cout<<px1<<" "<<py1<<" "<<px2<<" "<<py2<<" "<<px3<<" "<<py3<<"\n";
        // return 0;
        if(chk(px1,py1,px2,py2,px3,py3,pu1,pv1,pu2,pv2,pu3,pv3)){cout<<"Yes\n";continue;}
        px1=px2+px3-px1,py1=py2+py3-py1;
        if(chk(px1,py1,px2,py2,px3,py3,pu1,pv1,pu2,pv2,pu3,pv3)){cout<<"Yes\n";continue;}
        px1=px2+px3-px1,py1=py2+py3-py1;
        px2=px1+px3-px2,py2=py1+py3-py2;
        if(chk(px1,py1,px2,py2,px3,py3,pu1,pv1,pu2,pv2,pu3,pv3)){cout<<"Yes\n";continue;}
        px2=px1+px3-px2,py2=py1+py3-py2;
        px3=px1+px2-px3,py3=py1+py2-py3;
        if(chk(px1,py1,px2,py2,px3,py3,pu1,pv1,pu2,pv2,pu3,pv3)){cout<<"Yes\n";continue;}
        px2=px1+px3-px2,py2=py1+py3-py2;
        if(chk(px1,py1,px2,py2,px3,py3,pu1,pv1,pu2,pv2,pu3,pv3)){cout<<"Yes\n";continue;}
        px2=px1+px3-px2,py2=py1+py3-py2;
        px1=px2+px3-px1,py1=py2+py3-py1;
        if(chk(px1,py1,px2,py2,px3,py3,pu1,pv1,pu2,pv2,pu3,pv3)){cout<<"Yes\n";continue;}
        px1=px2+px3-px1,py1=py2+py3-py1;
        if(chk(px1,py1,px2,py2,px3,py3,pu1,pv1,pu2,pv2,pu3,pv3)){cout<<"Yes\n";continue;}
        cout<<"No\n";
    }
    return 0;
}