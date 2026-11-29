#include<iostream>
#include<string>
#include<map>
#include<iomanip>

namespace moduleA
{
using namespace std;

const int MAX=1000;

class Crop
{
private:
    string name;

public:
    Crop()
    {
        name="Wheat";}

    string getName()
    {
        return name;}
};

class Location
{
private:
    string district;

public:
    Location(string d)
    {
        district=d;
    }

    string getDistrict()
    {
        return district;
    }};

class Farmer
{
private:
    int farmerID;
    string name;
    Crop crop;
    Location location;
    float acres;

public:
    Farmer(int id,string n,string d,float a):location(d)
    {
        farmerID=id;
        name=n;
        acres=a; }

    int getID()
    {
        return farmerID; }

    string getName()
    {
        return name;
    }

    float getAcres()
    {
        return acres;
    }

    string getDistrict()
    {
        return location.getDistrict();
    }

    void display()
    {
        cout<<"\nFarmer ID: "<<farmerID;
        cout<<"\nName: "<<name;
        cout<<"\nDistrict: "<<location.getDistrict();
        cout<<"\nCrop: "<<crop.getName();
        cout<<"\nCultivated Area: "<<acres<<" acres\n";
    } };

class WeatherRecord
{
public:
    float rainfall[30];
    float temperature[5];
};

class InsurancePolicy
{
protected:
    int policyID;
    int farmerID;
    string coveragePeriod;
    string severity;
    float acres;
    float premiumRate;
    float sumInsured;

public:
    InsurancePolicy(int p,int f,string s,float a,float rate,float payout)
    {
        policyID=p;
        farmerID=f;
        severity=s;
        acres=a;
        premiumRate=rate;
        sumInsured=payout*a;
        coveragePeriod="February-March"; }

    virtual string getType()=0;
    virtual string getThreshold()=0;
    virtual bool checkTrigger(WeatherRecord w)=0;

    virtual ~InsurancePolicy()
    { }

    int getPolicyID()
    {
        return policyID;  }

    int getFarmerID() { return farmerID; }
    string getSeverity() { return severity; }

    float getSumInsured()
    {
        return sumInsured;
    }

    float getGrossPremium()
    {
        return premiumRate*acres;
    }

    float getPurePremium()
    {
        return getGrossPremium()/1.20;
    }

    void display()
    {
        cout<<"\nPolicy ID: "<<policyID;
        cout<<"\nFarmer ID: "<<farmerID;
        cout<<"\nPolicy Type: "<<getType();
        cout<<"\nSeverity: "<<severity;
        cout<<"\nCoverage Period: "<<coveragePeriod;
        cout<<"\nTrigger: "<<getThreshold();
        cout<<"\nSum Insured: Rs. "<<sumInsured;
        cout<<"\nGross Premium: Rs. "<<getGrossPremium();
        cout<<"\nPure Premium: Rs. "<<getPurePremium()<<"\n";
    }
};

class DroughtPolicy:public InsurancePolicy
{
public:
    DroughtPolicy(int p,int f,string s,float a,float rate,float payout)
    :InsurancePolicy(p,f,s,a,rate,payout)
    { }

    string getType()
    {
        return "Drought";
    }

    string getThreshold()
    {
        if(severity=="Low")
            return "5 to 8 mm rainfall in 30 days";

        return "Below 5 mm rainfall in 30 days";
    }

    bool checkTrigger(WeatherRecord w)
    {
        float total=0;

        for(int i=0;i<30;i++)
        {
            total=total+w.rainfall[i];
        }

        cout<<"\nTotal Rainfall: "<<total<<" mm";

        if(severity=="Low")
            return total>=5 && total<=8;

        return total<5;
    }
};

class HeatPolicy:public InsurancePolicy
{
public:
    HeatPolicy(int p,int f,string s,float a,float rate,float payout)
    :InsurancePolicy(p,f,s,a,rate,payout)
    {
    }

    string getType()
    {
    return "Excessive Heat";
    }

    string getThreshold()
    {
    if(severity=="Low")
     return "35 to 37 C for 3 days within 5 days";

    return "38 C or above for 3 days within 5 days";
    }

    bool checkTrigger(WeatherRecord w)
    {
        int count=0;

        for(int i=0;i<5;i++)
        {
            if(severity=="Low" && w.temperature[i]>=35 && w.temperature[i]<=37)
                count++;
            else if(severity=="Extreme" && w.temperature[i]>=38)
                count++;
        }   return count>=3;
    } };

class InsuranceSystem
{
private:
    map<int,Farmer> farmers;

