#include "pch.h"
#include "CppUnitTest.h"
#include <cmath>
#include "C:\Users\242909073091-30\source\repos\Project1\Project1\FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(MortgageCalculatorTests)
    {
    public:

        // =============== ÏÎÇÈÒÈÂÍÛÅ ÒÅÑÒÛ ===============

        TEST_METHOD(MortgagePayment_WithZeroRate_ReturnsCorrectValue)
        {
            double result = MyStruct::mortgagePayment(1200000, 0.0, 10);
            double expected = 1200000.0 / (10 * 12);
            Assert::AreEqual(expected, result, 0.01);
        }

        TEST_METHOD(MortgagePayment_SmallLoan_ReturnsCorrectValue)
        {
            double result = MyStruct::mortgagePayment(600000, 8.5, 5);
            Assert::IsTrue(result > 0);
            Assert::IsTrue(result < 15000);
        }

        TEST_METHOD(PricePerSquareMeter_NormalValues_ReturnsCorrectValue)
        {
            double result = MyStruct::pricePerSquareMetr(3000000, 50);
            Assert::AreEqual(60000.0, result, 0.01);
        }

        // =============== ÍÅÃÀÒÈÂÍÛÅ ÒÅÑÒÛ ===============

        TEST_METHOD(MortgagePayment_NegativeLoan_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::mortgagePayment(-1000000, 10.0, 10);
                });
        }

        TEST_METHOD(MortgagePayment_ZeroLoan_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::mortgagePayment(0, 10.0, 10);
                });
        }

        TEST_METHOD(MortgagePayment_NegativeRate_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::mortgagePayment(1000000, -5.0, 10);
                });
        }

        TEST_METHOD(MortgagePayment_ZeroYears_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::mortgagePayment(1000000, 10.0, 0);
                });
        }

        TEST_METHOD(MortgagePayment_NegativeYears_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::mortgagePayment(1000000, 10.0, -5);
                });
        }

        TEST_METHOD(PricePerSquareMeter_ZeroArea_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::pricePerSquareMetr(3000000, 0);
                });
        }

        TEST_METHOD(PricePerSquareMeter_NegativeArea_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::pricePerSquareMetr(3000000, -50);
                });
        }

        TEST_METHOD(PricePerSquareMeter_NegativePrice_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::pricePerSquareMetr(-3000000, 50);
                });
        }

        TEST_METHOD(PricePerSquareMeter_ZeroPrice_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                MyStruct::pricePerSquareMetr(0, 50);
                });
        }
    };
}
