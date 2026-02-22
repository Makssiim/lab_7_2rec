#include "pch.h"
#include "CppUnitTest.h"

#include "../lab_7_2rec/lab_7_2rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestRecursive
{
    TEST_CLASS(UnitTestRecursive)
    {
    public:

        TEST_METHOD(TestProcessRecursive)
        {
            const int n = 3;

            int** a = new int* [n];
            for (int i = 0; i < n; i++)
                a[i] = new int[n];

            a[0][0] = 5; a[0][1] = 8; a[0][2] = 1;
            a[1][0] = 7; a[1][1] = 4; a[1][2] = 9;
            a[2][0] = 2; a[2][1] = 6; a[2][2] = 3;

            int sum = 0;


            ProcessRecursive(a, n, sum);

            Assert::AreEqual(14, sum);

            Assert::AreEqual(9, a[0][0]);
            Assert::AreEqual(5, a[1][2]);

       
            for (int i = 0; i < n; i++)
                delete[] a[i];
            delete[] a;
        }
    };
}