#include <iostream>
#include <vector>
#include <string>
using namespace std;

int n=0,q=0;
class Dog{
public:
    long long ci;
    long long ti;
    int id;
    bool sleep;
    Dog* front;
    Dog* next;
    Dog(){}
    Dog(int c0,int t0,int id0):ci(c0),ti(t0),id(id0),sleep(false){}
    int SleepCheck(int slamount,int T){
        if(slamount>=ci||T==ti){
            front->next=next;
            next->front=front;
            sleep=true;
        }
        return sleep;
    }
};
Dog head;
Dog enddog;
vector<Dog*> doglist;
void fresh(){
    for(int i = 1;i<n;i++){
        doglist[i]->sleep=false;
        doglist[i-1]->next=doglist[i];
        doglist[i]->front=doglist[i-1];
    }
    doglist[0]->sleep=false;
    doglist[0]->front=&head;
    head.next=doglist[0];
    doglist[n-1]->next=&enddog;
    enddog.front=doglist[n-1];
}
long long caltime(){
    fresh();
    long long C=0,T=0;
    while(C<n){
        long long cnexttime=n;
        bool if_enter_sleep=false;
        /*
        for(int i=0;i<q;i++){
            if(!doglist[i]->sleep){
                int sleepstatus=doglist[i]->SleepCheck(C,T);
                if(sleepstatus){
                    if_enter_sleep=true;
                }
                cnexttime+=sleepstatus;
            }
            else{
                cnexttime+=1;
            }
        }*/
        Dog* current=head.next;
        while(!(current==&enddog)){
            int sleepstatus=current->SleepCheck(C,T);
            if(sleepstatus){
                if_enter_sleep=true;
            }
            else{
                cnexttime-=1;
            }
            current=current->next;
        }
        if(!if_enter_sleep){
            T+=1;
            bool dea=true;
            current=head.next;
            while(!(current==&enddog)){
                if (current->ti!=-1){
                    dea=false;
                    break;
                }
                current=current->next;
            }
            if(dea){
                return -1;
            }
        }
        C=cnexttime;
    }
    return T;
}
int main() {
    cin>>n>>q;
    string result="";
    for(int i=0;i<n;i++){
        long long ci,ti;
        cin>>ci>>ti;
        Dog* d=new Dog(ci,ti,i);
        doglist.push_back(d);
    }
    result += (to_string(caltime())+'\n');
    for(int i=0;i<q;i++){
        int id;
        long long ci,ti;
        cin>>id>>ci>>ti;
        doglist[id-1]->ci=ci;
        doglist[id-1]->ti=ti;
        result += (to_string(caltime())+'\n');
    }
    cout<<result;
    return 0;
}
