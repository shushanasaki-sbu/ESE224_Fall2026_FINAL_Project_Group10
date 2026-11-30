// Fleet.cpp
// ESE 224 Fall 2026 Final Project (Part II) starter code
// Team members: Yangzoom 
//
// The fleet is a singly linked list kept in ascending ID order (Section 5) plus the dispatch center (Section 7).
// No vector or other STL containers: use your own list, Queue, Stack, and DroneTree.

#include "Fleet.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
using namespace std;

Fleet::Fleet() : head(nullptr), count(0) {}

Fleet::~Fleet()
{
    UnitNode* curr=head;
    while (curr){
        UnitNode* next = curr->next;
        delete curr->unit; // delete the unit
        delete curr;       // delete the node
        curr = next;

    }
    head = nullptr;
    count = 0;
}

// ---------- Linked list ----------
bool Fleet::addUnit(DeliveryUnit* u)
{
    int id = u->getID(); //get the ID of the unit 
    if (findQuiet(id)){
        cout << "Duplicate ID: " << id << endl;
        delete u; // delete the unit to avoid memory leak
        return false;
    }

    UnitNode* node= new UnitNode{u, nullptr};
    // the linked list in sorted order
    if (!head || id < head->unit->getID()){
        node->next = head;
        head = node;
    } else {
        UnitNode* curr = head;
        while (curr->next && curr->next->unit->getID() < id){
            curr = curr->next;
        }
        node->next = curr->next;
        curr->next = node;
    }
    count++;
    index.insert(u); 
    return true;

}

bool Fleet::removeUnit(int id)
{
    UnitNode* prev = nullptr;
    UnitNode* curr = head;
    while (curr && curr->unit->getID() < id){
        prev = curr;
        curr = curr->next;
    }
    if (!curr || curr->unit->getID() != id){
        cout << "Unit with ID:  " << id << " not found." << endl;
        return false;
    }

    //unlink 
    if (prev){
        prev->next = curr->next;
    }else{
        head = curr->next; 
    }
    index.remove(id); // remove from index
    delete curr->unit; // delete the unit
    delete curr; // delete the node
    count--;
    return true;
}

DeliveryUnit* Fleet::findQuiet(int id) const
{
    for (UnitNode* curr = head; curr; curr = curr->next){
        if (curr->unit->getID() == id){
            return curr->unit;
        }
    }
    return nullptr;
}

DeliveryUnit* Fleet::findByID(int id) const
{
    int comparisons = 0;
    DeliveryUnit* result = nullptr;

    for (UnitNode* curr = head; curr; curr = curr->next){
        comparisons++;
        if (curr->unit->getID() == id){
            result = curr->unit;
            break;
        } else if (curr->unit->getID() > id){
            break;
        }
    }
    if (result){
        cout << "Linked list search Found ID: " << id << " after " << comparisons << " comparisons." << endl;
    } else {
        cout << "Linked list search with ID: " << id << " not found after " << comparisons << " comparisons." << endl;
    }
    return result;
}

DeliveryUnit* Fleet::searchTree(int id) const
{
    int comparisons = 0;
    DeliveryUnit* result = index.search(id, comparisons);
    if (result){
        cout << "BST search Found ID: " << id << " after " << comparisons << " comparisons." << endl;
    } else {
        cout << "BST search unit with ID: " << id << " not found after " << comparisons << " comparisons." << endl;
    }
    return result;


}

int Fleet::getSize() const { return count; }

void Fleet::displayAll() const {
    if (head == nullptr) {
        cout << "Fleet is empty." << endl;
        return;
    }
    for (UnitNode* curr = head; curr; curr = curr->next) {
        curr->unit->display();
    }
}

void Fleet::displayTree() const
{
    cout << "In-order: ";
    index.inOrder();
    cout << "Pre-order: ";
    index.preOrder();
    cout << "Post-order: ";
    index.postOrder();
    cout << "Height: " << index.height() << " units: " << index.size() << endl;
    
}

