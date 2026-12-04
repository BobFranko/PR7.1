#include "pch.h"
#include "CppUnitTest.h"
#include "..\PR7.1\PR7.1.cpp"   

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab71
{
    TEST_CLASS(UnitTestLab71)
    {
    public:

        TEST_METHOD(TestCalc)
        {
            const int rowCount = 3, colCount = 3;
            const int src[] = { 11, 26, 28,
                                52, 13, 39,
                                40, 67, 12 };
            const int expected[] = { 0, 26,  0,
                                     52,  0,  0,
                                      0,  0,  0 };

            int** m = new int* [rowCount];
            for (int i = 0; i < rowCount; i++)
            {
                m[i] = new int[colCount];
                for (int j = 0; j < colCount; j++)
                    m[i][j] = src[i * colCount + j];
            }

            int S = -1, k = -1;
            Calc(m, rowCount, colCount, S, k);

            Assert::AreEqual(210, S);   
            Assert::AreEqual(7, k);
            for (int i = 0; i < rowCount; i++)
                for (int j = 0; j < colCount; j++)
                    Assert::AreEqual(expected[i * colCount + j], m[i][j]);

            for (int i = 0; i < rowCount; i++)
                delete[] m[i];
            delete[] m;
        }
    };
}
