#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

struct JournalEntry {
    int id;
    char name[20];
    int age;
    double mark;
};

int main() {
    const std::string filename = "journal.bin";

    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) return 1;

    std::string names[10] = { "Ivan", "Oleg", "Anna", "Dima", "Kate", "Max", "Alex", "Yana", "Gleb", "Rita" };

    for (int i = 0; i < 10; i++) {
        JournalEntry entry;
        entry.id = i + 1;

        for (int j = 0; j < 20; j++) entry.name[j] = 0;
        for (int j = 0; j < names[i].length() && j < 19; j++) {
            entry.name[j] = names[i][j];
        }

        entry.age = 18 + i;
        entry.mark = 4.5 + (i * 0.1);

        outFile.write((char*)&entry, sizeof(JournalEntry));
    }
    outFile.close();

    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) return 1;

    std::cout << std::left << std::setw(5) << "ID"
        << std::setw(15) << "Name"
        << std::setw(10) << "Age"
        << "Mark" << std::endl;

    JournalEntry temp;
    for (int i = 0; i < 10; i++) {
        inFile.read((char*)&temp, sizeof(JournalEntry));
        std::cout << std::left << std::setw(5) << temp.id
            << std::setw(15) << temp.name
            << std::setw(10) << temp.age
            << temp.mark << std::endl;
    }

    inFile.seekg(0, std::ios::end);
    int size = inFile.tellg();
    std::cout << "\nFile size: " << size << " bytes" << std::endl;

    inFile.close();
    return 0;
}
