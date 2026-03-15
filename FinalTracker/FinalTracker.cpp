#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
#include <vector>

// مفتاح التشفير الخاص بك (لا تخبر به أحداً!)
const char ENCRYPTION_KEY = 'K';

// دالة التشفير وفك التشفير
std::string encryptDecrypt(std::string data) {
    std::string output = data;
    for (int i = 0; i < data.length(); i++)
        output[i] = data[i] ^ ENCRYPTION_KEY;
    return output;
}

int main() {
    std::string fileName = "source_data.txt";
    int choice;

    std::cout << "--- Digital Security Suite ---" << std::endl;
    std::cout << "1. Write Encrypted Data\n2. Read & Decrypt Data\nChoice: ";
    std::cin >> choice;

    if (choice == 1) {
        std::string content;
        std::cout << "Enter secret message to protect: ";
        std::cin.ignore();
        std::getline(std::cin, content);

        // تشفير النص قبل حفظه
        std::string encrypted = encryptDecrypt(content);
        std::ofstream file(fileName, std::ios::binary);
        file << encrypted;
        file.close();
        std::cout << "[✓] Data encrypted and saved to source_data.txt" << std::endl;
    }
    else if (choice == 2) {
        std::ifstream file(fileName, std::ios::binary);
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();

        // فك التشفير للعرض
        std::string decrypted = encryptDecrypt(content);
        std::cout << "\n[!] Content in File (Encrypted): " << content << std::endl;
        std::cout << "[✓] Content Decrypted: " << decrypted << std::endl;
    }

    return 0;
}