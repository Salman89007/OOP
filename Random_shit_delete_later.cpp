#include <iostream>
using namespace std;
class A{
    private:
    string name;
    int id;
    public:
    A(string name,int id) : name(name),id(id){}
    ~A(){}


};
class B{
    private:
    int calculations;
    public:
    A a;
    B(string name,int id,int calculations): A(name,id),calculations(calculations){}

};
int main(){

}