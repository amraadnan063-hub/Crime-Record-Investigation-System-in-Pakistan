
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <ctime>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;

string getCurrentTimestamp() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string timestamp(dt);
    timestamp.pop_back(); 
    return timestamp;
}
class ActivityLogger {
private:
    ofstream logFile;
public:
    ActivityLogger() {
        logFile.open("activity_log.txt", ios::app);
    }
    
    void log(const string& action, const string& username) {
        if (logFile.is_open()) {
            logFile << "[" << getCurrentTimestamp() << "] User: " << username 
                   << " - " << action << endl;
        }
    }
    
    ~ActivityLogger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
};

template<typename T>
struct Node {
    T data;
    Node* next;
    Node(T val) : data(val), next(nullptr) {}
};

struct FIRNode {
    int firNumber;
    string firData;
    FIRNode* left;
    FIRNode* right;
    FIRNode(int num, string data) : firNumber(num), firData(data), left(nullptr), right(nullptr) {}
};

class Criminal {
public:
    string criminalID;
    string name;
    string cnic;
    int age;
    string address;
    string crimeType;
    string status; // Wanted, Arrested, Released, Convicted
    vector<string> previousFIRs;
    vector<string> previousArrests;
    vector<string> previousConvictions;
    int totalCases;
    
    Criminal() : age(0), totalCases(0) {}
    
    string toString() const {
        stringstream ss;
        ss << criminalID << "|" << name << "|" << cnic << "|" << age << "|"
           << address << "|" << crimeType << "|" << status << "|" << totalCases;
        return ss.str();
    }
    
    void fromString(const string& line) {
        stringstream ss(line);
        getline(ss, criminalID, '|');
        getline(ss, name, '|');
        getline(ss, cnic, '|');
        ss >> age;
        ss.ignore();
        getline(ss, address, '|');
        getline(ss, crimeType, '|');
        getline(ss, status, '|');
        ss >> totalCases;
    }
};

class Officer {
public:
    string officerID;
    string name;
string rank; 
string badgeNumber;
    string policeStation;
    vector<string> assignedCases;
    
    string toString() const {
        stringstream ss;
        ss << officerID << "|" << name << "|" << rank << "|" << badgeNumber << "|" << policeStation;
        return ss.str();
    }
    
    void fromString(const string& line) {
        stringstream ss(line);
        getline(ss, officerID, '|');
        getline(ss, name, '|');
        getline(ss, rank, '|');
        getline(ss, badgeNumber, '|');
        getline(ss, policeStation, '|');
    }
};

class FIR {
public:
    int firNumber;
    string date;
    string policeStation;
    string crimeType;
    string assignedOfficer;
    string caseStatus; 
    
    string toString() const {
        stringstream ss;
        ss << firNumber << "|" << date << "|" << policeStation << "|"
           << crimeType << "|" << assignedOfficer << "|" << caseStatus;
        return ss.str();
    }
    
    void fromString(const string& line) {
        stringstream ss(line);
        ss >> firNumber;
        ss.ignore();
        getline(ss, date, '|');
        getline(ss, policeStation, '|');
        getline(ss, crimeType, '|');
        getline(ss, assignedOfficer, '|');
        getline(ss, caseStatus, '|');
    }
};

class PoliceStation {
public:
    string stationID;
    string stationName;
    string district;
    string province;
    int totalCases;
    
    string toString() const {
        stringstream ss;
        ss << stationID << "|" << stationName << "|" << district << "|" << province << "|" << totalCases;
        return ss.str();
    }
    
    void fromString(const string& line) {
        stringstream ss(line);
        getline(ss, stationID, '|');
        getline(ss, stationName, '|');
        getline(ss, district, '|');
        getline(ss, province, '|');
        ss >> totalCases;
    }
};

class Evidence {
public:
    string evidenceID;
    string caseID;
    string description;
    string status; // Collected, Under Analysis, Submitted
    
