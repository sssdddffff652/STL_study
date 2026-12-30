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
//容器嵌套容器












///3.1 string容器




//string 和char*的区别
//char*是一个指针 
//string是一个类  类内封装了char*  管理这个字符串，是一个char*型的容器


//特点：
//1 string类内部封装了很多成员方法
//例如  find copy delete replace insert



//3.1.2 string 构造函数

//string();                      //创建一个空的字符串 例如: string str;
//string(const char* s);         //使用字符串s初始化
//string(const string& str);     //使用一个string对象初始化另一个string对象
//string(int n, char c);         //使用n个字符c初始化

// string构造
void test5()
{
    string s1;   //创建空字符串， 调用无参构造函数
    cout << "str1= " << s1 << endl;

    const char* str = "hello world";
    string s2(str);  //把c_string 转换成了string

    cout << "str = " << s2 << endl;

    string s3 (s2);  //调用拷贝构造函数
    cout << "str3= " << s3 << endl;

    string s4(10, 'a');
    cout << "str4= " << s4 << endl;
}
                                               //string构造函数


//string 赋值操作

//string& operator=(const char* s); //char*类型字符串 赋值给当前的字符串
//string& operator=(const string &s); //把字符串s赋给当前的字符串
//string& operator=(char c); //字符赋值给当前的字符串
//string& assign(const char *s); //把字符串s赋给当前的字符串
//string& assign(const char *s, int n); //把字符串s的前n个字符赋给当前的字符串
//string& assign(const string &s); //把字符串s赋给当前字符串
//string& assign(int n, char c); //用n个字符c赋给当前字符串

void test233()
{
    string str1;
    str1 = "hello world";
    cout << "str1= " << str1 << endl;

    string str2;
    str2 = str1;
    cout << "str2= " << str2 << endl;

    string str3;
    str3 = 'a';
    cout << "str3= " << str3 << endl;
    
    string str4;
    str4.assign("hello c++");
    cout << "str4= " << str4 << endl;

    string str5;
    str5.assign("hello c++",5);
    cout << "str5 = " << str5 << endl;

    string str6;
    str6.assign(str5);
    cout << "str6 = " << str6 << endl;

    string str7;
    str7.assign(5, 'x');
    cout << "str7 = " << str7 << endl;
}

//字符串拼接

void test0010()
{
    string str1 = "我";
    str1 += "爱玩游戏";
    cout << "str1= " << str1 << endl;
    
    str1 += ':';
    cout << "str1 = " << str1 << endl;


    string str2 = "CS LOL";
    str1 += str2;

    cout << "str1=" << str1 << endl;

    string str3 = "I";
    str3.append("love");
    str3.append("game abcde", 4);
    str3.append(str2, 4, 3);

    cout << "str3 = " << str3 << endl;

}

//string 查找和替换
/* 
int find(const string& str, int pos = 0) const; //查找str第一次出现位置,从pos开始查找
int find(const char* s, int pos = 0) const; //查找s第一次出现位置,从pos开始查找
int find(const char* s, int pos, int n) const; //从pos位置查找s的前n个字符第一次位置
int find(const char c, int pos = 0) const; //查找字符c第一次出现位置
int rfind(const string& str, int pos = npos) const; //查找str最后一次位置,从pos开始查找
int rfind(const char* s, int pos = npos) const; //查找s最后一次出现位置,从pos开始查找
int rfind(const char* s, int pos, int n) const; //从pos查找s的前n个字符最后一次位置
int rfind(const char c, int pos = 0) const; //查找字符c最后一次出现位置
string& replace(int pos, int n, const string& str); //替换从pos开始n个字符为字符串str
string& replace(int pos, int n,const char* s); //替换从pos开始的n个字符为字符串s
 */

//查找和替换

void test0000()
{
    //查找
    string str1 = "asdkjskdjf";
    int pos = str1.find("dk");
    if(pos == -1)
    {
        cout <<" 找不到 " << endl;
    }
    else
    {
        cout << "pos = " << pos << endl;
    }

    pos = str1.rfind("dk");

    cout << "pos = " << pos << endl;
}


void test9()
{
    //替换
    string str1 = "abcdefgh";
    str1.replace(1,3,"11111");

    cout << "str1= " << str1 << endl;
}

//find 是从左往右  rfind是从右往左

//找到了就返回第一个字符的位置  找不到就返回-1




//string字符串比较

//比较是按字符串的ascii码比较的
//  == 就返回 0
//  .> 返回 1
//  <  返回 -1


void test4()
{
    string s1 = "hello";
    string s2 = "aello";

    int ret = s1.compare(s2);

    if(ret == 0)
    {
        cout << "s1 = s2" << endl;
    }
    else if(ret > 0)
    {
        cout << "s1 > s2" << endl;
    }
    else
    {
        cout << "s1 < s2" << endl;
    }
}





//string 字符存取

void test232()
{
    string str = "hello world";
    for(int i = 0; i < str.size(); i++)
    {
        cout << str[i] << " ";
    }

    cout << endl;

    for (int i = 0; i < str.size(); i++)
    {
        cout << str.at(i) << " ";
    }

    cout << endl;


    //字符修改

    str[0] = 'x';
    str.at(1) = 'x';
    cout << str << endl;
    
}

//字符串中单个字符存取的方式只有两种  利用[] 或 at


//string 插入和删除


//字符串插入和删除

void teestt()
{
    string str = "hello";
    str.insert(1 , "5455");
    cout << str << endl;

    str.erase(1,3);  //从1号位置开始删除三个字符

    cout << str << endl;
}

