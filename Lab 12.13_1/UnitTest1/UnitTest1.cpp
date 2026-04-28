#include "pch.h"
#include "CppUnitTest.h"
#include <string>

// Макрос, щоб main в основному коді не заважав тесту
#define main main_trie 
#include "D:\education\Lab 12.13_1\Lab 12.13_1.cpp" 
#undef main

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTests
{
    TEST_CLASS(TrieTests)
    {
    public:
        TEST_METHOD(TestInsertAndSearch)
        {
            TrieNode* root = new TrieNode();
            Product p = { "bread", "ATB", "kg", 20.0, 1 };

            insert(root, p);
            Product* found = search(root, "bread");

            Assert::IsNotNull((void*)found);
            if (found) {
                Assert::AreEqual(string("ATB"), found->store);
                Assert::AreEqual(20.0, found->price);
            }
        }
    };
}