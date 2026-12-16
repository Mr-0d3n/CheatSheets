#ifndef _NUMBER_H_
#define _NUNBER_H_

class Number
{
private:
    // メンバ変数
    int a;
    int b;

public:
    // 2つの数値を設定
    void setNumbers(int n1, int n2);
    // 2つの数の和を取得
    int getAdd();
    Number();
    ~Number();
};
#endif // _NUMBER_H_