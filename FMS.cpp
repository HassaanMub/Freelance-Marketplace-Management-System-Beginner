#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;
// Clear Input Buffer
void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
// Global Vars : File Names
const string CLIENT_FILE     = "clients.txt";
const string FREELANCER_FILE = "freelancers.txt";
const string PROJECT_FILE    = "projects.txt";
// Project
class Project {
private:
    string title;
    double budget;
    string description;
public:
    Project(string t = "Untitled", double b = 0.0, string d = "No Description")
        : title(t), budget(b), description(d) {}
    void showProject() const {
        cout << "Project Title: " << title << endl;
        cout << "Budget: $" << budget << endl;
        cout << "Description: " << description << endl;
    }
    // Getters
    string getTitle() const { return title; }
    double getBudget() const { return budget; }
    string getDescription() const { return description; }
    // Setters
    void setTitle(string t) { title = t; }
    void setBudget(double b) { budget = b; }
    void setDescription(string d) { description = d; }
};
// Base User
class User {
protected:
    string name;
    int id;
public:
    User(string n = "Unknown", int i = 0) : name(n), id(i) {}
    virtual void showProfile() const = 0;
    virtual string getType() const = 0;
    // Getters
    string getName() const { return name; }
    int getId() const { return id; }
    // Setters
    void setName(string n) { name = n; }
    void setId(int i) { id = i; }
    // Destructor
    virtual ~User() {}
};
// Client
class Client : public User {
private:
    string company;
    Project project;
    bool hasProject;
public:
    Client(string n = "Unknown", int i = 0, string c = "Organization", bool hp = false, Project p = Project())
        : User(n, i), company(c), hasProject(hp), project(p) {}
    void showProfile() const {
        cout << "--- Client Profile ---\n";
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Company: " << company << endl;
        if (hasProject) {
            cout << "Project;\n";
            project.showProject();
        } else {
            cout << "Project: (None)\n";
        }
        cout << "------------\n";
    }
    // Getters
    string getType() const { return "Client"; }
    string getCompany() const { return company; }
    bool getHasProject() const { return hasProject; }
    Project getProject() const { return project; }
    // Setters
    void setCompany(string c) { company = c; }
    void setProject(Project p) {
        project = p;
        hasProject = true;
    }
    void removeProject() {
        hasProject = false;
        project = Project();
    }
};
// Freelancer
class Freelancer : public User {
private:
    string skill;
    Project assignedProject;
    bool hasProject;
public:
    Freelancer(string n = "Unknown", int i = 0, string s = "Unknown", bool hp = false, Project p = Project())
        : User(n, i), skill(s), hasProject(hp), assignedProject(p){}
    void showProfile() const {
        cout << "--- Freelancer Profile ---\n";
        cout << "Name: " << name  << endl;
        cout << "ID: " << id    << endl;
        cout << "Skill: " << skill << endl;
        if (hasProject) {
            cout << "Assigned Project:\n";
            assignedProject.showProject();
        } else {
            cout << "Assigned Project: (None)\n";
        }
        cout << "------------\n";
    }
    // Getters
    string getType() const { return "Freelancer"; }
    string getSkill() const { return skill; }
    bool getHasProject() const { return hasProject; }
    Project getProject() const { return assignedProject; }
    // Setters
    void setSkill(string s) { skill = s; }
    void assignProject(Project p) {
        assignedProject = p;
        hasProject = true;
    }
    void unassignProject(){
        hasProject = false;
        assignedProject = Project();
    }
};
// Save Functions
// Save Clients
void saveClients(vector<Client*>& clients) {
    ofstream writer(CLIENT_FILE);
    for (Client* c : clients) {
        writer << "Name: " << c->getName() << "\n";
        writer << "ID: " << c->getId() << "\n";
        writer << "Company: " << c->getCompany() << "\n";
        writer << "Has Project: " << c->getHasProject() << "\n";
        if (c->getHasProject()) {
            writer << "Project Title: " << c->getProject().getTitle() << "\n";
            writer << "Project Budget: " << c->getProject().getBudget() << "\n";
            writer << "Project Description: " << c->getProject().getDescription() << "\n";
        }
        writer << "------------\n";
    }
    writer.close();
}
// Save Freelancers
void saveFreelancers(vector<Freelancer*>& freelancers) {
    ofstream writer(FREELANCER_FILE);
    for (Freelancer* f : freelancers) {
        writer << "Name: " << f->getName() << "\n";
        writer << "ID: " << f->getId() << "\n";
        writer << "Skill: " << f->getSkill() << "\n";
        writer << "Has Project: " << f->getHasProject() << "\n";
        if (f->getHasProject()) {
            writer << "Project Title: " << f->getProject().getTitle() << "\n";
            writer << "Project Budget: " << f->getProject().getBudget() << "\n";
            writer << "Project Description: " << f->getProject().getDescription() << "\n";
        }
        writer << "------------\n";
    }
    writer.close();
}
// Save Projects
void saveProjects(vector<Project>& projects) {
    ofstream writer(PROJECT_FILE);
    for (Project& p : projects) {
        writer << "Title: " << p.getTitle() << "\n";
        writer << "Budget: " << p.getBudget() << "\n";
        writer << "Description: " << p.getDescription() << "\n";
        writer << "------------\n";
    }
    writer.close();
}
// Saves All
void saveAll(vector<Client*>& clients, vector<Freelancer*>& freelancers, vector<Project>& projects) {
    saveClients(clients);
    saveFreelancers(freelancers);
    saveProjects(projects);
    cout << "Data Saved!\n";
}
// Load Functions
// Load Clients
void loadClients(vector<Client*>& clients) {
    ifstream reader(CLIENT_FILE);
    if (!reader.is_open()) return;
    string line;
    while (getline(reader, line)) {
        string name = line.substr(6);
        getline(reader, line);
        int id = stoi(line.substr(4));
        getline(reader, line);
        string company = line.substr(9);
        getline(reader, line);
        bool hasProject = stoi(line.substr(13));
        Project p;
        if (hasProject) {
            getline(reader, line);
            p.setTitle(line.substr(15));
            getline(reader, line);
            p.setBudget(stod(line.substr(16)));
            getline(reader, line);
            p.setDescription(line.substr(21));
        }
        getline(reader, line);
        clients.push_back(new Client(name, id, company, hasProject, p));
    }
    reader.close();
}
// Load Freelancers
void loadFreelancers(vector<Freelancer*>& freelancers) {
    ifstream reader(FREELANCER_FILE);
    if (!reader.is_open()) return;
    string line;
    while (getline(reader, line)) {
        string name = line.substr(6);
        getline(reader, line);
        int id = stoi(line.substr(4));
        getline(reader, line);
        string skill = line.substr(7);
        getline(reader, line);
        bool hasProject = stoi(line.substr(13));
        Project p;
        if (hasProject) {
            getline(reader, line);
            p.setTitle(line.substr(15));
            getline(reader, line);
            p.setBudget(stod(line.substr(16)));
            getline(reader, line);
            p.setDescription(line.substr(21));
        }
        getline(reader, line);
        freelancers.push_back(new Freelancer(name, id, skill, hasProject, p));
    }
    reader.close();
}
// Load Projects
void loadProjects(vector<Project>& projects) {
    ifstream reader(PROJECT_FILE);
    if (!reader.is_open()) return;
    string line;
    while (getline(reader, line)) {
        string title       = line.substr(7);
        getline(reader, line);
        double budget      = stod(line.substr(8));
        getline(reader, line);
        string description = line.substr(13);
        getline(reader, line);
        projects.push_back(Project(title, budget, description));
    }
    reader.close();
}
// Load All
void loadAll(vector<Client*>& clients, vector<Freelancer*>& freelancers, vector<Project>& projects) {
    loadClients(clients);
    loadFreelancers(freelancers);
    loadProjects(projects);
}
// Marketplace
class Marketplace {
public:
    vector<Client*>     clients;
    vector<Freelancer*> freelancers;
    vector<Project>     projects;
private:
    Project inputProject() {
        string title, desc;
        double budget;
        cout << "Enter Project Title: ";
        getline(cin, title);
        cout << "Enter Project Budget: $";
        cin >> budget; 
        clearInput();
        cout << "Enter Project Description: ";
        getline(cin, desc);
        return Project(title, budget, desc);
    }
public:
    // Add Client
    void addClient() {
        string name, company;
        int id;
        cout << "\nEnter Name: ";
        getline(cin, name);
        cout << "Enter ID: ";
        cin >> id; 
        clearInput();
        cout << "Enter Company: ";
        getline(cin, company);
        bool hp = false;
        Project p;
        char ch;
        cout << "Add a Project for this Client? (y/n): ";
        cin >> ch; 
        clearInput();
        if (ch == 'y' || ch == 'Y') { 
            p = inputProject(); 
            hp = true; 
        }
        clients.push_back(new Client(name, id, company, hp, p));
        cout << "Client Added!\n";
    }
    // Edit Client
    void editClient() {
        if (clients.empty()) { 
            cout << "No Clients to Edit.\n"; 
            return; 
        }
        showClients();
        int idx;
        cout << "Enter Index to Edit (1-" << clients.size() << "): ";
        cin >> idx; 
        clearInput();
        if (idx < 1 || idx > (int)clients.size()) { 
            cout << "Invalid Index.\n"; 
            return; 
        }
        Client* c = clients[idx - 1];
        cout<<"Enter New Values, (Enter to Skip);\n";
        cout << "New Name (" << c->getName() << "): ";
        string s; 
        getline(cin, s); 
        if (!s.empty()) c->setName(s);
        cout << "New Company (" << c->getCompany() << "): ";
        getline(cin, s); 
        if (!s.empty()) c->setCompany(s);
        cout << "New ID (" << c->getId() << "): ";
        getline(cin, s); 
        if (!s.empty()) c->setId(stoi(s));
        char ch;
        cout << "Edit project? (y/n): ";
        cin >> ch; 
        clearInput();
        if (ch == 'y' || ch == 'Y') c->setProject(inputProject());
        cout << "Client Edited!\n";
    }
    // Delete Clients
    void deleteClient() {
        if (clients.empty()) { 
            cout << "No Clients to Delete.\n"; 
            return; 
        }
        showClients();
        int idx;
        cout << "Enter Index to Delete (1-" << clients.size() << "): ";
        cin >> idx; clearInput();
        if (idx < 1 || idx > (int)clients.size()) { 
            cout << "Invalid Index!\n"; 
            return; 
        }
        delete clients[idx - 1];
        clients.erase(clients.begin() + idx - 1);
        cout << "Client Deleted!\n";
    }
    // Display Clients
    void showClients() const {
        if (clients.empty()) { 
            cout << "No Clients Found!\n"; 
            return; 
        }
        for (int i = 0; i < (int)clients.size(); i++) {
            cout << "\n(" << (i + 1) << ")\n";
            clients[i]->showProfile();
        }
    }
    // Add Freelancer
    void addFreelancer() {
        string name, skill;
        int id;
        cout << "\nEnter Name: ";
        getline(cin, name);
        cout << "Enter ID: ";
        cin >> id;
        clearInput();
        cout << "Enter Skill: ";
        getline(cin, skill);
        bool hp = false;
        Project p;
        char ch;
        cout << "Assign a Project? (y/n): ";
        cin >> ch; clearInput();
        if (ch == 'y' || ch == 'Y') {
            if (!projects.empty()) {
                cout << "Pick From Existing Projects? (y/n): ";
                cin >> ch; clearInput();
                if (ch == 'y' || ch == 'Y') {
                    showProjects();
                    int idx;
                    cout << "Enter Project Index: ";
                    cin >> idx; clearInput();
                    if (idx >= 1 && idx <= (int)projects.size()) {
                        p = projects[idx - 1]; 
                        hp = true;
                    } else { 
                        cout << "Invalid Index. No Project Assigned.\n"; 
                    }
                } else { 
                    p = inputProject(); 
                    hp = true; 
                }
            } else {
                cout << "No Existing Projects Enter a New One)\n";
                p = inputProject(); 
                hp = true;
            }
        }
        freelancers.push_back(new Freelancer(name, id, skill, hp, p));
        cout << "Freelancer Added!\n";
    }
    // Edit Freelancer
    void editFreelancer() {
        if (freelancers.empty()) { 
            cout << "No Freelancers to Edit.\n"; 
            return; 
        }
        showFreelancers();
        int idx;
        cout << "Enter Index to Edit (1-" << freelancers.size() << "): ";
        cin >> idx; 
        clearInput();
        if (idx < 1 || idx > (int)freelancers.size()) { 
            cout << "Invalid Index.\n"; 
            return; 
        }
        Freelancer* f = freelancers[idx - 1];
        cout<<"Enter New Values, (Enter to Skip);\n";
        cout << "New Name (" << f->getName() << "): ";
        string s; 
        getline(cin, s); 
        if (!s.empty()) f->setName(s);
        cout << "New Skill (" << f->getSkill() << "): ";
        getline(cin, s); 
        if (!s.empty()) f->setSkill(s);
        cout << "New ID (" << f->getId() << "): ";
        getline(cin, s); 
        if (!s.empty()) f->setId(stoi(s));
        char ch;
        cout << "Edit Assigned Project? (y/n): ";
        cin >> ch; 
        clearInput();
        if (ch == 'y' || ch == 'Y') f->assignProject(inputProject());
        cout << "Freelancer Edited!\n";
    }
    // Delete Freelancer
    void deleteFreelancer() {
        if (freelancers.empty()) { 
            cout << "No Freelancers to Delete!\n"; 
            return; 
        }
        showFreelancers();
        int idx;
        cout << "Enter Index to Delete (1-" << freelancers.size() << "): ";
        cin >> idx; 
        clearInput();
        if (idx < 1 || idx > (int)freelancers.size()) { 
            cout << "Invalid Index.\n"; 
            return; 
        }
        delete freelancers[idx - 1];
        freelancers.erase(freelancers.begin() + idx - 1);
        cout << "Freelancer Deleted!\n";
    }
    // Display Freelancers
    void showFreelancers() const {
        if (freelancers.empty()) { 
            cout << "No Freelancers Found!\n"; 
            return; 
        }
        for (int i = 0; i < (int)freelancers.size(); i++) {
            cout << "\n(" << (i + 1) << ")\n";
            freelancers[i]->showProfile();
        }
    }
    // Add Project
    void addProject() {
        if (clients.empty()) {
            cout << "A Project Must be Linked to a Client Please Add a Client First.\n";
            return;
        }
        showClients();
        int idx;
        cout << "Link this Project to which Client? (1-" << clients.size() << "): ";
        cin >> idx; 
        clearInput();
        if (idx < 1 || idx > (int)clients.size()) { 
            cout << "Invalid Index!\n"; 
            return; 
        }
        Project p = inputProject();
        clients[idx - 1]->setProject(p);
        projects.push_back(p);
        cout << "Project Added and Linked to (" << clients[idx-1]->getName() << ")\n";
    }
    // Edit Project
    void editProject() {
        if (projects.empty()) { 
            cout << "No Projects to Edit.\n"; 
            return; 
        }
        showProjects();
        int idx;
        cout << "Enter Index to Edit (1-" << projects.size() << "): ";
        cin >> idx; 
        clearInput();
        if (idx < 1 || idx > (int)projects.size()) { 
            cout << "Invalid Index.\n"; 
            return; 
        }
        Project& p = projects[idx - 1];
        cout<<"Enter New Values, (Enter to Skip);\n";
        cout << "New Title (" << p.getTitle() << "): ";
        string s; 
        getline(cin, s); 
        if (!s.empty()) p.setTitle(s);

        cout << "New Budget ($" << p.getBudget() << "): ";
        getline(cin, s); 
        if (!s.empty()) p.setBudget(stod(s));

        cout << "New Description (" << p.getDescription() << "): ";
        getline(cin, s); 
        if (!s.empty()) p.setDescription(s);
        cout << "Project Edited!\n";
    }
    // Delete Project
    void deleteProject() {
        if (projects.empty()) { 
            cout << "No Projects to Delete.\n"; 
            return; 
        }
        showProjects();
        int idx;
        cout << "Enter Index to Delete (1-" << projects.size() << "): ";
        cin >> idx; 
        clearInput();
        if (idx < 1 || idx > (int)projects.size()) { 
            cout << "Invalid Index.\n"; 
            return; 
        }
        projects.erase(projects.begin() + idx - 1);
        cout << "Project deleted!\n";
    }
    // Display Projects
    void showProjects() const {
        if (projects.empty()) { 
            cout << "No Projects Found.\n"; 
            return; 
        }
        for (int i = 0; i < (int)projects.size(); i++) {
            cout << "\n(" << (i + 1) << ")\n";
            projects[i].showProject();
        }
    }
    // Destructor
    ~Marketplace() {
        for (auto* c : clients) delete c;
        for (auto* f : freelancers) delete f;
    }
};
// Manage Clients Menu
void manageClients(Marketplace& mp) {
    int choice;
    do {
        cout << "\n--- Manage Clients ---\n";
        cout << "Press 1 to Add Clients\n";
        cout << "Press 2 to Edit Clients\n";
        cout << "Press 3 to Delete Clients\n";
        cout << "Press 4 to Back\n";
        cout << "Enter Choice: ";
        cin >> choice; 
        clearInput();
        switch (choice) {
            case 1: mp.addClient();    break;
            case 2: mp.editClient();   break;
            case 3: mp.deleteClient(); break;
            case 4: break;
            default: cout << "Invalid Option.\n";
        }
    } while (choice != 4);
}
// Manage Freelancers Menu
void manageFreelancers(Marketplace& mp) {
    int choice;
    do {
        cout << "\n--- Manage Freelancers ---\n";
        cout << "Press 1 to Add Freelancers\n";
        cout << "Press 2 to Edit Freelancers\n";
        cout << "Press 3 to Delete Freelancers\n";
        cout << "Press 4 to Back\n";
        cout << "Enter Choice: ";
        cin >> choice; 
        clearInput();
        switch (choice) {
            case 1: mp.addFreelancer();    break;
            case 2: mp.editFreelancer();   break;
            case 3: mp.deleteFreelancer(); break;
            case 4: break;
            default: cout << "Invalid Option.\n";
        }
    } while (choice != 4);
}
// Manage Projects Menu
void manageProjects(Marketplace& mp) {
    int choice;
    do {
        cout << "\n--- Manage Projects ---\n";
        cout << "Press 1 to Add Project\n";
        cout << "Press 2 to Edit Project\n";
        cout << "Press 3 to Delete Project\n";
        cout << "Press 4 to Back\n";
        cout << "Enter Choice: ";
        cin >> choice; 
        clearInput();
        switch (choice) {
            case 1: mp.addProject();    break;
            case 2: mp.editProject();   break;
            case 3: mp.deleteProject(); break;
            case 4: break;
            default: cout << "Invalid Option.\n";
        }
    } while (choice != 4);
}
// Main
int main() {
    Marketplace mp;
    loadAll(mp.clients, mp.freelancers, mp.projects);
    int choice;
    do {
        cout << "--- Freelane Marketplace System ---\n";
        cout << "Press 1 to Manage Freelancers\n";
        cout << "Press 2 to Manage Clients\n";
        cout << "Press 3 to Manage Projects\n";
        cout << "Press 4 to Display All Freelancers\n";
        cout << "Press 5 to Display All Clients\n";
        cout << "Press 6 to Display All Projects\n";
        cout << "Press 7 to Save & Exit\n";
        cout << "Enter Choice: ";
        cin >> choice; clearInput();
        switch (choice) {
            case 1: manageFreelancers(mp); break;
            case 2: manageClients(mp);     break;
            case 3: manageProjects(mp);    break;
            case 4: mp.showFreelancers();  break;
            case 5: mp.showClients();      break;
            case 6: mp.showProjects();     break;
            case 7:
                saveAll(mp.clients, mp.freelancers, mp.projects);
                cout << "\nData Saved!\n";
                cout << "Exiting...\n";
                break;
            default: cout << "Invalid Option Try Again!\n";
        }
    } while (choice != 7);
    return 0;
}