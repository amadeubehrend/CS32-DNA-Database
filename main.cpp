//
//  main.cpp
//  DNADatabase
//

#include <iostream>
#include <cassert>
#include "Trie.h"
#include "DNADatabase.h"

int main()
{
    using namespace cs32;
    using namespace std;

    // Create test nodes
    TrieNode *nodeA = new TrieNode();
    TrieNode *nodeB = new TrieNode();
    TrieNode *nodeC = new TrieNode();
    TrieNode *nodeD = new TrieNode();
    TrieNode *nodeE = new TrieNode();
    TrieNode *nodeF = new TrieNode();
    TrieNode *nodeG = new TrieNode();
    // Set node structure
    nodeA->setMapNode('b', nodeB);
    nodeB->setEndOfWord();
    nodeB->setMapNode('c', nodeC);
    nodeC->setEndOfWord();
    nodeB->setMapNode('d', nodeD);
    nodeB->setMapNode('e', nodeE);
    nodeE->setEndOfWord();
    nodeD->setMapNode('f', nodeF);
    nodeD->setMapNode('g', nodeG);
    nodeF->setEndOfWord();
    nodeG->setEndOfWord();

    assert(nodeA->howManyWords() == 5);
    assert(nodeB->howManyWords() == 5);
    assert(nodeC->howManyWords() == 1);
    assert(nodeD->howManyWords() == 2);
    assert(nodeE->howManyWords() == 1);
    assert(nodeF->howManyWords() == 1);
    assert(nodeG->howManyWords() == 1);

    assert(nodeA->howManyNonWords() == 2);
    assert(nodeB->howManyNonWords() == 1);
    assert(nodeC->howManyNonWords() == 0);
    assert(nodeD->howManyNonWords() == 1);
    assert(nodeE->howManyNonWords() == 0);
    assert(nodeF->howManyNonWords() == 0);
    assert(nodeG->howManyNonWords() == 0);

    assert(nodeA->size() == 7);
    assert(nodeB->size() == 6);
    assert(nodeC->size() == 1);
    assert(nodeD->size() == 3);
    assert(nodeE->size() == 1);
    assert(nodeF->size() == 1);
    assert(nodeG->size() == 1);

    assert(nodeA->height() == 3);
    assert(nodeB->height() == 2);
    assert(nodeC->height() == 0);
    assert(nodeD->height() == 1);
    assert(nodeE->height() == 0);
    assert(nodeF->height() == 0);
    assert(nodeG->height() == 0);
    
    delete nodeA;

    // Tests for TrieNodes
    TrieNode *node = new TrieNode();
    TrieNode *node2 = new TrieNode();
    assert(node->size() == 1);
    assert(node->height() == 0);
    assert(node->howManyWords() == 0);
    assert(node->howManyNonWords() == 1);
    assert(!node->isEndOfWord());
    assert(!node->dataExists('c'));
    node->setMapNode('c', node2);
    node2->setEndOfWord();
    assert(node2->isEndOfWord());
    assert(node->size() == 2);
    assert(node->height() == 1);
    assert(node->howManyWords() == 1);
    assert(node->howManyNonWords() == 1);
    assert(node->dataExists('c'));
    assert(!node2->dataExists('c'));
    std::map<char, TrieNode *>::const_iterator iter = node->find('c');
    assert(iter->first == 'c');
    
    delete node;

    // Tests for Tries
    Trie trie1;
    trie1.insert("howard");
    trie1.insert("cat");
    trie1.insert("can");
    trie1.insert("cart");
    trie1.insert("cans");
    assert(trie1.howManyWords() == 5);
    assert(trie1.howManyNonWords() == 9);
    assert(trie1.size() == 14);
    assert(trie1.height() == 6);
    assert(trie1.contains("howard"));
    assert(trie1.contains("cat"));
    assert(trie1.contains("can"));
    assert(trie1.contains("cart"));
    assert(trie1.contains("cans"));
    assert(!trie1.contains("ca"));
    assert(!trie1.contains("how"));
    assert(trie1.prefixExists("ca"));
    assert(trie1.prefixExists("how"));
    assert(!trie1.prefixExists("test"));
    assert(!trie1.contains("cartesian"));

//    delete nodeA;
//    delete nodeB;
//    delete nodeC;
//    delete nodeD;
//    delete nodeE;
//    delete nodeF;
//    delete nodeG;

    Trie trie2;
    assert(!trie2.contains("howard"));
    assert(trie2.howManyWords() == 0);
    assert(trie2.howManyNonWords() == 1);
    assert(trie2.size() == 1);
    assert(trie2.height() == 0);
    trie2.insert("howard");
    assert(trie2.howManyWords() == 1);
    assert(trie2.howManyNonWords() == 6);
    assert(trie2.size() == 7);
    assert(trie2.height() == 6);
    assert(trie2.contains("howard"));
    assert(!trie2.contains("pixie"));
    assert(!trie2.contains("how"));
    trie2.insert("how");
    assert(trie2.howManyWords() == 2);
    assert(trie2.howManyNonWords() == 5);
    assert(trie2.size() == 7);
    assert(trie2.height() == 6);
    trie2.insert("howard");
    assert(trie2.howManyWords() == 2);
    assert(trie2.howManyNonWords() == 5);
    assert(trie2.size() == 7);
    assert(trie2.height() == 6);

    Trie trie3;
    trie3.insert("cat");

    Trie t;
    assert(t.size() == 1);
    assert(t.howManyWords() == 0); // words + nonwords should always equal size!
    assert(t.howManyNonWords() == 1);
    assert(t.height() == 0); // the empty trie has the root as a leaf node. no steps to reach the farthest away leaf node
    assert(!t.contains(""));
    assert(!t.prefixExists(""));

    // Tests for DNADatabase
    DNADatabase database1;
    assert(database1.countAllGs() == 0);
    assert(database1.size() == 1);
    assert(database1.height() == 0);
    assert(database1.isValid("AGCT"));
    assert(!database1.isValid("agct"));
    assert(!database1.isValid("AGrCT"));
    assert(!database1.findSequence("howard"));
    assert(!database1.findSequence("AGCT"));
    assert(database1.addSequence("AGCT"));
    assert(database1.size() == 5);
    assert(database1.height() == 4);
    assert(!database1.addSequence("howard"));
    assert(!database1.addSequence("AGCT"));
    assert(database1.findSequence("AGCT"));
    assert(database1.size() == 5);
    assert(database1.countAllGs() == 0);
    assert(database1.height() == 4);
    assert(database1.countAllGs() == 0);
    assert(database1.addSequence("G"));
    assert(database1.countAllGs() == 1);
    assert(database1.addSequence("GG"));
    assert(database1.countAllGs() == 2);

    cerr << "Run successful!" << endl;

    Trie trie;
    DNADatabase database;
    bool endProgram = false;

    cout.setf(ios::boolalpha);
    string command, data;
    const string prompt = "(T)rie (D)NADatabase (Q)uit: ";
    const string trieprompt = "(C)ontains howMany(W)ords howMany(N)onWords (S)ize (H)eight (T)oString: ";
    const string databaseprompt = "(C)ountAllGs (A)ddSequence (F)indSequence (I)sValid (S)ize (H)eight: ";

    do
    {
        cout << prompt;
        cin >> command;
        switch (command.at(0))
        {
        case 'Q':
        case 'q':
            endProgram = true;
            break;
        case 'T':
        case 't':
            cout << trieprompt;
            cin >> command;
            switch (command.at(0))
            {
            case 'C':
            case 'c':
                cout << "provide some data: ";
                cin >> data;
                cout << trie.contains(data) << endl;
                break;
            case 'W':
            case 'w':
                cout << trie.howManyWords() << endl;
                break;
            case 'N':
            case 'n':
                cout << trie.howManyNonWords() << endl;
                break;
            case 'S':
            case 's':
                cout << trie.size() << endl;
                break;
            case 'H':
            case 'h':
                cout << trie.height() << endl;
                break;
            case 'T':
            case 't':
                cout << trie.to_string() << endl;
                break;
            }
            break;
        case 'D':
        case 'd':
            cout << databaseprompt;
            cin >> command;
            switch (command.at(0))
            {
            case 'C':
            case 'c':
                cout << database.countAllGs() << endl;
                break;
            case 'A':
            case 'a':
                cout << "provide some data: ";
                cin >> data;
                cout << database.addSequence(data) << endl;
                break;
            case 'F':
            case 'f':
                cout << "provide some data: ";
                cin >> data;
                cout << database.findSequence(data) << endl;
                break;
            case 'S':
            case 's':
                cout << database.size() << endl;
                break;
            case 'H':
            case 'h':
                cout << database.height() << endl;
                break;
            case 'I':
            case 'i':
                cout << "provide some data: ";
                cin >> data;
                cout << database.isValid(data) << endl;
                break;
            }
            break;
        }
    } while (!endProgram);

    return (0);
}
