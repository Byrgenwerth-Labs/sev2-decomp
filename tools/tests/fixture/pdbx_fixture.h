/* The pdbx fixture's header (pdbx_fixture.cpp includes it at its end), for `pdbx.exe header`: a class with inline
 * functions (bodies in the class and an inline definition after it) and a nested enum, a class template and a
 * function template, each instantiated twice. The blank lines leave room for the draft's annotations. */






class Counter {
public:
    Counter() : m_iCount(0) {}



    int Get() const { return m_iCount; }
    void Add(int iStep);
    enum Limits { LIMIT_MAX = 100 };

private:
    int m_iCount;
};












inline void Counter::Add(int iStep)
{
    int iNext = m_iCount + iStep;
    m_iCount = iNext;
}














template <class T> struct Box {
    T m_x;
    T Value() const { return m_x; }
};








template <class T> T Twice(T x)
{
    return x + x;
}