    string toString() const {
        return evidenceID + "|" + caseID + "|" + description + "|" + status;
    }
    
    void fromString(const string& line) {
        stringstream ss(line);
        getline(ss, evidenceID, '|');
        getline(ss, caseID, '|');
        getline(ss, description, '|');
        getline(ss, status, '|');
    }
};

struct InvestigationCase {
    int firNumber;
    string caseTitle;
    int priority; 
    string status;
    
    bool operator<(const InvestigationCase& other) const {
        return priority > other.priority; // Lower priority number = higher priority
    }
};

class CrimeGraph {
private:
    unordered_map<string, vector<string>> adjList;
    
public:
    void addConnection(const string& criminal1, const string& criminal2) {
        adjList[criminal1].push_back(criminal2);
        adjList[criminal2].push_back(criminal1);
    }
    
    vector<string> getConnectedCriminals(const string& criminalID) {
        return adjList[criminalID];
    }
    
    void displayNetwork(const string& criminalID) {
        cout << "\n=== Criminal Network for " << criminalID << " ===\n";
        if (adjList.find(criminalID) != adjList.end()) {
            cout << "Connected Criminals:\n";
            for (const auto& conn : adjList[criminalID]) {
                cout << "  - " << conn << endl;
            }
        } else {
            cout << "No connections found.\n";
        }
    }
};

class CriminalManager {
private:
    Node<Criminal>* head;
    ActivityLogger* logger;
    string currentUser;
    
public:
    CriminalManager(ActivityLogger* log, string user) : head(nullptr), logger(log), currentUser(user) {}
    
    void addCriminal(const Criminal& criminal) {
        Node<Criminal>* newNode = new Node<Criminal>(criminal);
        newNode->next = head;
        head = newNode;
        saveToFile();
        logger->log("Added Criminal: " + criminal.criminalID, currentUser);
        cout << "Criminal added successfully!\n";
    }
    
    Criminal* searchCriminal(const string& criminalID) {
        Node<Criminal>* current = head;
        while (current) {
            if (current->data.criminalID == criminalID) {
                return &current->data;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    void updateCriminal(const string& criminalID, const Criminal& updated) {
        Node<Criminal>* current = head;
        while (current) {
            if (current->data.criminalID == criminalID) {
                current->data = updated;
                saveToFile();
                logger->log("Updated Criminal: " + criminalID, currentUser);
                cout << "Criminal updated successfully!\n";
                return;
            }
            current = current->next;
        }
        cout << "Criminal not found!\n";
    }
    
    void deleteCriminal(const string& criminalID) {
        Node<Criminal>* current = head;
        Node<Criminal>* prev = nullptr;
        
        while (current) {
            if (current->data.criminalID == criminalID) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    head = current->next;
                }
                delete current;
                saveToFile();
                logger->log("Deleted Criminal: " + criminalID, currentUser);
                cout << "Criminal deleted successfully!\n";
                return;
            }
            prev = current;
            current = current->next;
        }
        cout << "Criminal not found!\n";
    }
    
    void displayAll() {
        Node<Criminal>* current = head;
        if (!current) {
            cout << "No criminal records found.\n";
            return;
        }
        
        cout << "\n ALL CRIMINALS \n";
        while (current) {
            cout << "ID: " << current->data.criminalID
                 << " | Name: " << current->data.name
                 << " | CNIC: " << current->data.cnic
                 << " | Status: " << current->data.status << endl;
            current = current->next;
        }
    }
    
    void saveToFile() {
        ofstream file("criminals.txt");
        Node<Criminal>* current = head;
        while (current) {
            file << current->data.toString() << endl;
            current = current->next;
        }
        file.close();
    }
    
    void loadFromFile() {
        ifstream file("criminals.txt");
        if (!file.is_open()) return;
        
        string line;
        while (getline(file, line)) {
            Criminal c;
            c.fromString(line);
            Node<Criminal>* newNode = new Node<Criminal>(c);
            newNode->next = head;
            head = newNode;
        }
        file.close();
    }
    
    ~CriminalManager() {
        Node<Criminal>* current = head;
        while (current) {
            Node<Criminal>* temp = current;
            current = current->next;
            delete temp;
        }
    }
};

class FIRManager {
private:
    FIRNode* root;
    ActivityLogger* logger;
    string currentUser;
    