void Fleet::countByStatus() const { 
    const int K =32;
    string model[K], status[K];
    int modelCount[K] = {0}, statusCount[K] = {0};
    int uniqueModels = 0, uniqueStatuses = 0;
    double totalBattery = 0.0; 

    for (UnitNode* curr = head; curr; curr = curr->next) {
        string m = curr->unit->getModel();
        string s = curr->unit->getStatus();
        totalBattery += curr->unit->getBattery();

        // Count unique models
        int modelIndex = -1;
        for (int i = 0; i < uniqueModels; ++i) {
            if (model[i] == m) {
                modelIndex = i;
                break;
            }
        }
        if (modelIndex == -1 && uniqueModels < K) {
            model[uniqueModels] = m;
            modelCount[uniqueModels] = 1;
            uniqueModels++;
        } else if (modelIndex != -1) {
            modelCount[modelIndex]++;
        }

        // Count unique statuses
        int statusIndex = -1;
        for (int i = 0; i < uniqueStatuses; ++i) {
            if (status[i] == s) {
                statusIndex = i;
                break;
            }
        }
        if (statusIndex == -1 && uniqueStatuses < K) {
            status[uniqueStatuses] = s;
            statusCount[uniqueStatuses] = 1;
            uniqueStatuses++;
        } else if (statusIndex != -1) {
            statusCount[statusIndex]++;
        }
    }

    cout << "Fleet Summary:" << endl;
    cout << "Total units: " << count << endl;
    double averageBattery = (count > 0) ? (totalBattery / count) : 0.0;
    cout << "Average battery: " << averageBattery << endl;
    cout << "Units by model:" << endl;
    for (int i = 0; i < uniqueModels; ++i) {
        cout << "  " << model[i] << ": " << modelCount[i] << endl;
    }
    cout << "Units by status:" << endl;
    for (int i = 0; i < uniqueStatuses; ++i) {
        cout << "  " << status[i] << ": " << statusCount[i] << endl;
    }
    cout << "Pending queue size: " << pending.size() << endl;
    cout << "Retry queue size: " << retry.size() << endl;
    cout << "History stack size: " << history.size() << endl;
}

void Fleet::writeFleetToFile(const string& filename) const { 
    ofstream out(filename);
    if (!out) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }
    out << fixed << setprecision(2);
    for (UnitNode* curr = head; curr; curr = curr->next) {
        out << curr->unit->type()[0] << " "
            <<curr->unit->getName() << " "
            << curr->unit->getID() << " "
            << curr->unit->getModel() << " "
            << curr->unit->getBattery() << " "
            << curr->unit->getMaxPayload() << " "
            << curr->unit->getPosition(0) << " "
            << curr->unit->getPosition(1) << " "
            << curr->unit->getStatus() << " "
            << curr->unit->getDeliveriesCompleted() << endl;
    }
}

// ---------- Dispatch center ----------
DeliveryUnit* Fleet::findNearestAvailable(int x, int y, double weight) const{
    DeliveryUnit* nearest = nullptr;
    double distance =0;

    for (UnitNode* curr = head; curr; curr = curr->next){
        if (curr->unit->canDeliver(x, y, weight)){
            double currDistance = curr->unit->distanceTo(x, y);
            if (!nearest || currDistance < distance || (currDistance == distance && curr->unit->getID() < nearest->getID())){
                nearest = curr->unit;
                distance = currDistance;
            }
        }
    }

    return nearest;
}

void Fleet::appendLog(const string& logFile, const string& line) const
{
    // Prints a line and appends it to the log file
    cout << line << endl;
    ofstream out(logFile, ios::app); 
    out << line << endl;
}

int Fleet::loadOrders(const string& orderFile, const string& logFile)
{
    ifstream in(orderFile);
    if (!in) {
        cerr << "Error opening order file: " << orderFile << endl;
        return 0;
    }
    ofstream out(logFile); // start a new log file
    if (!out) {
        cerr << "Error opening log file: " << logFile << endl; 
    }
    int loaded = 0;
    string line;
    while (getline(in, line)) {
        istringstream iss(line); // create a string stream from the line
        Order order;
        if (iss >> order.orderID >> order.x >> order.y >> order.weight) {
            pending.enqueue(order);
            loaded++;
        } else {
            cerr << "Invalid order format: " << line << endl;
        }
    }
    
    return loaded;
}

