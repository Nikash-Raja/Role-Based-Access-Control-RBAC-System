#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

// Abstract Base Class
class Role {
public:
    virtual ~Role() {}
    
    // Pure virtual functions
    virtual bool canCreate() = 0;
    virtual bool canRead() = 0;
    virtual bool canUpdate() = 0;
    virtual bool canDelete() = 0;
    
    // CRUD operations
    virtual void performCreate() = 0;
    virtual void performRead() = 0;
    virtual void performUpdate(int currentUserId = 0) = 0;
    virtual void performDelete() = 0;
    
    virtual string getRoleName() = 0;
    virtual void showMenu() = 0;  // Show only allowed options
};

// Admin class
class Admin : public Role {
public:
    bool canCreate() override { return true; }
    bool canRead() override { return true; }
    bool canUpdate() override { return true; }
    bool canDelete() override { return true; }
    
    string getRoleName() override { return "Admin"; }
    
    void showMenu() override {
        cout << "\n=== ADMIN MENU ===" << endl;
        cout << "1. Create User" << endl;
        cout << "2. Read Users" << endl;
        cout << "3. Update User" << endl;
        cout << "4. Delete User" << endl;
        cout << "5. Change Role" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";
    }
    
    void performCreate() override {
        cout << "\n=== CREATE NEW USER ===" << endl;
        
        int id;
        string name, email;
        int roleChoice;
        
        cout << "Enter User ID: ";
        cin >> id;
        cin.ignore();
        
        cout << "Enter Name: ";
        getline(cin, name);
        
        cout << "Enter Email: ";
        getline(cin, email);
        
        cout << "Select Role (1=Admin, 2=Member, 3=Guest): ";
        cin >> roleChoice;
        
        string role;
        if (roleChoice == 1) role = "Admin";
        else if (roleChoice == 2) role = "Member";
        else role = "Guest";
        
        // Check if ID already exists
        ifstream checkFile("users.txt");
        string line;
        while (getline(checkFile, line)) {
            stringstream ss(line);
            int existingId;
            ss >> existingId;
            if (existingId == id) {
                cout << "Error: User ID already exists!" << endl;
                checkFile.close();
                return;
            }
        }
        checkFile.close();
        
        // Append to file
        ofstream file("users.txt", ios::app);
        if (!file) {
            cout << "Error: Cannot open file!" << endl;
            return;
        }
        file << id << " " << name << " " << email << " " << role << endl;
        file.close();
        
        cout << "User created successfully as " << role << "!" << endl;
    }
    
    void performRead() override {
        cout << "\n=== ALL USERS ===" << endl;
        
        ifstream file("users.txt");
        if (!file) {
            cout << "No users file found." << endl;
            return;
        }
        
        string line;
        int count = 0;
        
        while (getline(file, line)) {
            cout << line << endl;
            count++;
        }
        file.close();
        
        if (count == 0) {
            cout << "No users found." << endl;
        }
    }
    
    void performUpdate(int currentUserId = 0) override {
        cout << "\n=== UPDATE ANY USER ===" << endl;
        
        int searchId;
        cout << "Enter User ID to update: ";
        cin >> searchId;
        
        string lines[100];
        int count = 0;
        bool found = false;
        
        ifstream infile("users.txt");
        if (!infile) {
            cout << "Cannot open users file!" << endl;
            return;
        }
        
        string line;
        while (getline(infile, line) && count < 100) {
            stringstream ss(line);
            int id;
            string name, email, role;
            ss >> id >> name >> email >> role;
            
            if (id == searchId) {
                found = true;
                cout << "Current: " << line << endl;
                
                string newName, newEmail;
                cout << "Enter new name: ";
                cin >> newName;
                cout << "Enter new email: ";
                cin >> newEmail;
                
                // Ask for new role
                int roleChoice;
                cout << "Select new role (1=Admin, 2=Member, 3=Guest): ";
                cin >> roleChoice;
                
                string newRole;
                if (roleChoice == 1) newRole = "Admin";
                else if (roleChoice == 2) newRole = "Member";
                else newRole = "Guest";
                
                lines[count] = to_string(id) + " " + newName + " " + newEmail + " " + newRole;
                cout << "User updated to " << newRole << "!" << endl;
            } else {
                lines[count] = line;
            }
            count++;
        }
        infile.close();
        
        if (!found) {
            cout << "User not found." << endl;
            return;
        }
        
        // Write back to file
        ofstream outfile("users.txt");
        if (!outfile) {
            cout << "Error: Cannot write to file!" << endl;
            return;
        }
        
        for (int i = 0; i < count; i++) {
            outfile << lines[i] << endl;
        }
        outfile.close();
    }
    
