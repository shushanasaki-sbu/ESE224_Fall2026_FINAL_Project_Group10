#include "DeliveryUnit.h"
#include "Drone.h"
#include "HeavyDrone.h"
#include "Fleet.h"
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

const string LOG_FILE = "delivery_log.txt";
const string FLEET_OUTPUT_FILE = "fleet_output.txt";
const string ORDERS_FILE = "orders.txt";
const string USERS_FILE = "users.txt";

bool login()
{
    string username, password;
    while (true)
    {
        cout << "Username: ";
        if (!(cin >> username))
            return false;

        cout << "Password: ";
        if (!(cin >> password))
            return false;

        ifstream in(USERS_FILE);
        if (!in.is_open())
        {
            cout << "Unable to open " << USERS_FILE << endl;
            return false;
        }

        string fileUser, filePass;
        while (in >> fileUser >> filePass)
        {
            if (fileUser == username && filePass == password)
            {
                cout << "Welcome, " << username << "!" << endl;
                return true;
            }
        }

        cout << "Invalid username or password. Please try again." << endl;
    }
}

void loadFleet(Fleet& fleet, const string& filename)
{
    ifstream in(filename);
    if (!in.is_open())
    {
        cout << "Unable to open " << filename << endl;
        return;
    }

    char unitType;
    string name, model, status;
    int id, x, y;
    double battery, maxPayload;
    int loadedCount = 0;

    while (in >> unitType >> name >> id >> model >> battery >> maxPayload >> x >> y >> status)
    {
        DeliveryUnit* unit = nullptr;
        if (unitType == 'D')
        {
            unit = new Drone(name, id, model, battery, maxPayload, x, y, status);
        }
        else if (unitType == 'H')
        {
            unit = new HeavyDrone(name, id, model, battery, maxPayload, x, y, status);
        }
        else
        {
            cout << "Skipping unknown unit type: " << unitType << endl;
            continue;
        }

        if (fleet.addUnit(unit))
        {
            loadedCount++;
        }
    }

    cout << "Loaded " << loadedCount << " units from " << filename << "." << endl;
}

void showMenu()
{
    cout << endl
         << "===== SkyDrop Dispatch Center =====" << endl
         << " 1. Display fleet (ID order)" << endl
         << " 2. Display ID tree (traversals and height)" << endl
         << " 3. Search by ID (linked list and tree)" << endl
         << " 4. Add a unit" << endl
         << " 5. Remove a unit" << endl
         << " 6. Find nearest available unit" << endl
         << " 7. Load orders into the pending queue" << endl
         << " 8. Process pending orders" << endl
         << " 9. Undo last dispatch" << endl
         << "10. Recharge all charging units" << endl
         << "11. Retry failed orders" << endl
         << "12. Fleet status summary" << endl
         << "13. Write fleet to file" << endl
         << "14. Rebuild tree" << endl
         << "15. Process pending Priority orders" << endl
         << " 0. Quit" << endl;
}

int main()
{
    if (!login())
        return 0;

    Fleet fleet;
    loadFleet(fleet, "drones.txt");

    int choice = -1;
    while (choice != 0)
    {
        showMenu();
        cout << "Choose an option: ";
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            fleet.displayAll();
            break;
        case 2:
            fleet.displayTree();
            break;
        case 3:
        {
            int id;
            cout << "Enter unit ID: ";
            if (!(cin >> id))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            DeliveryUnit* listResult = fleet.findByID(id);
            DeliveryUnit* treeResult = fleet.searchTree(id);
            DeliveryUnit* found = (listResult != nullptr) ? listResult : treeResult;
            if (found != nullptr)
            {
                found->display();
            }
            break;
        }
        case 4:
        {
            char type;
            string name, model, status;
            int id, x, y;
            double battery, maxPayload;

            cout << "Enter type (D or H): ";
            cin >> type;
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter model: ";
            cin >> model;
            cout << "Enter battery: ";
            cin >> battery;
            cout << "Enter max payload: ";
            cin >> maxPayload;
            cout << "Enter x and y: ";
            cin >> x >> y;
            cout << "Enter status: ";
            cin >> status;

            if (!cin)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Unit not added." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            DeliveryUnit* unit = nullptr;
            if (type == 'D')
            {
                unit = new Drone();
            }
            else if (type == 'H')
            {
                unit = new HeavyDrone();
            }
            else
            {
                cout << "Invalid unit type." << endl;
                break;
            }

           unit->setName(name);
           bool valid = unit->setID(id) &&
                unit->setModel(model) &&
                unit->setBattery(battery) &&
                unit->setMaxPayload(maxPayload) &&
                unit->setPosition(0, x) &&
                unit->setPosition(1, y) &&
                 unit->setStatus(status);

            if (!valid)
            {
                cout << "Invalid unit attribute. Unit not added." << endl;
                delete unit;
                break;
            }

            if (fleet.addUnit(unit))
            {
                cout << "Unit added." << endl;
            }
            break;
        }
        case 5:
        {
            int id;
            cout << "Enter unit ID to remove: ";
            if (!(cin >> id))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            fleet.removeUnit(id);
            break;
        }
        case 6:
        {
            int x, y;
            double weight;
            cout << "Enter destination x, y, and weight: ";
            if (!(cin >> x >> y >> weight))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            DeliveryUnit* nearest = fleet.findNearestAvailable(x, y, weight);
            if (nearest != nullptr)
            {
                nearest->display();
            }
            else
            {
                cout << "No available unit found." << endl;
            }
            break;
        }
        case 7:
            fleet.loadOrders(ORDERS_FILE, LOG_FILE);
            break;
        case 8:
            fleet.processPending(LOG_FILE);
            break;
        case 9:
            fleet.undoLastDispatch(LOG_FILE);
            break;
        case 10:
            fleet.rechargeAll(LOG_FILE);
            break;
        case 11:
            fleet.retryFailed(LOG_FILE);
            break;
        case 12:
            fleet.countByStatus();
            break;
        case 13:
            fleet.writeFleetToFile(FLEET_OUTPUT_FILE);
            break;
        case 14:
            fleet.rebuildTree();
            break;
        case 15:
            fleet.processPendingPriority(LOG_FILE);
            break;
        case 0:
            cout << "Goodbye!" << endl;
            break;
        default:
            cout << "Invalid option." << endl;
        }
    }
    return 0;   // the Fleet destructor frees everything here
}