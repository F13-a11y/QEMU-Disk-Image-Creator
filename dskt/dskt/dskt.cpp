#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <windows.h>
#include <cstdlib>
using namespace std;

int main() {
    string user = getenv("USERNAME");
    string datatype, name, curr, amount;

    system("cls");
    cout << "Enter disk type (eg. raw,qcow2,vmdk,vdi,vhd,vhdx...):\n";
    cin >> datatype;

    system("cls");
    cout << "Enter file name (without extension):\n";
    cin >> name;

    cout << "Enter amount of storage:\n";
    cin >> amount;

    cout << "Enter storage unit\nMB = M\nGB = G\nKB = K\n:\n";
    cin >> curr;

    string source = "C:\\Program Files\\qemu\\" + name + ".img";
    string dest = "C:\\Users\\" + user + "\\Desktop\\" + name + ".img";
    string command = "qemu-img create -f " + datatype + " " + name + ".img " + amount + curr;

    char choice;
    cout << "Selected Parameters:\n"
        << "Disk type : " << datatype << "\n"
        << "File name : " << name << "\n"
        << "Amount of storage : " << amount << "\n"
        << "Storage unit : " << curr << "\n\n"
        << "You want to create disk image with selected parameters?(Y/N)\n";
    cin >> choice;

    if (choice == 'N' || choice == 'n') {
        system("cls");
        cout << "Operation cancelled by user.\nPress any key to exit...";
        system("pause >nul");
        return 0;
    }
    else if (choice == 'Y' || choice == 'y') {
        system(command.c_str());
        system("cls");

        if (MoveFileA(source.c_str(), dest.c_str())) {
            cout << "Disk image created to desktop successfully.\nPress any key to close";
            system("pause >nul");
            return 0;
        }
        else {
            cout << "The disk image created from the QEMU directory could not be moved to the desktop.\n"
                << "This may be due to various reasons, please check QEMU’s directory.\n"
                << "Press any key to exit...";
            system("pause >nul");
            return 1;
        }
    }
    else {
        system("cls");
        cout << "Invalid choice entered.\nPress any key to exit...";
        system("pause >nul");
        return 1;
    }
}