    void performDelete() override {
        cout << "\n=== DELETE USER ===" << endl;
        
        int searchId;
        cout << "Enter User ID to delete: ";
        cin >> searchId;
        
        string lines[100];
        int count = 0;
        bool found = false;
        
        ifstream infile("users.txt");
        if (!infile) {
            cout << "Cannot open users file!" << endl;
            return;
        }
        
        string line;
        while (getline(infile, line) && count < 100) {
            stringstream ss(line);
            int id;
            string name, email, role;
            ss >> id >> name >> email >> role;
            
            if (id == searchId) {
                found = true;
                cout << "Deleted user: " << line << endl;
            } else {
                lines[count] = line;
                count++;
            }
        }
        infile.close();
        
        if (!found) {
            cout << "User not found." << endl;
            return;
        }
        
        ofstream outfile("users.txt");
        if (!outfile) {
            cout << "Error: Cannot write to file!" << endl;
            return;
        }
        
        for (int i = 0; i < count; i++) {
            outfile << lines[i] << endl;
        }
        outfile.close();
        cout << "User deleted successfully!" << endl;
    }
};

// Member class
class Member : public Role {
private:
    int memberId;
    
public:
    Member(int id = 0) : memberId(id) {}
    
    bool canCreate() override { return false; }
    bool canRead() override { return true; }
    bool canUpdate() override { return true; }
    bool canDelete() override { return false; }
    
    string getRoleName() override { return "Member"; }
    
    void showMenu() override {
        cout << "\n=== MEMBER MENU ===" << endl;
        cout << "1. Read Users" << endl;
        cout << "2. Update My Profile" << endl;
        cout << "3. Change Role" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";
    }
    
    void setMemberId(int id) { memberId = id; }
    int getMemberId() { return memberId; }
    
    void performCreate() override {
        cout << "Members cannot create new users." << endl;
    }
    
    void performRead() override {
        cout << "\n=== USER LIST (Member View) ===" << endl;
        
        ifstream file("users.txt");
        if (!file) {
            cout << "No users file found." << endl;
            return;
        }
        
        string line;
        int count = 0;
        
        while (getline(file, line)) {
            stringstream ss(line);
            int id;
            string name, email, role;
            ss >> id >> name >> email >> role;
            
            cout << "ID: " << id << " | Name: " << name << " | Role: " << role << endl;
            count++;
        }
        file.close();
        
        if (count == 0) {
            cout << "No users found." << endl;
        }
    }
    
    void performUpdate(int currentUserId = 0) override {
        if (memberId == 0) {
            cout << "Error: No member ID set! Please login with your ID." << endl;
            return;
        }
        
        cout << "\n=== UPDATE MY PROFILE ===" << endl;
        
        string lines[100];
        int count = 0;
        bool found = false;
        
        ifstream infile("users.txt");
        if (!infile) {
            cout << "Cannot open users file!" << endl;
            return;
        }
        
        string line;
        while (getline(infile, line) && count < 100) {
            stringstream ss(line);
            int id;
            string name, email, role;
            ss >> id >> name >> email >> role;
            
            if (id == memberId) {
                if (role == "Member") {
                    found = true;
                    cout << "Current Profile: " << line << endl;
                    
                    string newName, newEmail;
                    cout << "Enter new name: ";
                    cin >> newName;
                    cout << "Enter new email: ";
                    cin >> newEmail;
                    
                    // Keep role as Member
                    lines[count] = to_string(id) + " " + newName + " " + newEmail + " Member";
                    cout << "Profile updated successfully!" << endl;
                } else {
                    cout << "Error: Your account is not a Member account!" << endl;
                    lines[count] = line;
                }
            } else {
                lines[count] = line;
            }
            count++;
        }
        infile.close();
        
        if (!found) {
            cout << "Your account not found in system." << endl;
            return;
        }
        
        ofstream outfile("users.txt");
        if (!outfile) {
            cout << "Error: Cannot write to file!" << endl;
            return;
        }
        
        for (int i = 0; i < count; i++) {
            outfile << lines[i] << endl;
        }
        outfile.close();
    }
    
    void performDelete() override {
        cout << "Members cannot delete users." << endl;
    }
};

// Guest class
class Guest : public Role {
public:
    bool canCreate() override { return false; }
    bool canRead() override { return true; }
    bool canUpdate() override { return false; }
    bool canDelete() override { return false; }
    
    string getRoleName() override { return "Guest"; }
    
    void showMenu() override {
        cout << "\n=== GUEST MENU ===" << endl;
        cout << "1. Read Users" << endl;
        cout << "2. Change Role" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
    }
    
    void performCreate() override {
        cout << "Guests cannot create users." << endl;
    }
    
    void performRead() override {
        cout << "\n=== PUBLIC USER LIST ===" << endl;
        
        ifstream file("users.txt");
        if (!file) {
            cout << "No users file found." << endl;
            return;
        }
        
        string line;
        int count = 0;
        
        while (getline(file, line)) {
            stringstream ss(line);
            int id;
            string name, email, role;
            ss >> id >> name >> email >> role;
            
            cout << "Name: " << name << " | Role: " << role << endl;
            count++;
        }
        file.close();
        
        if (count == 0) {
            cout << "No users found." << endl;
        }
    }
    
