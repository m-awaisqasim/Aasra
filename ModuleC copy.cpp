#include <iostream>
#include <string>
#include <set>
#include <cmath>
using namespace std;

namespace moduleC{

// Payout
class Payout{
public:
    double amount;
    Payout(){ amount=0;}
    double calculateDrought(double S, double Rs, double Re, double R){
        if (S <= 0 || Rs <= Re) return 0;
        double ratio = ((Rs - R)/(Rs - Re));

        if (ratio < 0) ratio = 0;
        if (ratio > 1) ratio = 1;
        return (S*ratio);
    }

    double calculateHeat(double S, double Hs, double He, double H){
        if (S <= 0 || He <= Hs) return 0;
        double ratio =((H - Hs)/(He - Hs));

        if (ratio < 0) ratio = 0;
        if (ratio > 1) ratio = 1;
        return (S*ratio);
    }

    double calculateTotal(double droughtAmount, double heatAmount, double S){
        amount=droughtAmount+heatAmount;
        if (amount > S) amount = S;
        if (amount < 0) amount = 0;
        return amount;
    }
};

class PayoutRequest{
public:
    int eventKey; int policyID; int seasonYear;
    double sumInsured; double rainfall; double rainfallBenchmark; double severeDrought;
    double heatIndex; double heatStart; double severeHeat;

    PayoutRequest(){
        eventKey = 0; policyID = 0; seasonYear = 0; sumInsured = 0;
        rainfall = 0; rainfallBenchmark = 0; severeDrought = 0;
        heatIndex = 0;heatStart = 0; severeHeat = 0;
    }};

class PayoutQueue{
    static const int SIZE=10;
    PayoutRequest queue[SIZE];
    int front; int rear; int count;
    public:
    PayoutQueue(){
        front = -1;rear = -1; count = 0;}

    bool isEmpty(){ return front == -1;}
    bool isFull(){ return count == SIZE;}
    void enqueue(PayoutRequest request){
        if (isFull()){
            cout << "Payout queue is full. Request not added.\n";
            return;}
        if (front == -1) front = 0;

        rear = (rear+1)%SIZE;
        queue[rear] = request; count++;
    }

    bool dequeue(PayoutRequest &request){
        if (isEmpty()){
            cout << "Payout queue is empty.\n";
            return false;}
        request = queue[front];

        if (front == rear) front = rear = -1;
        else front=((front + 1)%SIZE);
        count--;
        return true;
    }
};

class Transaction{
    public:
    int policyID; int eventKey;int year;
    double payoutAmount;
    Transaction(){
        policyID = 0; eventKey = 0; year = 0;
        payoutAmount = 0;
    }};

struct TransactionNode{
    Transaction data;
    TransactionNode *next;
};

class TransactionHistory{
    TransactionNode *head;
    
    public:
    TransactionHistory(){ head = NULL;}

    void append(Transaction transaction){
        TransactionNode *new_node = new TransactionNode;
        new_node->data = transaction;
        new_node->next = NULL;

        if (head == NULL){
            head = new_node; return;
        }

        TransactionNode *ptr = head;
        while (ptr->next != NULL) ptr = ptr->next;
        ptr->next = new_node;
    }

    void display(){
        if (head == NULL){
            cout << "No transactions recorded.\n"; return;}

        TransactionNode *ptr = head;
        cout << "\n--- Transaction History ---\n";
        while (ptr!=NULL){
            cout << "Policy ID: " << ptr->data.policyID << " Year: " << ptr->data.year << " , and Payout: PKR " << ptr->data.payoutAmount << endl;
            ptr = ptr->next;
        }
    }