void Fleet::processPending(const string& logFile)
{
    int dispatched = 0;
    int retried = 0;
    Order order;
    while (!pending.isEmpty()) {
        pending.dequeue(order);
        DeliveryUnit* unit = findNearestAvailable(order.x, order.y, order.weight);

        if (unit) {
            // Dispatch the order
            DispatchRecord record; //from fleet.h stack<DispatchRecord> history
            record.order = order;
            record.unitID = unit->getID();
            record.oldBattery = unit->getBattery();
            record.oldX = unit->getPosition(0);
            record.oldY = unit->getPosition(1);
            record.oldStatus = unit->getStatus();
            history.push(record);

            unit->completeDelivery(order.x, order.y, order.weight);

            dispatched++;
            appendLog(logFile, "Dispatched order to unit ID: " + to_string(unit->getID()));
        } else {
            // Move to retry
            retry.enqueue(order);
            retried++;
            appendLog(logFile,  "Order " + to_string(order.orderID) + ": no available unit, moved to retry queue.");
        }
    }
    appendLog(logFile, "Summary: " + to_string(dispatched) + " orders dispatched, " + to_string(retried) + " orders moved to retry queue.");

}

void Fleet::processPendingPriority(const string& logFile)
{
    PriorityQueue<Order> heap;
    Order order;

    while (!pending.isEmpty()) {          // move every pending order into the heap
        pending.dequeue(order);
        heap.push(order);
    }

    appendLog(logFile, "Processing pending orders by priority (heaviest first).");
    int dispatched = 0, failed = 0;

    while (heap.pop(order)) {             // largest weight comes out first
        DeliveryUnit* unit = findNearestAvailable(order.x, order.y, order.weight);

        if (unit) {
            DispatchRecord record;
            record.order      = order;
            record.unitID     = unit->getID();
            record.oldBattery = unit->getBattery();
            record.oldX       = unit->getPosition(0);
            record.oldY       = unit->getPosition(1);
            record.oldStatus  = unit->getStatus();
            history.push(record);

            unit->completeDelivery(order.x, order.y, order.weight);
            dispatched++;
            appendLog(logFile, "Dispatched order to unit ID: " + to_string(unit->getID()));
        } else {
            retry.enqueue(order);
            failed++;
            appendLog(logFile, "Order " + to_string(order.orderID) + ": no available unit, moved to retry queue.");
        }
    }

    appendLog(logFile, "Priority summary: " + to_string(dispatched) + " orders dispatched, "
              + to_string(failed) + " orders moved to retry queue.");
}

bool Fleet::undoLastDispatch(const string& logFile)
{
    if (history.isEmpty()) {
        appendLog(logFile, "Nothing to undo.");
        return false;
    }
    DispatchRecord record;
    history.pop(record);
    DeliveryUnit* unit = findQuiet(record.unitID); //unit may have been removed, so use findQuiet
    if (unit)
    {
        unit->undoDelivery(record.oldBattery, record.oldX, record.oldY, record.oldStatus);
        retry.enqueue(record.order);
        appendLog(logFile, "Undid last dispatch for unit ID: " + to_string(unit->getID()) + ", order moved to retry queue.");
        return true;
    } else {
        appendLog(logFile, "Unit ID: " + to_string(record.unitID) + " no longer exists. Cannot undo dispatch.");
    }
    retry.enqueue(record.order);
    return true;
}

int Fleet::rechargeAll(const string& logFile)
{
    int recharged = 0;
    for (UnitNode* curr = head; curr; curr = curr->next) {
        if (curr->unit->getStatus() == "CHARGING") {
            curr->unit->setBattery(100.0);
            curr->unit->setStatus("IDLE");
            recharged++;
        }
    }
    appendLog(logFile, "Recharged " + to_string(recharged) + " units.");
    return recharged;
}

void Fleet::retryFailed(const string& logFile)
{
    Order order;
    while (!retry.isEmpty()) {
        retry.dequeue(order);
        pending.enqueue(order);
    }
    processPending(logFile);
    
}

int Fleet::pendingCount() const { return pending.size(); }
int Fleet::retryCount() const { return retry.size(); }
int Fleet::historyCount() const { return history.size(); }

//bonus 1
void Fleet::rebuildTree()
{
    int before = index.height();
    index.rebuildBalanced();
    int after = index.height();
    cout << "Tree rebalanced: height changed from " << before << " to " << after << "." << endl;
}