    void performUpdate(int currentUserId = 0) override {
        cout << "Guests cannot update user information." << endl;
    }
    
    void performDelete() override {
        cout << "Guests cannot delete users." << endl;
    }
};

// User Management System
class UserSystem {
private:
    Role* currentRole;
    
    int loginMember() {
        int memberId;
        cout << "\n=== MEMBER LOGIN ===" << endl;
        cout << "Enter your Member ID: ";
        cin >> memberId;
        
        // Check if ID exists and is a Member
        ifstream file("users.txt");
        if (!file) {
            cout << "No users file found." << endl;
            return 0;
        }
        
        string line;
        bool found = false;
        while (getline(file, line)) {
            stringstream ss(line);
            int id;
            string name, email, role;
            ss >> id >> name >> email >> role;
            
            if (id == memberId && role == "Member") {
                found = true;
                cout << "Welcome " << name << "!" << endl;
                break;
            }
        }
        file.close();
        
        if (!found) {
            cout << "Invalid Member ID or not a Member account!" << endl;
            return 0;
        }
        
        return memberId;
    }
    
public:
    UserSystem() : currentRole(nullptr) {}
    
    ~UserSystem() {
        if (currentRole) delete currentRole;
    }
    
    void selectRole() {
        int choice;
        cout << "\n=== SELECT ROLE ===" << endl;
        cout << "1. Admin (Full Access)" << endl;
        cout << "2. Member (Read & Update own profile)" << endl;
        cout << "3. Guest (Read-only)" << endl;
        cout << "Enter choice (1-3): ";
        
        if (!(cin >> choice) || choice < 1 || choice > 3) {
            cout << "Invalid choice! Defaulting to Guest." << endl;
            cin.clear();
            cin.ignore(100, '\n');
            choice = 3;
        }
        
        if (currentRole) delete currentRole;
        
        if (choice == 1) {
            currentRole = new Admin();
            cout << "Logged in as Admin (Full Access)" << endl;
        } else if (choice == 2) {
            // Member needs to login with ID
            int memberId = loginMember();
            if (memberId == 0) {
                cout << "Login failed. Defaulting to Guest." << endl;
                currentRole = new Guest();
            } else {
                Member* member = new Member();
                member->setMemberId(memberId);
                currentRole = member;
            }
        } else {
            currentRole = new Guest();
            cout << "Logged in as Guest (Read-only)" << endl;
        }
    }
    
    void run() {
        cout << "=================================" << endl;
        cout << "   ROLE-BASED MANAGEMENT SYSTEM" << endl;
        cout << "=================================" << endl;
        
        selectRole();
        
        int choice;
        bool running = true;
        
        while (running) {
            currentRole->showMenu();
            
            if (!(cin >> choice)) {
                cout << "Invalid input!" << endl;
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }
            
            // Handle menu based on role type
            if (dynamic_cast<Admin*>(currentRole)) {
                // Admin menu
                switch (choice) {
                    case 1: currentRole->performCreate(); break;
                    case 2: currentRole->performRead(); break;
                    case 3: currentRole->performUpdate(); break;
                    case 4: currentRole->performDelete(); break;
                    case 5: selectRole(); break;
                    case 6: running = false; break;
                    default: cout << "Invalid choice!" << endl;
                }
            } else if (dynamic_cast<Member*>(currentRole)) {
                // Member menu
                switch (choice) {
                    case 1: currentRole->performRead(); break;
                    case 2: currentRole->performUpdate(); break;
                    case 3: selectRole(); break;
                    case 4: running = false; break;
                    default: cout << "Invalid choice!" << endl;
                }
            } else {
                // Guest menu
                switch (choice) {
                    case 1: currentRole->performRead(); break;
                    case 2: selectRole(); break;
                    case 3: running = false; break;
                    default: cout << "Invalid choice!" << endl;
                }
            }
        }
        
        cout << "\nExiting system. Goodbye!" << endl;
    }
};

int main() {
    // Create initial users file if it doesn't exist
    ifstream testFile("users.txt");
    if (!testFile) {
        ofstream newFile("users.txt");
        newFile << "1001 Admin1 admin@system.com Admin" << endl;
        newFile << "1002 Member1 member@test.com Member" << endl;
        newFile << "1003 Guest1 guest@test.com Guest" << endl;
        newFile.close();
        cout << "Created initial users file with sample users." << endl;
        cout << "Admin ID: 1001, Member ID: 1002, Guest ID: 1003" << endl;
    }
    testFile.close();
    
    UserSystem system;
    system.run();
    return 0;
}