    InsurancePolicy* policies[MAX];
    int policyCount;

    int undoStack[MAX];
    int top;

    int nextFarmerID;
    int nextPolicyID;

public:
    InsuranceSystem()
    {
        nextFarmerID=1001;
        nextPolicyID=501;
        policyCount=0;
        top=-1;
    }

    ~InsuranceSystem()
    {
        for(int i=0;i<policyCount;i++)
        {
            delete policies[i];
        }
    }

    void registerFarmer()
    {
        string name;
        string district;
        float acres;
        int choice;

        if(farmers.size()>=MAX)
        {
            cout<<"\nFarmer Limit Reached!";
            return;
        }

        cout<<"\nEnter Farmer Name: ";
        cin.ignore();
        getline(cin,name);

        cout<<"\nSelect District:";
        cout<<"\n1. Bahawalnagar";
        cout<<"\n2. Bahawalpur";
        cout<<"\n3. Rahim Yar Khan";
        cout<<"\nEnter Choice: ";
        cin>>choice;

        if(choice==1)
            district="Bahawalnagar";
        else if(choice==2)
            district="Bahawalpur";
        else if(choice==3)
            district="Rahim Yar Khan";
        else
        {
            cout<<"\nInvalid District!";
            return;
        }

        cout<<"\nEnter Cultivated Area: ";
        cin>>acres;

        if(acres<=0)
        {
            cout<<"\nInvalid Area!";
            return;
        }

        int id=nextFarmerID++;

        farmers.insert(make_pair(id,Farmer(id,name,district,acres)));

        cout<<"\nFarmer Registered Successfully!";
        cout<<"\nFarmer ID: "<<id<<"\n";
    }

    void displayFarmers()
    {
        if(farmers.empty())
        {
            cout<<"\nNo Farmers Registered!\n";
            return;
        }

        for(map<int,Farmer>::iterator it=farmers.begin();it!=farmers.end();it++)
        {
            it->second.display();
        } }

    void searchFarmer()
    {
        int id;

        cout<<"\nEnter Farmer ID: ";
        cin>>id;

        map<int,Farmer>::iterator it=farmers.find(id);

        if(it!=farmers.end())
        {
            cout<<"\nFarmer Found!";
            it->second.display();
        }
        else
            cout<<"\nFarmer Not Found!\n";
    }

    void sortFarmers()
    {
        if(farmers.empty())
        {
            cout<<"\nNo Farmers Available!\n";
            return;
        }

        int sortedIDs[MAX];
        int count=0;

        for(map<int,Farmer>::iterator it=farmers.begin();it!=farmers.end();it++)
        {
            sortedIDs[count]=it->first;
            count++;
        }

        for(int i=0;i<count;i++)
        {
        for(int j=i+1;j<count;j++)
            {
                map<int,Farmer>::iterator a=farmers.find(sortedIDs[i]);
                map<int,Farmer>::iterator b=farmers.find(sortedIDs[j]);

                if(a->second.getName()>b->second.getName())
                {
                    int temp=sortedIDs[i];
                    sortedIDs[i]=sortedIDs[j];
                    sortedIDs[j]=temp;
                }
            } }

        cout<<"\nFarmers Sorted Alphabetically:\n";

        for(int i=0;i<count;i++)
        {
            map<int,Farmer>::iterator it=farmers.find(sortedIDs[i]);
            it->second.display();
        } }