    ~TransactionHistory(){
        TransactionNode *ptr = head;
        while (ptr != NULL){
            TransactionNode *temp = ptr;
            ptr = ptr->next;
            delete temp;
        }
    }
};

// ------------------------------------------------------------
// 5. BST FOR DUPLICATE EVENT CHECKING
// This follows the recursive BST lecture structure.
// Store the request's unique eventKey, NOT its payout amount.
// ------------------------------------------------------------
struct BSTNode
{
    int data;
    BSTNode *left;
    BSTNode *right;
};

BSTNode *createNode(int value)
{
    BSTNode *newNode = new BSTNode;
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BSTNode *insert(BSTNode *root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    // Equal key: do not insert again.

    return root;
}

bool search(BSTNode *root, int value)
{
    if (root == NULL)
        return false;

    if (root->data == value)
        return true;

    if (value < root->data)
        return search(root->left, value);

    return search(root->right, value);
}

BSTNode *findMin(BSTNode *root)
{
    if (root == NULL)
        return NULL;

    while (root->left != NULL)
        root = root->left;

    return root;
}

BSTNode *deleteNode(BSTNode *root, int value)
{
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else
    {
        if (root->left == NULL)
        {
            BSTNode *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL)
        {
            BSTNode *temp = root->left;
            delete root;
            return temp;
        }

        BSTNode *temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

void inorder(BSTNode *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

void deleteTree(BSTNode *root)
{
    if (root != NULL)
    {
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
    }
}

// ------------------------------------------------------------
// 6. PERFORMANCE REPORT
// ------------------------------------------------------------
class PerformanceReport
{
public:
    void show(double totalPremiums, double totalPayouts)
    {
        double lossRatio = 0;
        double remainingPremiumIncome = totalPremiums - totalPayouts;

        if (totalPremiums > 0)
            lossRatio = (totalPayouts / totalPremiums) * 100;

        cout << "\n--- INSURER PERFORMANCE REPORT ---\n";
        cout << "Total Premiums: PKR " << totalPremiums << endl;
        cout << "Total Payouts:  PKR " << totalPayouts << endl;
        cout << "Loss Ratio: " << lossRatio << "%\n";
        cout << "Remaining Premium Income: PKR "
             << remainingPremiumIncome << endl;
        cout << "Note: Remaining premium income is not automatically profit.\n";
    }
};

// ------------------------------------------------------------
// 9. PAYOUT MANAGER
// Queue -> duplicate BST check -> calculation -> linked history
// ------------------------------------------------------------
class PayoutManager
{
private:
    PayoutQueue requests;
    TransactionHistory history;
    BSTNode *eventTree;
    double totalPremiums;
    double totalPayouts;

public:
    PayoutManager()
    {
        eventTree = NULL;
        totalPremiums = 0;
        totalPayouts = 0;
    }

    void addPremium(double premium)
    {
        if (premium > 0)
            totalPremiums = totalPremiums + premium;
    }

    void addRequest(PayoutRequest request)
    {
        requests.enqueue(request);
    }

    void processRequests()
    {
        PayoutRequest request;
        Payout payoutCalculator;

        while (!requests.isEmpty())
        {
            requests.dequeue(request);
            if (search(eventTree, request.eventKey))
            {
                cout << "Duplicate event. Skipped: "
                     << request.eventKey << endl;
                continue;
            }

            double droughtPayout = payoutCalculator.calculateDrought(
                request.sumInsured, request.rainfallBenchmark,
                request.severeDrought, request.rainfall);

            double heatPayout = payoutCalculator.calculateHeat(
                request.sumInsured, request.heatStart,
                request.severeHeat, request.heatIndex);

            double finalAmount = payoutCalculator.calculateTotal(
                droughtPayout, heatPayout, request.sumInsured);

            // Record event key only after the request is accepted.
            eventTree = insert(eventTree, request.eventKey);

            Transaction transaction;
            transaction.policyID = request.policyID;
            transaction.eventKey = request.eventKey;
            transaction.year = request.seasonYear;
            transaction.payoutAmount = finalAmount;

            history.append(transaction);
            totalPayouts = totalPayouts + finalAmount;

            cout << "Processed policy " << request.policyID
                 << ": payout = PKR " << finalAmount << endl;
        }
    }

    void showHistory()
    {
        history.display();
    }

    void showReport()
    {
        PerformanceReport report;
        report.show(totalPremiums, totalPayouts);
    }

    ~PayoutManager()
    {
        deleteTree(eventTree);
    }
};

PayoutManager& sharedManager() { static PayoutManager instance; return instance; }

} 

static set<int> premiumPoliciesRecorded;
void integratedWeatherToPayout(){
    moduleB::WeatherAnalyzer& weather = moduleB::sharedAnalyzer();

    if (!weather.loadDistricts()) {
        cout << "Weather CSV files not found or could not be loaded. "
             << "Check the three CSV files beside Aasra.exe.\n";
        return;
    }

    int districtChoice, year;

    cout << "\nDistrict: 1 Bahawalnagar, 2 Bahawalpur, "
         << "3 Rahim Yar Khan: ";
    cin >> districtChoice;

    string district =
        districtChoice == 1 ? "Bahawalnagar" :
        districtChoice == 2 ? "Bahawalpur" :
        districtChoice == 3 ? "Rahim Yar Khan" : "";

    if (district.empty()) {
        cout << "Invalid district.\n";
        return;
    }

    cout << "Enter season year: ";
    cin >> year;

    moduleB::WeatherIndex result = weather.analyze(district, year);

    if (result.lowest30Rain < 0) {
        cout << "No February-March data found for this district/year.\n";
        return;
    }

    moduleB::RiskProfile().display(result);

    moduleA::InsuranceSystem& insurance = moduleA::sharedSystem();
    moduleC::PayoutManager& payouts = moduleC::sharedManager();

    int eligible = 0;

    for (int i = 0; i < insurance.getPolicyCount(); ++i) {

        moduleA::InsurancePolicy* policy = insurance.getPolicyAt(i);

        if (!policy ||
            insurance.getFarmerDistrict(policy->getFarmerID()) != district)
            continue;

        if (premiumPoliciesRecorded.insert(policy->getPolicyID()).second)
            payouts.addPremium(policy->getGrossPremium());

        moduleC::PayoutRequest request;

        request.policyID = policy->getPolicyID();
        request.seasonYear = year;

        request.eventKey =
            policy->getPolicyID() * 100000 +
            year * 10 +
            (policy->getType() == "Drought" ? 1 : 2);

        request.sumInsured = policy->getSumInsured();

        bool trigger = false;

        if (policy->getType() == "Drought") {

            trigger = policy->getSeverity() == "Low"
                ? result.droughtRisk == "Low"
                : result.droughtRisk == "Extreme";

            request.rainfall = result.lowest30Rain;

            request.rainfallBenchmark =
                policy->getSeverity() == "Low" ? 8.0 : 5.0;

            request.severeDrought =
                policy->getSeverity() == "Low" ? 5.0 : 0.0;

            request.heatIndex = 0;
            request.heatStart = 1;
            request.severeHeat = 2;
        }
        else {

            trigger = policy->getSeverity() == "Low"
                ? result.heatRisk == "Low"
                : result.heatRisk == "Extreme";

            request.heatIndex = result.maximumTemp;

            request.heatStart =
                policy->getSeverity() == "Low" ? 35.0 : 38.0;

            request.severeHeat =
                policy->getSeverity() == "Low" ? 37.0 : 45.0;

            request.rainfall = 100;
            request.rainfallBenchmark = 1;
            request.severeDrought = 0;
        }

        if (trigger) {
            payouts.addRequest(request);
            ++eligible;
        }
        else {
            cout << "Policy " << policy->getPolicyID()
                 << " - trigger not met; no payout request.\n";
        }
    }

    if (eligible == 0) {
        cout << "No matching policy/trigger found for this district and season.\n";
    }
    else {
        payouts.processRequests();
        payouts.showHistory();
        payouts.showReport();
    }
}
