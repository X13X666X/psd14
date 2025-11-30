#include "pch.h"
#include "CppUnitTest.h"
#include "../psd14/FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest2
{
	TEST_CLASS(UnitTest2)
	{
	public:
		
        TEST_METHOD(TestFile1_Correct_YesYes)
        {
            int n = 4;
            int** g = new int* [n];
            for (int i = 0; i < n; i++) {
                g[i] = new int[n];
                for (int j = 0; j < n; j++) g[i][j] = 0;
            }

            g[0][1] = 1;
            g[1][2] = 1;
            g[2][3] = 1;
            g[0][2] = 1;
            g[1][3] = 1;
            g[0][3] = 1;

            Assert::IsTrue(checkAntisymmetric(g, n));
            Assert::IsTrue(checkTransitive(g, n));

            for (int i = 0; i < n; i++) delete[] g[i];
            delete[] g;
        }

        TEST_METHOD(TestFile2_NoNo)
        {
            int n = 3;
            int** g = new int* [n];
            for (int i = 0; i < n; i++) {
                g[i] = new int[n];
                for (int j = 0; j < n; j++) g[i][j] = 0;
            }

            g[0][1] = 1;
            g[1][0] = 1;
            g[0][2] = 1;

            Assert::IsFalse(checkAntisymmetric(g, n));
            Assert::IsFalse(checkTransitive(g, n));

            for (int i = 0; i < n; i++) delete[] g[i];
            delete[] g;
        }

        TEST_METHOD(TestFile3_YesNo)
        {
            int n = 3;
            int** g = new int* [n];
            for (int i = 0; i < n; i++) {
                g[i] = new int[n];
                for (int j = 0; j < n; j++) g[i][j] = 0;
            }

            g[0][1] = 1;
            g[1][2] = 1;

            Assert::IsTrue(checkAntisymmetric(g, n));
            Assert::IsFalse(checkTransitive(g, n));

            for (int i = 0; i < n; i++) delete[] g[i];
            delete[] g;
        }

        TEST_METHOD(TestFile4_NoYes)
        {
            int n = 2;
            int** g = new int* [n];
            for (int i = 0; i < n; i++) {
                g[i] = new int[n];
                for (int j = 0; j < n; j++) g[i][j] = 0;
            }

            g[0][1] = 1;
            g[1][0] = 1;
            g[0][0] = 1;
            g[1][1] = 1;

            Assert::IsFalse(checkAntisymmetric(g, n));
            Assert::IsTrue(checkTransitive(g, n));

            for (int i = 0; i < n; i++) delete[] g[i];
            delete[] g;
        }
    };
}