    void createPolicy()
    {
        int farmerID;
        int type;
        int level;

        if(policyCount>=MAX)
        {
            cout<<"\nPolicy Limit Reached!";
            return;
        }

        cout<<"\nEnter Farmer ID: ";
        cin>>farmerID;

        map<int,Farmer>::iterator it=farmers.find(farmerID);

        if(it==farmers.end())
        {
            cout<<"\nFarmer Not Found!\n";
            return;
        }

        cout<<"\nSelect Policy:";
        cout<<"\n1. Drought";
        cout<<"\n2. Excessive Heat";
        cout<<"\nEnter Choice: ";
        cin>>type;

        cout<<"\nSelect Severity:";
        cout<<"\n1. Low";
        cout<<"\n2. Extreme";
        cout<<"\nEnter Choice: ";
        cin>>level;

        if((type!=1 && type!=2) || (level!=1 && level!=2))
        {
            cout<<"\nInvalid Choice!\n";
            return;
        }

        string severity;
        float rate;
        float payout;

        if(level==1)
        {
            severity="Low";
            rate=1000;
            payout=25000;
        }
        else
        {
            severity="Extreme";
            rate=2500;
            payout=100000;
        }
        int id=nextPolicyID++;
        float acres=it->second.getAcres();

        if(type==1)
            policies[policyCount]=new DroughtPolicy(id,farmerID,severity,acres,rate,payout);
        else
            policies[policyCount]=new HeatPolicy(id,farmerID,severity,acres,rate,payout);

        policyCount++;

        top++;
        undoStack[top]=id;

        cout<<"\nPolicy Created Successfully!";
        policies[policyCount-1]->display();
    }

    InsurancePolicy* findPolicy(int id)
    {
        for(int i=0;i<policyCount;i++)
        {
            if(policies[i]->getPolicyID()==id)
                return policies[i];
        }

        return NULL;
    }
    void displayPolicies()
    {
        if(policyCount==0)
        {
            cout<<"\nNo Policies Available!\n";
            return;
        }

        for(int i=0;i<policyCount;i++)
        {
            policies[i]->display();
        }
    }

    void comparePolicies()
    {
        int id1,id2;

        cout<<"\nEnter First Policy ID: ";
        cin>>id1;

        cout<<"\nEnter Second Policy ID: ";
        cin>>id2;

        InsurancePolicy* p1=findPolicy(id1);
        InsurancePolicy* p2=findPolicy(id2);

        if(p1==NULL || p2==NULL)
        {
            cout<<"\nPolicy Not Found!\n";
            return;
        }

        cout<<"\n----- FIRST POLICY -----";
        p1->display();

        cout<<"\n----- SECOND POLICY -----";
        p2->display();
    }

    void undoLastPolicy()
    {
        if(top==-1)
        {
            cout<<"\nNothing to Undo!\n";
            return;
        }

        int id=undoStack[top];
        top--;

        for(int i=0;i<policyCount;i++)
        {
            if(policies[i]->getPolicyID()==id)
            {
                delete policies[i];

           for(int j=i;j<policyCount-1;j++)  {
                    policies[j]=policies[j+1]; }

                policyCount--;

                cout<<"\nLast Policy Removed!";
                cout<<"\nPolicy ID: "<<id<<"\n";
                return;
            }
        }
    }

    int getPolicyCount() const { return policyCount; }
    InsurancePolicy* getPolicyAt(int index) { return (index >= 0 && index < policyCount) ? policies[index] : NULL; }
    string getFarmerDistrict(int id) { map<int,Farmer>::iterator it=farmers.find(id); return it == farmers.end() ? string("") : it->second.getDistrict(); }
    InsuranceSystem(const InsuranceSystem&) = delete;
    InsuranceSystem& operator=(const InsuranceSystem&) = delete;

    void menu()
    {
        int choice;

        do
        {
            cout<<"\n\n========== FARMER & POLICY MANAGEMENT ==========";
            cout<<"\n1. Register Farmer";
            cout<<"\n2. Display All Farmers";
            cout<<"\n3. Search Farmer";
            cout<<"\n4. Sort Farmers";
            cout<<"\n5. Create Insurance Policy";
            cout<<"\n6. Display All Policies";
            cout<<"\n7. Compare Policies";
            cout<<"\n8. Undo Last Policy";
            cout<<"\n0. Exit";
            cout<<"\nEnter Choice: ";
            cin>>choice;

            switch(choice)
            {
                case 1:
                    registerFarmer();
                    break;

                case 2:
                    displayFarmers();
                    break;

                case 3:
                    searchFarmer();
                    break;

                case 4:
                    sortFarmers();
                    break;

                case 5:
                    createPolicy();
                    break;

                case 6:
                    displayPolicies();
                    break;

                case 7:
                    comparePolicies();
                    break;

                case 8:
                    undoLastPolicy();
                    break;

                case 0:
                    cout<<"\nThank You!";
                    break;

                default:
                    cout<<"\nInvalid Choice!";
            }

        }while(choice!=0);
    }
};

InsuranceSystem& sharedSystem() { static InsuranceSystem instance; return instance; }

}
