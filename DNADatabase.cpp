//
//  DNADatabase.cpp
//  DNADatabase
//

#include "DNADatabase.h"
#include <iostream>

namespace cs32
{

DNADatabase::DNADatabase()
{
    
}

// TODO
bool DNADatabase::findSequence( std::string sequence ) const
{
    bool result = this->mTrie.contains(sequence);
    return( result );
}

// TODO
bool DNADatabase::addSequence( std::string sequence )
{
    bool result = false;
    if (isValid(sequence) && !findSequence(sequence)) {
        result = true;
        this->mTrie.insert(sequence);
    }
    return( result );
}

// TODO
bool DNADatabase::isValid( std::string sequence ) const
{
    bool result = true;
    char c = sequence.at(0);
    for (int i = 0; i < sequence.length(); i++) {
        c = sequence.at(i);
        switch (c) {
            case 'A':
                break;
            case 'G':
                break;
            case 'T':
                break;
            case 'C':
                break;
            default:
                result = false;
        }
    }
    return( result );
}

// TODO
int  DNADatabase::size() const
{
    int result = this->mTrie.size();
    return( result );
}

// TODO
int  DNADatabase::height() const
{
    int result = this->mTrie.height();
    return( result );
}

// TODO
int  DNADatabase::countAllGs() const
{
    int total = 0;
    for (int i = height(); i > 0; i--) {
        std::string gSequence = "";
        
        //create the Sequence of G to look for knowing that the length of the G sequence will be <= the height of the tree
        for (int j = i; j > 0; j--) {
            gSequence += "G";
        }
        if (findSequence(gSequence)) {
            total += 1;
        }
    }
    return total;
}

}