    FIRNode* insert(FIRNode* node, int firNum, const string& data) {
        if (!node) return new FIRNode(firNum, data);
        if (firNum < node->firNumber)
            node->left = insert(node->left, firNum, data);
        else if (firNum > node->firNumber)
            node->right = insert(node->right, firNum, data);
        return node;
    }
    
    FIRNode* search(FIRNode* node, int firNum) {
        if (!node || node->firNumber == firNum) return node;
        if (firNum < node->firNumber)
            return search(node->left, firNum);
        return search(node->right, firNum);
    }
    
    void inorder(FIRNode* node) {
        if (!node) return;
        inorder(node->left);
        FIR f;
        f.fromString(node->firData);
        cout << "FIR #" << f.firNumber << " | Date: " << f.date 
             << " | Status: " << f.caseStatus << endl;
        inorder(node->right);
    }
    
public:
    FIRManager(ActivityLogger* log, string user) : root(nullptr), logger(log), currentUser(user) {}
    
    void addFIR(const FIR& fir) {
        root = insert(root, fir.firNumber, fir.toString());
        saveToFile();
        logger->log("Added FIR: " + to_string(fir.firNumber), currentUser);
        cout << "FIR registered successfully!\n";
    }
    
    FIR* searchFIR(int firNumber) {
        FIRNode* node = search(root, firNumber);
        if (node) {
            FIR* fir = new FIR();
            fir->fromString(node->firData);
            return fir;
        }
        return nullptr;
    }
    
    void updateFIR(int firNumber, const FIR& updated) {
        FIRNode* node = search(root, firNumber);
        if (node) {
            node->firData = updated.toString();
            saveToFile();
            logger->log("Updated FIR: " + to_string(firNumber), currentUser);
            cout << "FIR updated successfully!\n";
        } else {
            cout << "FIR not found!\n";
        }
    }
    
    void deleteFIR(int firNumber) {
      
        root = deleteNode(root, firNumber);
        saveToFile();
        logger->log("Deleted FIR: " + to_string(firNumber), currentUser);
        cout << "FIR deleted successfully!\n";
    }
    
    FIRNode* deleteNode(FIRNode* node, int firNum) {
        if (!node) return nullptr;
        if (firNum < node->firNumber)
            node->left = deleteNode(node->left, firNum);
        else if (firNum > node->firNumber)
            node->right = deleteNode(node->right, firNum);
        else {
            if (!node->left) {
                FIRNode* temp = node->right;
                delete node;
                return temp;
            }
            if (!node->right) {
                FIRNode* temp = node->left;
                delete node;
                return temp;
            }
            FIRNode* temp = findMin(node->right);
            node->firNumber = temp->firNumber;
            node->firData = temp->firData;
            node->right = deleteNode(node->right, temp->firNumber);
        }
        return node;
    }
    
    FIRNode* findMin(FIRNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }
    
    void displayAll() {
        cout << "\n ALL FIRs \n";
        inorder(root);
    }
    
    void saveToFile() {
        ofstream file("firs.txt");
        saveToFileHelper(root, file);
        file.close();
    }
    
    void saveToFileHelper(FIRNode* node, ofstream& file) {
        if (!node) return;
        saveToFileHelper(node->left, file);
        file << node->firData << endl;
        saveToFileHelper(node->right, file);
    }
    
