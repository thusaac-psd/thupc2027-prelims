#include <bits/stdc++.h>
using namespace std;
// struct node{
//     long long int x,y,d;
// };
// long long int gcd(long long int a,long long int b){
//     if(b==0) return a;
//     return gcd(b,a%b);
// }
// long long int lcm(long long int a,long long int b){
//     return (a/gcd(a,b))*b;
// }
// node exgcd(long long int x,long long int y){
//     if(y==0){
//         return {1,0,x};
//     }
//     node nex=exgcd(y,x%y);
//     return {nex.y,nex.x-nex.y*(x/y),nex.d};
// }
struct Vec{
    __int128_t x,y;
    // bool operator<(Vec const &oth) const{
    //     if(x!=oth.x) return x<oth.x;
    //     return y!=oth.y;
    // }
    bool operator==(Vec const &oth) const{
        return x==oth.x&&y==oth.y;
    }
};
struct xz{
    Vec a,b,c;
    // bool operator<(xz const &oth) const{
    //     if(a==oth.a){
    //         if(b==oth.b){
    //             return c<oth.c;
    //         }
    //         else return b<oth.b;
    //     }
    //     else return a<oth.a;
    // }
    bool operator==(xz const &oth) const{
        return a==oth.a&&b==oth.b&&c==oth.c;
    }
};
struct tri{
    Vec fir;
    xz a;
    // bool operator<(tri const &oth) const{
    //     if(fir==oth.fir){
    //         return a<oth.a;
    //     }
    //     else{
    //         return fir<oth.fir;
    //     }
    // }
};
Vec operator+(Vec x,Vec y){
    return {x.x+y.x,x.y+y.y};
}
Vec operator-(Vec x,Vec y){
    return {x.x-y.x,x.y-y.y};
}
xz getxz(Vec a,Vec b,Vec c){
    xz res;
    res.a=a-b;
    res.b=b-c;
    res.c=c-a;
    return res;
}
Vec v[5],tar[5],vv[5];
xz xzst,xzen;
tri trist,trien;
void solve(){
    long long int xx1,yy1,xx2,yy2,xx3,yy3;
    cin>>xx1>>yy1>>xx2>>yy2>>xx3>>yy3;
    v[1].x=xx1;v[1].y=yy1;v[2].x=xx2;v[2].y=yy2;v[3].x=xx3;v[3].y=yy3;
    cin>>xx1>>yy1>>xx2>>yy2>>xx3>>yy3;
    tar[1].x=xx1;tar[1].y=yy1;tar[2].x=xx2;tar[2].y=yy2;tar[3].x=xx3;tar[3].y=yy3;
    xzst=getxz(v[1],v[2],v[3]);
    xzen=getxz(tar[1],tar[2],tar[3]);
    trien={tar[1],xzen};
    bool flag=false;
    if(xzst==xzen){
        trist={v[1],xzst};
        flag=true;
    }
    else{
        vv[1]=v[3]+(v[2]-v[1]);
        vv[2]=v[2];
        vv[3]=v[3];
        xzst=getxz(vv[1],vv[2],vv[3]);
        if(xzst==xzen){
            trist={vv[1],xzst};
            flag=true;
        }
        else{
            vv[1]=v[1];
            vv[2]=v[1]+(v[3]-v[2]);
            vv[3]=v[3];
            xzst=getxz(vv[1],vv[2],vv[3]);
            if(xzst==xzen){
                trist={vv[1],xzst};
                flag=true;
            }
            else{
                vv[1]=v[1];
                vv[2]=v[2];
                vv[3]=v[1]+v[2]-v[3];
                xzst=getxz(vv[1],vv[2],vv[3]);
                if(xzst==xzen){
                    trist={vv[1],xzst};
                    flag=true;
                }
                else{
                    vv[1]=v[2]+v[3]-v[1];
                    vv[2]=v[2];
                    vv[3]=v[3];
                    vv[2]=vv[1]+vv[3]-vv[2];
                    xzst=getxz(vv[1],vv[2],vv[3]);
                    if(xzst==xzen){
                        trist={vv[1],xzst};
                        flag=true;
                    }
                    else{
                        vv[1]=v[1];
                        vv[2]=v[1]+v[3]-v[2];
                        vv[3]=v[3];
                        vv[1]=vv[2]+vv[3]-vv[1];
                        xzst=getxz(vv[1],vv[2],vv[3]);
                        if(xzst==xzen){
                            trist={vv[1],xzst};
                            flag=true;
                        }
                    }
                }
            }
        }
    }
    if(!flag){
        cout<<"No"<<'\n';
        return ;
    }
    //cout<<"OKxz"<<'\n';
    Vec op1=v[1]-v[2]+v[1]-v[3];
    Vec op2=v[2]-v[1]+v[2]-v[3];
    Vec ans=trist.fir-trien.fir;
    // cout<<op1.x<<" "<<op1.y<<'\n';
    // cout<<op2.x<<" "<<op2.y<<'\n';
    // cout<<ans.x<<" "<<ans.y<<'\n';
    if(op1.x<0){
        op1.x=-op1.x;
        op1.y=-op1.y;
    }
    if(op2.x<0){
        op2.x=-op2.x;
        op2.y=-op2.y;
    }
    __int128_t fcres;
    if(op1.x==0){
        if(ans.x%op2.x!=0){
            cout<<"No"<<'\n';
            return ;
        }
        fcres=ans.x/op2.x;
        if(op1.y==0){
            if(ans.y==fcres*op2.y){
                cout<<"Yes"<<'\n';
            }
            else{
                cout<<"No"<<'\n';
            }
            return ;
        }
        else{
            if((ans.y-fcres*op2.y)%op1.y==0){
                cout<<"Yes"<<'\n';
            }
            else{
                cout<<"No"<<'\n';
            }
            return ;
        }
    }
    if(op1.y==0){
        if(ans.y%op2.y!=0){
            cout<<"No"<<'\n';
            return ;
        }
        fcres=ans.y/op2.y;
        if(op1.x==0){
            if(ans.x==fcres*op2.x){
                cout<<"Yes"<<'\n';
            }
            else{
                cout<<"No"<<'\n';
            }
            return ;
        }
        else{
            if((ans.x-fcres*op2.x)%op1.x==0){
                cout<<"Yes"<<'\n';
            }
            else{
                cout<<"No"<<'\n';
            }
            return ;
        }
    }
    op2.x*=op1.y;
    ans.x*=op1.y;
    op2.y*=op1.x;
    ans.y*=op1.x;
    if((ans.y-ans.x)%(op2.y-op2.x)==0){
        fcres=(ans.y-ans.x)/(op2.y-op2.x);
        ans.x/=op1.y;
        op2.x/=op1.y;
        if((ans.x-fcres*op2.x)%op1.x==0){
            cout<<"Yes"<<'\n';
        }
        else{
            cout<<"No"<<'\n';
        }
        return ;
    }
    cout<<"No"<<'\n';
    return ;
    // node res1=exgcd(op1.x,op2.x);
    // node res2=exgcd(op1.y,op2.y);
    // long long int bb1=op1.x/res1.d,aa1=op2.x/res1.d;
    // long long int bb2=op1.y/res2.d,aa2=op2.y/res2.d;
    // if(ans.x%res1.d!=0||ans.y%res2.d!=0){
    //     cout<<"No"<<'\n';
    //     return ;
    // }
    // res1.x*=(ans.x/res1.d);
    // res1.y*=(ans.x/res1.d);
    // bb1*=(ans.x)/res1.d;
    // aa1*=(ans.x)/res1.d;
    // res2.x*=(ans.y/res2.d);
    // res2.y*=(ans.y/res2.d);
    // bb2*=(ans.y)/res2.d;
    // aa2*=(ans.y)/res2.d;
    // long long int add1=-res1.x/aa1,add2=-res2.x/aa2;
    // if(res1.x<0&&res1.x%aa1!=0) add1++;
    // if(res2.x<0&&res2.x%aa2!=0) add2++;
    // res1.x+=add1*aa1;
    // res1.y-=add1*bb1;
    // res2.x+=add2*aa2;
    // res2.y-=add2*bb2;
    // if(res1.x==res2.x&&res1.y==res2.y){
    //     cout<<"Yes"<<'\n';
    // }
    // else{
    //     cout<<"No"<<'\n';
    // }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
/*
0 -8 4 -2 6 -6
0 -8 -6 -10 -4 -14
0 -800000000  400000000  -200000000  600000000  -600000000
0 -800000000 -600000000 -1000000000 -400000000 -1400000000
*/