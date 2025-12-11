#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <io.h>
#include <fcntl.h>
using namespace std;

// --- Структури ---
struct Product {
    wstring type;       // "комп'ютери" або "ПЗ"
    double price;
    int deliveryTime;  // термін постачання в днях
};

struct Company {
    wstring name;
    wstring region;
    Product product;
};

// --- Функції для роботи з файлом ---
bool writeArrayToFile(const wstring& filename, const vector<Company>& companies) {
    ofstream fout(string(filename.begin(), filename.end()), ios::binary);
    if (!fout) return false;
    size_t size = companies.size();
    fout.write((char*)&size, sizeof(size));
    for (const auto& c : companies) {
        size_t len;

        len = c.name.size();
        fout.write((char*)&len, sizeof(len));
        fout.write(string(c.name.begin(), c.name.end()).c_str(), len);

        len = c.region.size();
        fout.write((char*)&len, sizeof(len));
        fout.write(string(c.region.begin(), c.region.end()).c_str(), len);

        len = c.product.type.size();
        fout.write((char*)&len, sizeof(len));
        fout.write(string(c.product.type.begin(), c.product.type.end()).c_str(), len);

        fout.write((char*)&c.product.price, sizeof(c.product.price));
        fout.write((char*)&c.product.deliveryTime, sizeof(c.product.deliveryTime));
    }
    return true;
}

bool readArrayFromFile(const wstring& filename, vector<Company>& companies) {
    ifstream fin(string(filename.begin(), filename.end()), ios::binary);
    if (!fin) return false;
    companies.clear();
    size_t size;
    fin.read((char*)&size, sizeof(size));
    for (size_t i = 0; i < size; ++i) {
        Company c;
        size_t len;
        char* buffer;

        fin.read((char*)&len, sizeof(len));
        buffer = new char[len + 1];
        fin.read(buffer, len);
        buffer[len] = '\0';
        c.name = wstring(buffer, buffer + len);
        delete[] buffer;

        fin.read((char*)&len, sizeof(len));
        buffer = new char[len + 1];
        fin.read(buffer, len);
        buffer[len] = '\0';
        c.region = wstring(buffer, buffer + len);
        delete[] buffer;

        fin.read((char*)&len, sizeof(len));
        buffer = new char[len + 1];
        fin.read(buffer, len);
        buffer[len] = '\0';
        c.product.type = wstring(buffer, buffer + len);
        delete[] buffer;

        fin.read((char*)&c.product.price, sizeof(c.product.price));
        fin.read((char*)&c.product.deliveryTime, sizeof(c.product.deliveryTime));

        companies.push_back(c);
    }
    return true;
}

// --- Дії з файлом ---
bool appendToFile(const wstring& filename, const Company& c) {
    vector<Company> companies;
    readArrayFromFile(filename, companies);
    companies.push_back(c);
    return writeArrayToFile(filename, companies);
}

bool replaceInFile(const wstring& filename, size_t index, const Company& c) {
    vector<Company> companies;
    readArrayFromFile(filename, companies);
    if (index >= companies.size()) return false;
    companies[index] = c;
    return writeArrayToFile(filename, companies);
}

bool deleteFromFile(const wstring& filename, size_t index) {
    vector<Company> companies;
    readArrayFromFile(filename, companies);
    if (index >= companies.size()) return false;
    companies.erase(companies.begin() + index);
    return writeArrayToFile(filename, companies);
}

// --- Запити ---
vector<Product> listComputersByCompanyRegion(const wstring& filename, const wstring& companyName, const wstring& region) {
    vector<Company> companies;
    readArrayFromFile(filename, companies);
    vector<Product> result;
    for (const auto& c : companies) {
        if (c.name == companyName && c.region == region && c.product.type == L"computers") {
            result.push_back(c.product);
        }
    }
    return result;
}

double softwareSalesInPeriod(const wstring& filename, int minTime, int maxTime) {
    vector<Company> companies;
    readArrayFromFile(filename, companies);
    double total = 0;
    for (const auto& c : companies) {
        if (c.product.type == L"iOS" && c.product.deliveryTime >= minTime && c.product.deliveryTime <= maxTime) {
            total += c.product.price;
        }
    }
    return total;
}

