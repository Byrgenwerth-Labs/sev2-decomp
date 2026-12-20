#pragma once



































class Asura_PrimeSearch {
public:
    Asura_PrimeSearch(int);
    int GetNext();
    int GetNumElements() const;
    // match: 0x00CD44C0
    bool Done() const { return m_iSearches == *m_piCurrentPrime; }
    void Regenerate();
private:
    void Restart();
    int m_iSkip;
    int m_iCurrentPosition;
    int m_iMaxElements;
    const int *m_piCurrentPrime;
    int m_iSearches;
    static const int s_aiPrimeArray[];
};
