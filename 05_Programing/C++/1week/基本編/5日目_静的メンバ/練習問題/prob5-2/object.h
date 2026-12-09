#ifndef __OBJECT_H_
#define __OBJECT_H_

class Object
{
private:
    static int m_objectNum;

public:
    Object();

    ~Object();

    static int getObjectNum();
};

#endif // __OBJECT_H_