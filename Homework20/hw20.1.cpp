#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;

class Abonent {
    char* NSP;
    int home;
    int work;
    int mobile;
    char* info;

public:
    Abonent()
        : NSP(nullptr), home(0), work(0), mobile(0), info(nullptr) {
    }

    Abonent(const char* nsp, int h, int w, int m, const char* inf) {
        NSP = new char[strlen(nsp) + 1];
        strcpy_s(NSP, strlen(nsp) + 1, nsp);

        home = h;
        work = w;
        mobile = m;

        info = new char[strlen(inf) + 1];
        strcpy_s(info, strlen(inf) + 1, inf);
    }

    void set(const char* nsp, int h, int w, int m, const char* inf) {
        NSP = new char[strlen(nsp) + 1];
        strcpy_s(NSP, strlen(nsp) + 1, nsp);

        info = new char[strlen(inf) + 1];
        strcpy_s(info, strlen(inf) + 1, inf);

        home = h;
        work = w;
        mobile = m;
    }

    const char* getNSP() const { return NSP; }

    void print() const {
        cout << "Name: " << NSP << endl;
        cout << "Home phone: " << home << endl;
        cout << "Work phone: " << work << endl;
        cout << "Mobile phone: " << mobile << endl;
        cout << "Additional info: " << info << endl;
    }

    void save(FILE* f) const {
        size_t len1 = strlen(NSP) + 1;
        fwrite(&len1, sizeof(len1), 1, f);
        fwrite(NSP, len1, 1, f);

        fwrite(&home, sizeof(home), 1, f);
        fwrite(&work, sizeof(work), 1, f);
        fwrite(&mobile, sizeof(mobile), 1, f);

        size_t len2 = strlen(info) + 1;
        fwrite(&len2, sizeof(len2), 1, f);
        fwrite(info, len2, 1, f);
    }

    void load(FILE* f) {
        size_t len1;
        fread(&len1, sizeof(len1), 1, f);
        NSP = new char[len1];
        fread(NSP, len1, 1, f);

        fread(&home, sizeof(home), 1, f);
        fread(&work, sizeof(work), 1, f);
        fread(&mobile, sizeof(mobile), 1, f);

        size_t len2;
        fread(&len2, sizeof(len2), 1, f);
        info = new char[len2];
        fread(info, len2, 1, f);
    }

    ~Abonent() {
        delete[] NSP;
        delete[] info;
    }
};

#define MAX_ABONENTS 100

class PhoneBook {
    Abonent* arr[MAX_ABONENTS];
    int size;

public:
    PhoneBook() : size(0) {}

    void add() {
        if (size >= MAX_ABONENTS) {
            cout << "Phonebook is full.\n";
            return;
        }

        char nsp[100], inf[200];
        int h, w, m;

        cin.ignore();
        cout << "Enter full name: ";
        cin.getline(nsp, 100);

        cout << "Enter home phone: ";
        cin >> h;

        cout << "Enter work phone: ";
        cin >> w;

        cout << "Enter mobile phone: ";
        cin >> m;

        cin.ignore();
        cout << "Enter additional info: ";
        cin.getline(inf, 200);

        arr[size] = new Abonent(nsp, h, w, m, inf);
        size++;

        cout << "Added successfully.\n";
    }

    void showAll() {
        if (size == 0) {
            cout << "Phonebook is empty.\n";
            return;
        }

        for (int i = 0; i < size; i++) {
            arr[i]->print();
            cout << "----------------------\n";
        }
    }

    void find() {
        char target[100];
        cin.ignore();
        cout << "Enter name to search: ";
        cin.getline(target, 100);

        for (int i = 0; i < size; i++) {
            if (strcmp(arr[i]->getNSP(), target) == 0) {
                arr[i]->print();
                return;
            }
        }
        cout << "Not found.\n";
    }

    void removeByName() {
        char target[100];
        cin.ignore();
        cout << "Enter name to delete: ";
        cin.getline(target, 100);

        for (int i = 0; i < size; i++) {
            if (strcmp(arr[i]->getNSP(), target) == 0) {
                delete arr[i];
                for (int j = i; j < size - 1; j++)
                    arr[j] = arr[j + 1];

                size--;
                cout << "Deleted.\n";
                return;
            }
        }

        cout << "Not found.\n";
    }

    void saveToFile() {
        FILE* f;
        fopen_s(&f, "phonebook.dat", "wb");
        if (!f) {
            cout << "Error opening file.\n";
            return;
        }

        fwrite(&size, sizeof(size), 1, f);
        for (int i = 0; i < size; i++)
            arr[i]->save(f);

        fclose(f);
        cout << "Saved successfully.\n";
    }

    void loadFromFile() {
        FILE* f;
        fopen_s(&f, "phonebook.dat", "rb");
        if (!f) {
            cout << "File not found.\n";
            return;
        }

        fread(&size, sizeof(size), 1, f);

        for (int i = 0; i < size; i++) {
            arr[i] = new Abonent();
            arr[i]->load(f);
        }

        fclose(f);
        cout << "Loaded successfully.\n";
    }
};

int main() {
    PhoneBook pb;
    int choice;

    while (true) {
        cout << "\n1. Add abonent\n"
            << "2. Show all\n"
            << "3. Search abonent\n"
            << "4. Delete abonent\n"
            << "5. Save to file\n"
            << "6. Load from file\n"
            << "0. Exit\n"
            << "Your choice: ";

        cin >> choice;

        switch (choice) {
        case 1: pb.add(); break;
        case 2: pb.showAll(); break;
        case 3: pb.find(); break;
        case 4: pb.removeByName(); break;
        case 5: pb.saveToFile(); break;
        case 6: pb.loadFromFile(); break;
        case 0: return 0;
        default: cout << "Invalid choice.\n";
        }
    }
}