    void loadFromFile() {
        ifstream file("firs.txt");
        if (!file.is_open()) return;
        
        string line;
        while (getline(file, line)) {
            FIR f;
            f.fromString(line);
            root = insert(root, f.firNumber, line);
        }
        file.close();
    }
};

class AuthManager {
private:
    unordered_map<string, pair<string, string>> users; // username -> {password, role}
    ActivityLogger* logger;
    string currentUser;
    string currentRole;
    
public:
    AuthManager(ActivityLogger* log) : logger(log), currentUser(""), currentRole("") {
        loadUsers();
    }
    
    void loadUsers() {
        ifstream file("users.txt");
        if (!file.is_open()) {
            
            users["admin"] = {"admin123", "Admin"};
            users["inspector"] = {"insp123", "Inspector"};
            users["iofficer"] = {"ioff123", "Investigation Officer"};
            users["dataentry"] = {"data123", "Data Entry Operator"};
            saveUsers();
            return;
        }
        
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string username, password, role;
            getline(ss, username, '|');
            getline(ss, password, '|');
            getline(ss, role, '|');
            users[username] = {password, role};
        }
        file.close();
    }
    
    void saveUsers() {
        ofstream file("users.txt");
        for (const auto& user : users) {
            file << user.first << "|" << user.second.first << "|" << user.second.second << endl;
        }
        file.close();
    }
    
    bool login(const string& username, const string& password) {
        if (users.find(username) != users.end() && users[username].first == password) {
            currentUser = username;
            currentRole = users[username].second;
            logger->log("Login successful", currentUser);
            return true;
        }
        return false;
    }
    
    void logout() {
        if (!currentUser.empty()) {
            logger->log("Logout", currentUser);
            currentUser = "";
            currentRole = "";
        }
    }
    
    bool addUser(const string& username, const string& password, const string& role) {
        if (users.find(username) != users.end()) {
            return false;
        }
        users[username] = {password, role};
        saveUsers();
        logger->log("Added new user: " + username, currentUser);
        return true;
    }
    
    string getCurrentRole() const { return currentRole; }
    string getCurrentUser() const { return currentUser; }
    bool isLoggedIn() const { return !currentUser.empty(); }
    
    bool hasPermission(const string& requiredRole) const {
        if (currentRole == "Admin") return true;
        return currentRole == requiredRole;
    }
};

class PoliceStationManager {
private:
    vector<PoliceStation> stations;
    ActivityLogger* logger;
    string currentUser;
    
public:
    PoliceStationManager(ActivityLogger* log, string user) : logger(log), currentUser(user) {
        loadFromFile();
    }
    
    void addStation(const PoliceStation& station) {
        stations.push_back(station);
        saveToFile();
        logger->log("Added Police Station: " + station.stationID, currentUser);
        cout << "Police station added successfully!\n";
    }
    
    PoliceStation* searchStation(const string& stationID) {
        for (auto& s : stations) {
            if (s.stationID == stationID) {
                return &s;
            }
        }
        return nullptr;
    }
    
    void displayAll() {
        cout << "\n=== ALL POLICE STATIONS ===\n";
        for (const auto& s : stations) {
            cout << "ID: " << s.stationID << " | Name: " << s.stationName
                 << " | District: " << s.district << " | Cases: " << s.totalCases << endl;
        }
    }
    
    void saveToFile() {
        ofstream file("stations.txt");
        for (const auto& s : stations) {
            file << s.toString() << endl;
        }
        file.close();
    }
    
    void loadFromFile() {
        ifstream file("stations.txt");
        if (!file.is_open()) return;
        
        string line;
        while (getline(file, line)) {
            PoliceStation s;
            s.fromString(line);
            stations.push_back(s);
        }
        file.close();
    }
};

class InvestigationManager {
private:
    queue<InvestigationCase> caseQueue;
    priority_queue<InvestigationCase> highPriorityCases;
    ActivityLogger* logger;
    string currentUser;
    
public:
    InvestigationManager(ActivityLogger* log, string user) : logger(log), currentUser(user) {}
    