//插入和删除的起始下标都是从0开始的



//string子串

//从字符串中获取想要的子串

void teees()
{
    string str = "abcdefghigk";
    string substr = str.substr(1,3);
    cout << "substr = " << substr << endl;
    
    string email = "hello@sina.com";
    int pos = email.find("@");
    string  username = email.substr(0,pos);
    cout << "username:" << username << endl;
}



//vector 基本概念

//vector 数据结构和数组非常相似， 也称为单端数组

//vector 与普通数组的区别：
// 不同之处在于数组是静态空间， 而vector 可以动态扩展

//动态扩展：
// 并不是在原空间之后续接新空间，而是找更大的内存空间， 然后将原数据拷贝新空间， 释放原空间



//vector 构造函数

void printvector(vector<int>& v)
{
    for(vector<int>::iterator it = v.begin(); it != v.end(); it++)
    {
        cout << *it << " ";
    }
    cout << endl;
}


void testtt()
{
    vector<int> v1;  //无参构造
    for(int i = 0; i < 10; i++)
    {
        v1.push_back(i);
    }
    printvector(v1);

    vector<int> v2(v1.begin(), v1.end());
    printvector(v2);

    vector<int> v3(10,100);
    printvector(v3);

    vector<int> v4(v3);
    printvector(v4);
}



//vector 赋值操作



void ttes()
{
    vector<int> v1; //无参构造
    for (int i = 0; i < 10; i++)
    {
        v1.push_back(i);
    }
    printvector(v1);

    vector<int> v2;
    v2 = v1;
    printvector(v2);

    vector<int> v3;
    v3.assign(v1.begin(),v1.end());
    printvector(v3);

    vector<int>v4;
    v4.assign(10, 100);
    printvector(v4);
}



//vector 容量和大小
//对vector容器的容量和大小操作


void tttt()
{
    vector<int> v1;
    for (int i = 0; i < 10; i++)
    {
        v1.push_back(i);
    }
    printvector(v1);

    if(v1.empty())
    {
        cout << "v1为空" << endl;
    }
    else
    {
        cout << "v1不为空" << endl;
        cout << "v1的容量为:" << v1.capacity() << endl;
        cout << "v1的大小为:" << v1.size() << endl;
    }

    v1.resize(15,10);
    printvector(v1);

    v1.resize(5);
    printvector(v1);
}



//vector 插入和删除

void tessss()
{
    vector <int> v1;
    //尾插
    v1.push_back(10);
    v1.push_back(20);
    v1.push_back(30);
    v1.push_back(40);
    v1.push_back(50);
    printvector(v1);
    
    //尾删
    v1.pop_back();
    printvector(v1);

    //插入
    v1.insert(v1.end(),1000);
    printvector(v1);

    v1.insert(v1.begin(),2,1000);
    printvector(v1);


    //删除
    v1.erase(v1.begin());
    printvector(v1);

    //清空
    v1.erase(v1.begin(), v1.end());
    v1.clear();
    printvector(v1);

}



//vector 数据存取

void tttrs()
{
    vector <int> v1;
    for(int i = 0; i < 10; i++)
    {
        v1.push_back(i);
    } 
    for (int i = 0; i < v1.size(); i++)
    {
        cout << v1[i] << " ";
    }
    cout << endl;

    for (int i = 0; i < v1.size(); i++)
    {
        cout << v1.at(i) << " ";
    }

    cout << endl;


    cout << "v1的第一个元素为: " << v1.front() << endl;
    cout << "v1的最后一个元素为:" << v1.back() << endl;
    
}

//除了用迭代器获取vector容器中的元素，【】和at 也可以获得
//front返回容器种的第一个元素
//back返回容器中的最后一个元素



void tttts()
{ 
    vector<int> v1;
    for (int i = 0; i < 10; i++)
    {
        v1.push_back(i);
    }
    printvector(v1);

    vector<int> v2;
    for(int i = 10; i > 0; i--)
    {
        v2.push_back(i);
    }
    printvector(v2);

    //互换容器
    cout << "互换后" << endl;
    v1.swap(v2);
    printvector(v1);
    printvector(v2);
    
}

void sb()
{
    vector <int> v;
    for(int i = 0; i < 100000; i++)
    {
        v.push_back(i);
    }

    cout << "v的容量为:" << v.capacity() << endl;
    cout << "v的大小:" << v.size() << endl;

    v.resize(3);
    cout << "v的容量为:" << v.capacity() << endl;
    cout << "v的大小:" << v.size() << endl;

    vector <int> (v).swap(v); //匿名对象
    cout << "v的容量为：" << v.capacity() << endl;
    cout << "v的大小为：" << v.size() << endl;

}

///vector 预留空间
//减少vector在动态扩展容量时的扩展次数


void teesese()
{
    vector <int> v;
    v.reserve(100000);

    int num = 0;
    int *p = NULL;
    for(int i = 0; i < 100000; i++)
    {
        v.push_back(i);
        if(p != &v[0])
        {
            p = &v[0];
            num++;
        }
    }

    cout << "num: " << num << endl;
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
    //test001();

    //test5();
    //test233();

    //test0010();

    //test0000();
    //test9();



    //test4();


    //test232();

    //teestt();
    //teees();

    //testtt();
    //ttes();
    //tttt();
    //tessss();

    //tttrs();
    //tttts();
    //sb();


    teesese();


    system("pause");


    return 0;



} 


