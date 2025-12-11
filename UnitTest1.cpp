#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.5.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestWriteReadArray)
        {
            // Підготовка даних
            vector<Company> companies;
            Company c1{ L"TestCompany1", L"USA", { L"computers", 1000.0, 5 } };
            Company c2{ L"TestCompany2", L"UK", { L"iOS", 500.0, 3 } };
            companies.push_back(c1);
            companies.push_back(c2);

            wstring filename = L"test.dat";

            // Тест запису
            bool writeResult = writeArrayToFile(filename, companies);
            Assert::IsTrue(writeResult, L"Write to file failed");

            // Тест зчитування
            vector<Company> readCompanies;
            bool readResult = readArrayFromFile(filename, readCompanies);
            Assert::IsTrue(readResult, L"Read from file failed");

            // Перевірка кількості елементів
            Assert::AreEqual(companies.size(), readCompanies.size(), L"Array size mismatch");

            // Перевірка даних першого запису
            Assert::AreEqual(companies[0].name, readCompanies[0].name, L"Company name mismatch");
            Assert::AreEqual(companies[0].region, readCompanies[0].region, L"Region mismatch");
            Assert::AreEqual(companies[0].product.type, readCompanies[0].product.type, L"Product type mismatch");
            Assert::AreEqual(companies[0].product.price, readCompanies[0].product.price, 0.001, L"Price mismatch");
            Assert::AreEqual(companies[0].product.deliveryTime, readCompanies[0].product.deliveryTime, L"Delivery time mismatch");
        }

        TEST_METHOD(TestAppendReplaceDelete)
        {
            wstring filename = L"test.dat";

            Company cNew{ L"NewCompany", L"Canada", { L"computers", 1200.0, 7 } };

            // Тест додавання
            bool appendResult = appendToFile(filename, cNew);
            Assert::IsTrue(appendResult, L"Append failed");

            vector<Company> companies;
            readArrayFromFile(filename, companies);
            Assert::AreEqual(cNew.name, companies.back().name, L"Append: name mismatch");

            // Тест заміни
            Company cReplace{ L"ReplacedCompany", L"Canada", { L"iOS", 600.0, 4 } };
            bool replaceResult = replaceInFile(filename, 0, cReplace);
            Assert::IsTrue(replaceResult, L"Replace failed");

            readArrayFromFile(filename, companies);
            Assert::AreEqual(cReplace.name, companies[0].name, L"Replace: name mismatch");

            // Тест видалення
            size_t oldSize = companies.size();
            bool deleteResult = deleteFromFile(filename, 0);
            Assert::IsTrue(deleteResult, L"Delete failed");

            readArrayFromFile(filename, companies);
            Assert::AreEqual(oldSize - 1, companies.size(), L"Delete: size mismatch");
        }

        TEST_METHOD(TestQueries)
        {
            wstring filename = L"test.dat";
            vector<Company> companies;
            companies.push_back({ L"CompA", L"USA", { L"computers", 1000.0, 5 } });
            companies.push_back({ L"CompA", L"USA", { L"iOS", 500.0, 3 } });
            companies.push_back({ L"CompB", L"UK", { L"computers", 800.0, 2 } });

            writeArrayToFile(filename, companies);

            // Список комп'ютерів
            auto list = listComputersByCompanyRegion(filename, L"CompA", L"USA");
            Assert::AreEqual((size_t)1, list.size(), L"List computers size mismatch");

            // Продаж ПЗ
            double total = softwareSalesInPeriod(filename, 1, 5);
            Assert::AreEqual(500.0, total, 0.001, L"Software sales mismatch");

            // Найбільш рентабельні компанії
            auto topCompanies = mostProfitableCompanies(filename);
            Assert::AreEqual((size_t)1, topCompanies.size(), L"Most profitable companies size mismatch");
            Assert::AreEqual(L"CompA", topCompanies[0].c_str(), L"Most profitable company name mismatch");
        }
    };
}