    void assignCase(const InvestigationCase& invCase) {
        if (invCase.priority <= 2) {
            highPriorityCases.push(invCase);
            logger->log("High priority case assigned: FIR #" + to_string(invCase.firNumber), currentUser);
        } else {
            caseQueue.push(invCase);
            logger->log("Case assigned: FIR #" + to_string(invCase.firNumber), currentUser);
        }
        cout << "Case assigned successfully!\n";
    }
    
    void processNextCase() {
        if (!highPriorityCases.empty()) {
            InvestigationCase c = highPriorityCases.top();
            highPriorityCases.pop();
            cout << "Processing high priority case: FIR #" << c.firNumber 
                 << " | Priority: " << c.priority << endl;
        } else if (!caseQueue.empty()) {
            InvestigationCase c = caseQueue.front();
            caseQueue.pop();
            cout << "Processing case: FIR #" << c.firNumber << endl;
        } else {
            cout << "No pending cases.\n";
        }
    }
    
    void displayPendingCases() {
        cout << "\n PENDING CASES \n";
        cout << "High Priority Cases: " << highPriorityCases.size() << endl;
        cout << "Regular Cases: " << caseQueue.size() << endl;
    }
};

class StatisticsManager {
private:
    CriminalManager* criminalMgr;
    FIRManager* firMgr;
    PoliceStationManager* stationMgr;
    
public:
    StatisticsManager(CriminalManager* c, FIRManager* f, PoliceStationManager* s) 
        : criminalMgr(c), firMgr(f), stationMgr(s) {}
    
    void displayStatistics() {
        cout << "\n CRIME STATISTICS \n";
        cout << "1. Total Criminals: Counting from records\n";
        cout << "2. Total Officers: Check officers.txt\n";
        cout << "3. Total FIRs: Check firs.txt\n";
        cout << "4. Total Police Stations: ";
        stationMgr->displayAll();
        cout << "\n5. Most Wanted Criminals: Check status 'Wanted'\n";
        cout << "6. Repeat Offenders: Check totalCases > 2\n";
        cout << "\n";
    }
};

class CrimeRecordSystem {
private:
    AuthManager* auth;
    ActivityLogger* logger;
    CriminalManager* criminalMgr;
    FIRManager* firMgr;
    PoliceStationManager* stationMgr;
    InvestigationManager* invMgr;
    StatisticsManager* statsMgr;
    CrimeGraph* crimeGraph;
    
