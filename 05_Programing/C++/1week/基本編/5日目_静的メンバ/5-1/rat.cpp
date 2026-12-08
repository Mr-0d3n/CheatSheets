#include "rat.h"
#include <iostream>

using namespace std;

// コンストラクタ
CRat::CRat() : m_id(0) // m_idを0で初期化
{
    m_id = m_count;
    m_count--; //  ネズミの数を一つ減らす
}

// デストラクタ
CRat::~CRat()
{
    cout << "ネズミ:" << m_id << "消去" << endl;
}

void CRat::showNum()
{
    cout << "現在のネズミの数は、" << m_count << " 匹です。" << endl;
}
//   ネズミが鳴く
void CRat::squeak()
{
    cout << m_id << ":" << "チューチュー" << endl;
}