vector<wstring> mostProfitableCompanies(const wstring& filename) {
    vector<Company> companies;
    readArrayFromFile(filename, companies);
    vector<wstring> result;
    double maxRevenue = 0;

    vector<pair<wstring, double>> revenues;
    for (const auto& c : companies) {
        bool found = false;
        for (auto& p : revenues) {
            if (p.first == c.name) {
                p.second += c.product.price;
                found = true;
                break;
            }
        }
        if (!found) revenues.push_back({ c.name, c.product.price });
    }

    for (const auto& p : revenues) {
        if (p.second > maxRevenue) maxRevenue = p.second;
    }
    for (const auto& p : revenues) {
        if (p.second == maxRevenue) result.push_back(p.first);
    }
    return result;
}

// --- Меню ---
void menu() {
    wstring filename;
    wcout << L"Enter file name: ";
    getline(wcin, filename);

    int choice;
    do {
        wcout << L"\nMenu:\n";
        wcout << L"1. Write new array to file\n";
        wcout << L"2. Read array from file\n";
        wcout << L"3. Append record to file\n";
        wcout << L"4. Replace record in file\n";
        wcout << L"5. Delete record from file\n";
        wcout << L"6. List computers by company and region\n";
        wcout << L"7. Total software sales in period\n";
        wcout << L"8. Most profitable companies\n";
        wcout << L"0. Exit\n";
        wcout << L"Choice: ";
        wcin >> choice;
        if (wcin.fail()) {
            wcin.clear();
            wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            wcout << L"Invalid input!\n";
            continue;
        }
        wcin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1: {
            int n;
            wcout << L"Enter number of records: ";
            wcin >> n;
            wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            vector<Company> companies(n);
            for (int i = 0; i < n; i++) {
                wcout << L"Company name: "; getline(wcin, companies[i].name);
                wcout << L"Region: "; getline(wcin, companies[i].region);
                wcout << L"Product type (computers/iOS): "; getline(wcin, companies[i].product.type);
                wcout << L"Price: "; wcin >> companies[i].product.price;
                wcout << L"Delivery time: "; wcin >> companies[i].product.deliveryTime;
                wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            writeArrayToFile(filename, companies);
            break;
        }
        case 2: {
            vector<Company> companies;
            if (readArrayFromFile(filename, companies)) {
                for (size_t i = 0; i < companies.size(); i++) {
                    wcout << i << L": " << companies[i].name << L", " << companies[i].region
                        << L", " << companies[i].product.type << L", " << companies[i].product.price
                        << L", " << companies[i].product.deliveryTime << endl;
                }
            }
            else wcout << L"File not found.\n";
            break;
        }
        case 3: {
            Company c;
            wcout << L"Company name: "; getline(wcin, c.name);
            wcout << L"Region: "; getline(wcin, c.region);
            wcout << L"Product type: "; getline(wcin, c.product.type);
            wcout << L"Price: "; wcin >> c.product.price;
            wcout << L"Delivery time: "; wcin >> c.product.deliveryTime;
            wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            appendToFile(filename, c);
            break;
        }
        case 4: {
            size_t index;
            wcout << L"Record index to replace: "; wcin >> index;
            wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            Company c;
            wcout << L"Company name: "; getline(wcin, c.name);
            wcout << L"Region: "; getline(wcin, c.region);
            wcout << L"Product type: "; getline(wcin, c.product.type);
            wcout << L"Price: "; wcin >> c.product.price;
            wcout << L"Delivery time: "; wcin >> c.product.deliveryTime;
            wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!replaceInFile(filename, index, c)) wcout << L"Invalid index.\n";
            break;
        }
        case 5: {
            size_t index;
            wcout << L"Record index to delete: "; wcin >> index;
            wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!deleteFromFile(filename, index)) wcout << L"Invalid index.\n";
            break;
        }
        case 6: {
            wstring name, region;
            wcout << L"Company name: "; getline(wcin, name);
            wcout << L"Region: "; getline(wcin, region);
            auto list = listComputersByCompanyRegion(filename, name, region);
            for (auto& p : list) {
                wcout << p.type << L", " << p.price << L", " << p.deliveryTime << endl;
            }
            break;
        }
        case 7: {
            int minT, maxT;
            wcout << L"Enter min and max delivery time: ";
            wcin >> minT >> maxT;
            wcin.ignore(numeric_limits<streamsize>::max(), '\n');
            double total = softwareSalesInPeriod(filename, minT, maxT);
            wcout << L"Total sales: " << total << endl;
            break;
        }
        case 8: {
            auto companies = mostProfitableCompanies(filename);
            wcout << L"Most profitable companies:\n";
            for (auto& name : companies) wcout << name << endl;
            break;
        }
        }
    } while (choice != 0);
}

int main() {
    menu();
    return 0;
}