    void adminMenu() {
        int choice;
        do {
            cout << "\n ADMIN MENU \n";
            cout << "1. Manage Users\n";
            cout << "2. View All Records\n";
            cout << "3. View Activity Logs\n";
            cout << "4. View Statistics\n";
            cout << "5. Logout\n";
            cout << "Choice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: manageUsers(); break;
                case 2: viewAllRecords(); break;
                case 3: viewActivityLogs(); break;
                case 4: statsMgr->displayStatistics(); break;
                case 5: auth->logout(); return;
                default: cout << "Invalid choice!\n";
            }
        } while(choice != 5);
    }
    
    void inspectorMenu() {
        int choice;
        do {
            cout << "\n INSPECTOR MENU\n";
            cout << "1. Criminal Management\n";
            cout << "2. FIR Management\n";
            cout << "3. Investigation Management\n";
            cout << "4. View Statistics\n";
            cout << "5. View Criminal Network\n";
            cout << "6. Logout\n";
            cout << "Choice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: criminalManagement(); break;
                case 2: firManagement(); break;
                case 3: investigationManagement(); break;
                case 4: statsMgr->displayStatistics(); break;
                case 5: viewCriminalNetwork(); break;
                case 6: auth->logout(); return;
                default: cout << "Invalid choice!\n";
            }
        } while(choice != 6);
    }
    
    void investigationOfficerMenu() {
        int choice;
        do {
            cout << "\n INVESTIGATION OFFICER MENU \n";
            cout << "1. View Assigned Cases\n";
            cout << "2. Update Case Status\n";
            cout << "3. Add Evidence\n";
            cout << "4. Process Next Case\n";
            cout << "5. Logout\n";
            cout << "Choice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: viewAssignedCases(); break;
                case 2: updateCaseStatus(); break;
                case 3: addEvidence(); break;
                case 4: invMgr->processNextCase(); break;
                case 5: auth->logout(); return;
                default: cout << "Invalid choice!\n";
            }
        } while(choice != 5);
    }
    
    void dataEntryMenu() {
        int choice;
        do {
            cout << "\n DATA ENTRY MENU \n";
            cout << "1. Add Criminal Record\n";
            cout << "2. Register FIR\n";
            cout << "3. Add Police Station\n";
            cout << "4. Add Officer\n";
            cout << "5. View Records\n";
            cout << "6. Logout\n";
            cout << "Choice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: addCriminal(); break;
                case 2: registerFIR(); break;
                case 3: addPoliceStation(); break;
                case 4: addOfficer(); break;
                case 5: viewAllRecords(); break;
                case 6: auth->logout(); return;
                default: cout << "Invalid choice!\n";
            }
        } while(choice != 6);
    }
    
    void manageUsers() {
        string username, password, role;
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;
        cout << "Enter role (Admin/Inspector/Investigation Officer/Data Entry Operator): ";
        cin.ignore();
        getline(cin, role);
        
        if (auth->addUser(username, password, role)) {
            cout << "User added successfully!\n";
        } else {
            cout << "Username already exists!\n";
        }
    }
    
    void criminalManagement() {
        int choice;
        do {
            cout << "\n Criminal Management \n";
            cout << "1. Add Criminal\n2. Search Criminal\n3. Update Criminal\n4. Delete Criminal\n5. View All\n6. Back\nChoice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: addCriminal(); break;
                case 2: searchCriminal(); break;
                case 3: updateCriminal(); break;
                case 4: deleteCriminal(); break;
                case 5: criminalMgr->displayAll(); break;
            }
        } while(choice != 6);
    }
    
    void addCriminal() {
        Criminal c;
        cout << "Enter Criminal ID: ";
        cin >> c.criminalID;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, c.name);
        cout << "Enter CNIC: ";
        getline(cin, c.cnic);
        cout << "Enter Age: ";
        cin >> c.age;
        cin.ignore();
        cout << "Enter Address: ";
        getline(cin, c.address);
        cout << "Enter Crime Type: ";
        getline(cin, c.crimeType);
        cout << "Enter Status (Wanted/Arrested/Released/Convicted): ";
        getline(cin, c.status);
        c.totalCases = 1;
        criminalMgr->addCriminal(c);
    }
    
    void searchCriminal() {
        string id;
        cout << "Enter Criminal ID: ";
        cin >> id;
        Criminal* c = criminalMgr->searchCriminal(id);
        if (c) {
            cout << "Name: " << c->name << "\nCNIC: " << c->cnic
                 << "\nStatus: " << c->status << "\nTotal Cases: " << c->totalCases << endl;
        } else {
            cout << "Criminal not found!\n";
        }
    }
    
    void updateCriminal() {
        string id;
        cout << "Enter Criminal ID to update: ";
        cin >> id;
        Criminal* c = criminalMgr->searchCriminal(id);
        if (c) {
            Criminal updated;
            updated.criminalID = id;
            cout << "Enter new Name: ";
            cin.ignore();
            getline(cin, updated.name);
            cout << "Enter new Status: ";
            getline(cin, updated.status);
            criminalMgr->updateCriminal(id, updated);
        } else {
            cout << "Criminal not found!\n";
        }
    }
    
    void deleteCriminal() {
        string id;
        cout << "Enter Criminal ID to delete: ";
        cin >> id;
        criminalMgr->deleteCriminal(id);
    }
    
    void firManagement() {
        int choice;
        do {
            cout << "\n FIR Management \n";
            cout << "1. Register FIR\n2. Search FIR\n3. Update FIR\n4. Delete FIR\n5. View All\n6. Back\nChoice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: registerFIR(); break;
                case 2: searchFIR(); break;
                case 3: updateFIR(); break;
                case 4: deleteFIR(); break;
                case 5: firMgr->displayAll(); break;
            }
        } while(choice != 6);
    }
    
    void registerFIR() {
        FIR f;
        cout << "Enter FIR Number: ";
        cin >> f.firNumber;
        cout << "Enter Date (DD/MM/YYYY): ";
        cin >> f.date;
        cout << "Enter Police Station: ";
        cin.ignore();
        getline(cin, f.policeStation);
        cout << "Enter Crime Type: ";
        getline(cin, f.crimeType);
        cout << "Enter Assigned Officer ID: ";
        getline(cin, f.assignedOfficer);
        f.caseStatus = "Registered";
        firMgr->addFIR(f);
        
         InvestigationCase invCase;
        invCase.firNumber = f.firNumber;
        invCase.caseTitle = f.crimeType;
        invCase.priority = 3;
        invCase.status = "Registered";
        invMgr->assignCase(invCase);
    }
    
    void searchFIR() {
        int num;
        cout << "Enter FIR Number: ";
        cin >> num;
        FIR* f = firMgr->searchFIR(num);
        if (f) {
            cout << "Date: " << f->date << "\nPolice Station: " << f->policeStation
                 << "\nStatus: " << f->caseStatus << endl;
        } else {
            cout << "FIR not found!\n";
        }
    }
    
    void updateFIR() {
        int num;
        cout << "Enter FIR Number to update: ";
        cin >> num;
        FIR* f = firMgr->searchFIR(num);
        if (f) {
            cout << "Enter new status: ";
            cin.ignore();
            getline(cin, f->caseStatus);
            firMgr->updateFIR(num, *f);
        } else {
            cout << "FIR not found!\n";
        }
    }
    
    void deleteFIR() {
        int num;
        cout << "Enter FIR Number to delete: ";
        cin >> num;
        firMgr->deleteFIR(num);
    }
    
    void addPoliceStation() {
        PoliceStation s;
        cout << "Enter Station ID: ";
        cin >> s.stationID;
        cout << "Enter Station Name: ";
        cin.ignore();
        getline(cin, s.stationName);
        cout << "Enter District: ";
        getline(cin, s.district);
        cout << "Enter Province: ";
        getline(cin, s.province);
        s.totalCases = 0;
        stationMgr->addStation(s);
    }
    
    void addOfficer() {
        Officer o;
        cout << "Enter Officer ID: ";
        cin >> o.officerID;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, o.name);
        cout << "Enter Rank: ";
        getline(cin, o.rank);
        cout << "Enter Badge Number: ";
        getline(cin, o.badgeNumber);
        cout << "Enter Police Station: ";
        getline(cin, o.policeStation);
        
        ofstream file("officers.txt", ios::app);
        file << o.toString() << endl;
        file.close();
        logger->log("Added Officer: " + o.officerID, auth->getCurrentUser());
        cout << "Officer added successfully!\n";
    }
    
    void viewAllRecords() {
        criminalMgr->displayAll();
        firMgr->displayAll();
        stationMgr->displayAll();
    }
    
    void viewActivityLogs() {
        ifstream file("activity_log.txt");
        if (!file.is_open()) {
            cout << "No activity logs found.\n";
            return;
        }
        
        string line;
        cout << "\n ACTIVITY LOGS \n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }
    
    void viewCriminalNetwork() {
        string id;
        cout << "Enter Criminal ID to view network: ";
        cin >> id;
        crimeGraph->displayNetwork(id);
    }
    
    void investigationManagement() {
        InvestigationCase invCase;
        cout << "Enter FIR Number: ";
        cin >> invCase.firNumber;
        cout << "Enter Case Title: ";
        cin.ignore();
        getline(cin, invCase.caseTitle);
        cout << "Enter Priority (1-Highest, 5-Lowest): ";
        cin >> invCase.priority;
        invCase.status = "Under Investigation";
        invMgr->assignCase(invCase);
    }
    
    void viewAssignedCases() {
        invMgr->displayPendingCases();
    }
    
    void updateCaseStatus() {
        int firNum;
        cout << "Enter FIR Number: ";
        cin >> firNum;
        FIR* f = firMgr->searchFIR(firNum);
        if (f) {
            cout << "Current Status: " << f->caseStatus << endl;
            cout << "Enter new status (Registered/Under Investigation/Challan Submitted/Court Trial/Closed): ";
            cin.ignore();
            getline(cin, f->caseStatus);
            firMgr->updateFIR(firNum, *f);
            logger->log("Updated case status for FIR #" + to_string(firNum), auth->getCurrentUser());
        }
    }
    
    void addEvidence() {
        Evidence e;
        cout << "Enter Evidence ID: ";
        cin >> e.evidenceID;
        cout << "Enter Case ID (FIR Number): ";
        cin >> e.caseID;
        cout << "Enter Description: ";
        cin.ignore();
        getline(cin, e.description);
        e.status = "Collected";
        
        ofstream file("evidence.txt", ios::app);
        file << e.toString() << endl;
        file.close();
        logger->log("Added Evidence: " + e.evidenceID, auth->getCurrentUser());
        cout << "Evidence added successfully!\n";
    }
    
public:
    CrimeRecordSystem() {
        logger = new ActivityLogger();
        auth = new AuthManager(logger);
        criminalMgr = new CriminalManager(logger, "");
        firMgr = new FIRManager(logger, "");
        stationMgr = new PoliceStationManager(logger, "");
        invMgr = new InvestigationManager(logger, "");
        crimeGraph = new CrimeGraph();
        
        criminalMgr->loadFromFile();
        firMgr->loadFromFile();
        
        crimeGraph->addConnection("CRIM001", "CRIM005");
        crimeGraph->addConnection("CRIM001", "CRIM012");
        
        statsMgr = new StatisticsManager(criminalMgr, firMgr, stationMgr);
    }
    
    void run() {
        cout << "\n";
        cout << "SECURE CRIME RECORD & INVESTIGATION\n";
        cout << "MANAGEMENT SYSTEM FOR PAKISTAN POLICE\n";
        cout << "\n";
        
        while (true) {
            if (!auth->isLoggedIn()) {
                string username, password;
                cout << "\n LOGIN \n";
                cout << "Username: ";
                cin >> username;
                cout << "Password: ";
                cin >> password;
                
                if (auth->login(username, password)) {
                    cout << "Login successful! Role: " << auth->getCurrentRole() << endl;
                   
                    criminalMgr = new CriminalManager(logger, auth->getCurrentUser());
                    firMgr = new FIRManager(logger, auth->getCurrentUser());
                    criminalMgr->loadFromFile();
                    firMgr->loadFromFile();
                } else {
                    cout << "Invalid credentials!\n";
                    continue;
                }
            }
            
            string role = auth->getCurrentRole();
            if (role == "Admin") {
                adminMenu();
            } else if (role == "Inspector") {
                inspectorMenu();
            } else if (role == "Investigation Officer") {
                investigationOfficerMenu();
            } else if (role == "Data Entry Operator") {
                dataEntryMenu();
            }
        }
    }
    
    ~CrimeRecordSystem() {
        delete auth;
        delete logger;
        delete criminalMgr;
        delete firMgr;
        delete stationMgr;
        delete invMgr;
        delete statsMgr;
        delete crimeGraph;
    }
};

int main() {
    CrimeRecordSystem system;
    system.run();
    return 0;
}