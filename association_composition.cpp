#include <iostream>
#include <string>
using namespace std;

class MedicalRecord{
    private:
    string name;
    int days;
    double roomCharges;
    double treatmentCost;
    public:
    MedicalRecord(string name,int days , double roomCharges,double treatmentCost)
    :name(name),days(days),roomCharges(roomCharges),treatmentCost(treatmentCost){}
    double TotalCost()const{
        double Tcost;
        Tcost = (days*roomCharges)+treatmentCost;
        return Tcost;
    }
    void show()const{
        cout<<"Illness name: "<<name<<endl;
        cout<<"Days: "<<days<<endl;
        cout<<"RoomCharges: "<<roomCharges<<endl;
        cout << "TreatmentCost: " << treatmentCost << endl;
        cout << "Total Bill: " << TotalCost() << endl;
    }
    virtual ~MedicalRecord(){}
};
class PatientAdmission{
    private:
    int admissionId;
    string name;
    string date;
    MedicalRecord M;
    public:
    PatientAdmission(string disease,int days,double roomCharges,double treatmentCost,int admissionId,string date,string name):admissionId(admissionId),
    name(name),date(date),M(disease,days,roomCharges,treatmentCost){}
    void show()const{
        cout<<"Name: "<<name<<endl;
        M.show();
        cout<<"admissionId: "<<admissionId<<endl;
        cout<<"date: "<<date<<endl;
    }
    ~PatientAdmission(){}
};

int main(){
    int n;
    cout<<"enter n "<<endl;
    cin>>n;
    PatientAdmission** P = new PatientAdmission*[n];
    string disease;
    int days;
    double roomCharges;
    double treatmentCost;
    int admissionId;
    string date;
    string name;
    for(int i=0; i<n; i++){
        cout<<"disease: "<<endl;
        cin>>disease;
        cout<<"days: "<<endl;
        cin>>days;
        cout<<"roomCharges: "<<endl;
        cin>>roomCharges;
        cout<<"treatmentCost: "<<endl;
        cin>>treatmentCost;
        cout<<"admissionId: "<<endl;
        cin>>admissionId;
        cout<<"date: "<<endl;
        cin>>date;
        cout<<"name: "<<endl;
        cin.ignore();
        getline(cin, name);
        P[i] = new PatientAdmission(disease,days,roomCharges,treatmentCost,admissionId,date,name);
    }
    for(int i=0; i<n; i++){
        P[i]->show();
    }
    for(int i=0; i<n; i++){
        delete P[i];
    }
    delete[] P;
    return 0;
}