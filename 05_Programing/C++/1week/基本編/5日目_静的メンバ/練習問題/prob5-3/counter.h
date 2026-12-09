#ifndef __COUNTER_H_
#define __COUNTER_H_

class Counter
{
private:
    int m_count;
    static int m_totalCount;

public:
    Counter();
    // ~Counter();
    void reset();
    void count();
    int getCount();
    static int getTotalCount();
};
#endif // __COUNTER_H_