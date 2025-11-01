#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>

#define umap std::unordered_map
using std::string;

umap<string, int> phonebook;

struct Contact{
    int id;
    string name;
};

void load(){
    std::ifstream file("phonebook.txt");
    if(!file.is_open()) {
        std::cout<<"no valid file";
        return;
    }
    
    Contact contact;

    while(file>>contact.id){
        file.ignore();
        std::getline(file, contact.name);
        phonebook.insert({contact.name, contact.id});
    }

    file.close();
}

void save(){
    std::ofstream file("phonebook.txt");
    if(!file.is_open()) {
        std::cout<<"no valid file";
        return;
    }

    for(const auto& [name, id] : phonebook){
        file << id << " " << name << "\n";
    }

    file.close();
}

void addContact(){
    Contact contact;
    std::cout<<"#: ";
    std::cin>>contact.id;

    for(const auto& [name, id]:phonebook){
        if(id == contact.id){
            std::cout<<"number already exists";
            return;
        }
    }

    std::cin.ignore();
    std::cout<<"Name: ";
    std::cin>>contact.name;
    phonebook.insert({contact.name, contact.id});
}

void deleteContact(){
    Contact contact;
    std::cout<<"Delete Contact name: ";
    std::cin>>contact.name;

    auto it = phonebook.find(contact.name);
    if(it!=phonebook.end()){
        phonebook.erase(it);
    } else {
        std::cout<<"not found\n";
    }
}

void lookUp(){
    Contact contact;
    std::cout<<"Find: ";
    std::cin>>contact.name;

    auto it=phonebook.find(contact.name);
    if(it!=phonebook.end()){
        std::cout << it->second << '\n';
    } else {
        std::cout<<"not found\n";
    }
}

void showContacts(){
    for(auto const [name, id]: phonebook){
        std::cout<<name<<': '<<id<<'\n';
    }
}

void displayMenu() {
    std::cout << "\n=== Phonebook ===\n";
    std::cout << "1. Add contact\n";
    std::cout << "2. Remove contact\n";
    std::cout << "3. List contacts\n";
    std::cout << "4. Save and Quit\n";
    std::cout<< "5. Look up contacts\n";
    std::cout << "Enter your choice: ";
}

int main(){
    load();
    int option;
    bool temp = true;
    while(temp){
        displayMenu();
        std::cin>>option;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch(option) {
            case 1:
                addContact();
                break;
            case 2:
                deleteContact();
                break;
            case 3:
                showContacts();
                break;
            case 4:
                lookUp();
            case 5:
                std::cout << "Goodbye!\n";
                temp = false;
                break;
            default:
                std::cout << "Invalid choice! Please enter a number between 1 and 4.\n";
        }
    }

    return 0;
}