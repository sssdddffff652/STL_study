#include <iostream>
#include <string>
#include <fstream>
using namespace std;

#include <vector>
#include <algorithm>



#define MAX 1000

#ifdef _WIN32
#include <windows.h>
#endif



//容器
//序列式容器： 强调值的排序  序列式容器中的每个元素均有固定的位置
//关联式容器： 二叉树结构， 各元素之间没有严格的物理上的顺序关系


//算法
//质变算法： 运算过程中会更改区间内的元素的内容。例如拷贝， 替换， 删除等等
//非质变算法： 运算过程中不会更改区间内的元素内容， 例如 查找  计数 遍历  寻找极值等


//迭代器
//容器和算法之间的粘合剂

//常用的容器中迭代器种类为双向迭代器和随机访问迭代器


/* 
void myprint(int val)
{
    cout << val << endl;
}


void test1()
{
    //创建vector容器对象， 并且通过模板参数指定容器中存放的数据的类型
    vector <int> v;
    //向容器中存放数据
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    v.push_back(40);


    //每一个容器中都有自己的迭代器，迭代器是用来遍历容器中的元素
    //v.begin（）返回迭代器， 这个迭代器指向的是容器中第一个数据
    //v.end（） 返回迭代器， 这个迭代器指向的是容器元素的最后一个元素的下一个位置
    //vector <int> :: iterator 拿到vector 《int》 这个容器的迭代器类型

    vector <int> ::iterator pbegin = v.begin();

    vector <int> ::iterator pend = v.end();
    
    
    //第一种遍历
    while(pbegin != pend)
    {
        cout << *pbegin << endl;
        pbegin++;
    }
    cout << endl;



    //第二种遍历方式
    for(vector<int>::iterator it = v.begin(); it != v.end(); it++)
    {
        cout << *it << endl;
    }
    cout << endl;

    //第三种遍历方式
    for_each(v.begin(),v.end(),myprint);
}
                                                     //vector存放内置数据类型

 */

// vector存放自定义数据类型

class person
{
    public:
        person(string name, int age)
        {
            mname = name;
            mage = age;
        }
    public:
        string mname;
        int mage;
};


void test2()
{
    vector <person> v;

    //创建数据
    
    person p1("aa",10);
    person p2("aa",10);
    person p3("aa",10);
    person p4("aa",10);
    person p5("aa",10);
    person p6("aa",10);


    v.push_back(p1);
    v.push_back(p2);
    v.push_back(p3);
    v.push_back(p4);
    v.push_back(p5);

    vector <person> ::iterator pbegin = v.begin();

    vector <person> ::iterator pend = v.end();

    while(pbegin != pend)
    {
        cout << "姓名：" << (*pbegin).mname;
        cout << "年龄：" << (*pbegin).mage;

        pbegin++;
    }
    cout << endl;

}


void test11()
{
    vector <person*> v;

    //创建数据
    person p1("aaa", 10);
    person p2("bbb", 20);
    person p3("ccc", 30);
    person p4("ddd", 40);
    person p5("eee", 50);
    
    v.push_back(&p1);
    v.push_back(&p2);
    v.push_back(&p3);
    v.push_back(&p4);
    v.push_back(&p5);
  
    for(vector<person*> :: iterator it = v.begin(); it != v.end(); it++)
    {
        person * p = (*it);
        cout << "name: " << p->mname << "age:" << p->mage << endl;
    }



}

                                 //vector存放自定义数据类型


//vector 容器嵌套容器

//目标： 容器中嵌套容器，我们将所有数据进行遍历输出


//容器嵌套容器
void test001()
{
    vector< vector <int> > v;

    vector<int> v1;
    vector<int> v2;
    vector<int> v3;
    vector<int> v4;

    for (int i = 0; i < 4; i++)
    {
        v1.push_back(i + 1);
        v2.push_back(i + 2);
        v3.push_back(i + 3);
        v4.push_back(i + 4);
    }

    //将容器元素插入到vector v中

    v.push_back(v1);
    v.push_back(v2);
    v.push_back(v3);
    v.push_back(v4);


    for(vector<vector <int>>::iterator it = v.begin(); it != v.end(); it++)
    {
        for (vector<int>::iterator vit = (*it).begin(); vit != (*it).end(); vit++) 
        {
            cout << *vit << " ";
        }
        cout << endl;
    }
}





 int main()
{ 
    #ifdef _WIN32
    // 让 Windows 控制台按 UTF-8 输出，否则中文乱码（控制台默认编码是 GBK/936）
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    #endif


    //test1();


    //test2();
    //test11();
    test001();


    system("pause");


    return 0;



} 


