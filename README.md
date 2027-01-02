# C++ STL 学习笔记

[12 月 28 日 · vector 与迭代器](#vector)　|　[12 月 29 日 · string 字符串](#string)　|　[12 月 30 日 · vector 大小与容量](#vector-capacity)

<a id="vector"></a>

## vector 与迭代器

**2026 年 12 月 28 日** · [查看练习源码](./main.cpp)

读懂这四组遍历，先问一个问题：**容器里的一个元素是什么？** 对有效迭代器 `it` 解引用，`*it` 就能访问它当前指向的那个元素。

| 练习 | 容器类型 | `*it` 访问的内容 | 怎么使用 |
| --- | --- | --- | --- |
| [test1](./main.cpp#L42) | `vector<int>` | 一个整数 | `cout << *it` |
| [test2](./main.cpp#L103) | `vector<person>` | 一个职工对象 | `(*it).mname` 或 `it->mname` |
| [test11](./main.cpp#L139) | `vector<person*>` | 一个指向职工的指针 | `(*it)->mname` |
| [test001](./main.cpp#L175) | `vector<vector<int>>` | 一个装整数的小容器 | `(*it).begin()` |

### 1. 容器、迭代器和算法如何配合

在 `for_each(v.begin(), v.end(), myprint)` 这行代码中，三者各自分工。

- **容器** `v` 负责存放数据。这里用的是顺序容器 `vector`，调用 `push_back(value)` 会把元素加到末尾。
- **迭代器** `v.begin()` 和 `v.end()` 标出要处理的范围。
- **算法** `for_each` 在这个范围内依次对每个元素调用一次 `myprint`。

顺序容器按位置组织元素，关联容器如 `map` 按键查找元素。算法是否改变数据取决于具体操作，这里的 `myprint` 只打印数据，`replace` 则会替换符合条件的值。

### 2. test1 · 用三种方式遍历整数

```cpp
vector<int> v;
v.push_back(10);
v.push_back(20);
v.push_back(30);
v.push_back(40);
```

```text
下标       0     1     2     3
元素     [10]  [20]  [30]  [40]    末尾之后
          ↑                         ↑
       v.begin()                 v.end()
```

`vector<int>::iterator` 是迭代器的类型，`pbegin` 和 `pend` 是变量名。遍历范围写作 `[begin, end)`，包含起点，不包含终点。空容器的 `begin()` 和 `end()` 相等，循环会直接跳过。

#### 方式一：while

```cpp
vector<int>::iterator pbegin = v.begin();
vector<int>::iterator pend = v.end();

while (pbegin != pend)
{
    cout << *pbegin << endl;  // 读取当前元素
    ++pbegin;                 // 移动到下一个位置
}
```

读完 40 后，`pbegin` 再前进一步就等于 `pend`。此时循环结束，不能再解引用。

#### 方式二：for

```cpp
for (vector<int>::iterator it = v.begin(); it != v.end(); ++it)
{
    cout << *it << endl;
}
```

循环开始、结束条件和移动操作都写在同一行。这里也可以用 `auto it = v.begin()` 让编译器推导迭代器类型。

#### 方式三：for_each

```cpp
// 在函数外定义
void myprint(int val)
{
    cout << val << endl;
}

// 在 test1() 里调用
for_each(v.begin(), v.end(), myprint);
```

第三个参数写 `myprint`，把函数交给算法。算法会依次执行 `myprint(10)`、`myprint(20)`、`myprint(30)` 和 `myprint(40)`。三种方法输出的顺序相同。

### 3. test2 和 test11 · 存对象与存指针的区别

[person 类](./main.cpp#L89) 有两个公开成员，姓名 `mname` 和年龄 `mage`。下面用同一个人对照两种写法。

```cpp
person p1("aaa", 10);

vector<person> people;
people.push_back(p1);       // 存入 p1 的副本

vector<person*> addresses;
addresses.push_back(&p1);   // 存入 p1 的地址

p1.mage = 20;
cout << people.begin()->mage << endl;        // 10
cout << (*addresses.begin())->mage << endl;  // 20
```

第一行输出读的是容器里的副本，第二行输出通过地址读的是原来的 `p1`。修改原对象时，之前放进 `people` 的副本不会跟着改变。

#### 为什么输出整个对象会报错？

用 `vector<person>` 时，`cout << *it` 会尝试输出整个 `person`。当前类没有定义对应的 `operator<<`，因此 VS Code 提示 `no operator "<<" matches these operands`。可以像下面这样明确指定要输出的成员。

```cpp
for (auto it = people.begin(); it != people.end(); ++it)
{
    cout << it->mname << " " << it->mage << endl;
}
```

#### 存指针时，`person* p = *it` 取到了什么？

在 `vector<person*>` 中，`*it` 已经是一个指针。把它赋给 `p`，就能看清楚每一步。

```cpp
for (auto it = addresses.begin(); it != addresses.end(); ++it)
{
    person* p = *it;  // 从容器中读出保存的地址
    cout << p->mname << " " << p->mage << endl;
}
```

`p->mname` 也可以直接写成 `(*it)->mname`。练习里的指针指向局部对象，访问时要确保对象还活着，不能对这些地址使用 `delete`。

### 4. test001 · 两层循环遍历嵌套容器

在 `main()` 中调用 `test001()` 即可运行这组练习。外层容器里有四个小容器。创建数据时，`i` 从 0 走到 3，分别往四个小容器里加入 `i + 1`、`i + 2`、`i + 3`、`i + 4`。

```cpp
for (vector<vector<int>>::iterator it = v.begin(); it != v.end(); ++it)
{
    for (vector<int>::iterator vit = (*it).begin(); vit != (*it).end(); ++vit)
    {
        cout << *vit << " ";
    }
    cout << endl;
}
```

读内层循环时，可以把 `*it` 单独取个名字，改写成下面的等价形式。

```cpp
for (auto it = v.begin(); it != v.end(); ++it)
{
    vector<int>& row = *it;  // 当前行，引用原来的小容器
    for (auto vit = row.begin(); vit != row.end(); ++vit)
    {
        cout << *vit << " ";
    }
    cout << endl;            // 一整行输出完才换行
}
```

第一次进入外层循环时，`row` 是第一行，`*vit` 依次得到 1、2、3、4。换行后，`++it` 选中第二行，内层循环重新从第二行的 `begin()` 开始。因此每一行都可以有自己的长度。

**实际输出**

```text
1 2 3 4
2 3 4 5
3 4 5 6
4 5 6 7
```

### 5. 复习与自测

要复跑其他练习，在 `main()` 里切换函数调用。`test1()` 和 `myprint()` 的定义目前在同一段块注释中，运行第一组练习前要先恢复这段定义。

- [ ] 在 `test2()` 中创建了 `p1` 到 `p6`，为什么只打印了五个人？检查实际调用了几次 `push_back`。
- [ ] 把 `test11()` 中的临时变量 `p` 去掉，直接用 `it` 输出姓名和年龄。
- [ ] 把 `test001()` 中的换行移进内层循环，先预测输出，再运行验证。

---

<a id="string"></a>

## string 字符串

**2026 年 12 月 29 日** · 构造、赋值、拼接、查找、替换、比较、访问、插入、删除和截取子串

今天最容易混淆的是**下标和数量**。下标从 0 开始，数量表示要处理多少个字符。看下面几行时，假设每次都从 `string s = "abcdefgh";` 开始。

| 操作 | 返回值或执行结果 | 原字符串是否改变 |
| --- | --- | --- |
| `s.find("bcd")` | 返回起始下标 `1` | 否 |
| `s.substr(1, 3)` | 返回新字符串 `"bcd"` | 否 |
| `s.erase(1, 3)` | `s` 变成 `"aefgh"` | 是 |
| `s.replace(1, 3, "11111")` | `s` 变成 `"a11111efgh"` | 是 |
| `s.insert(1, "X")` | `s` 变成 `"aXbcdefgh"` | 是 |

以下片段沿用练习中的 `using namespace std;`，需要头文件 `<string>` 和 `<iostream>`。各段可以单独放进函数里运行。

### 6. 构造和赋值有什么区别？

[构造练习 test5](./main.cpp#L246) · [赋值练习 test233](./main.cpp#L275)

`const char* str` 保存一个地址。用它构造 `string` 时，字符串对象会复制内容并管理自己的存储空间。

```cpp
const char* str = "hello world";
string s1;           // 默认构造，长度为 0
string s2(str);      // 从 C 风格字符串构造
string s3(s2);       // 拷贝构造，得到独立的字符串
string s4(10, 'a');  // aaaaaaaaaa

s3[0] = 'H';         // s3 变成 Hello world，s2 仍是 hello world
```

构造发生在对象创建时。对象已经存在，想换掉原来的内容，可以用 `=` 或 `assign()`。

```cpp
string s;
s = "hello world";
s = 'a';                    // 只剩 a
s.assign("hello c++", 5);   // 取前 5 个字符，得到 hello
s.assign(5, 'x');           // 重复 5 次，得到 xxxxx
```

### 7. 拼接时，append(str2, 4, 3) 为什么只加了两个字符？

[拼接练习 test0010](./main.cpp#L308)

`+=` 和 `append()` 都会保留原内容，在末尾追加新内容。例如 `str1 += ':';` 会在原字符串末尾加一个冒号。

```cpp
string str2 = "CS LOL";
string str3 = "I";
str3.append("love");           // Ilove
str3.append("game abcde", 4);  // Ilovegame
str3.append(str2, 4, 3);       // IlovegameOL
```

```text
下标    0   1   2   3   4   5
字符    C   S  空格 L   O   L
                        ↑
                     从这里开始
```

空格也占一个位置。从下标 4 开始，最多取 3 个字符，实际只剩 `OL`。要追加完整的 `LOL`，应改成 `str3.append(str2, 3, 3);`。

### 8. 查找时，为什么两次输出都是 2？

[查找练习 test0000](./main.cpp#L348)

```cpp
string s = "asdkjskdjf";
auto pos = s.find("dk");
if (pos != string::npos)
    cout << pos << endl;          // 2
cout << s.rfind("dk") << endl;    // 2
```

```text
下标    0 1 2 3 4 5 6 7 8 9
字符    a s d k j s k d j f
            └─┘     └─┘
             dk      kd
```

`find` 找第一次匹配，`rfind` 找最后一次匹配。两者都要求完整匹配 `"dk"`，都返回匹配起点的下标。原串只有一处 `dk`，所以两次结果都是 2。后面那组 `kd` 顺序相反，不能算匹配。

如果在末尾再加一组 `dk`，`find` 仍返回 2，`rfind` 就会返回 10。查找失败时返回 `string::npos`，用 `auto` 保存结果可以保留原本的类型。

### 9. 替换、插入和删除

**test9 · 替换**　可以把 `replace` 理解成先删掉一段，再在原位置插入新内容。

```cpp
string s = "abcdefgh";
s.replace(1, 3, "11111");  // a + 11111 + efgh
cout << s << endl;         // a11111efgh
```

这里的 3 只决定删掉原来的 `bcd`。新内容有 5 个字符，整个字符串就从 8 个字符变成了 10 个。

**teestt · 先插入再删除**　第二步要按第一步修改后的内容重新数下标。

```cpp
string str = "hello";
str.insert(1, "5455");  // h5455ello
str.erase(1, 3);        // h5ello
```

插入了 4 个字符，却只删掉了前 3 个 `545`，所以还剩一个 `5`。若要恢复 `hello`，第二步应写成 `str.erase(1, 4);`。

### 10. 比较字符串与访问单个字符

**test4 · 比较**　`compare()` 从左往右比较，遇到第一对不同的字符就能决定顺序。如果一方是另一方的完整前缀，较短的字符串排在前面。

```cpp
string s1 = "hello";
string s2 = "aello";
int ret = s1.compare(s2);  // 'h' 排在 'a' 后面，ret > 0
```

只判断返回值的正负和零即可。小于 0 表示 `s1 < s2`，等于 0 表示内容相同，大于 0 表示 `s1 > s2`。

**test232 · 读写字符**　`[]` 和 `at()` 都能读写有效位置上的字符。

```cpp
string str = "hello world";
str[0] = 'x';       // xello world
str.at(1) = 'x';    // xxllo world
cout << str << endl;
```

遍历时用 `i < str.size()`。当 `i >= str.size()` 时，`at(i)` 会抛出 `std::out_of_range` 异常。用 `[]` 访问字符时要自己确保下标有效。

### 11. teees · 用 find 和 substr 提取邮箱用户名

`substr(起始下标, 截取数量)` 返回一个新字符串，原串保持不变。比如 `"abcdefghigk"` 从下标 1 开始取 3 个字符，得到 `"bcd"`。

邮箱的用户名长度不固定，可以先找到 `@`，再确定截取范围。

```cpp
string email = "hello@sina.com";
auto pos = email.find('@');

if (pos != string::npos)
{
    string username = email.substr(0, pos);  // hello
    string domain = email.substr(pos + 1);   // sina.com
    cout << username << endl;
    cout << domain << endl;
}
```

```text
下标    0 1 2 3 4 5 6 7 8 9 10 11 12 13
字符    h e l l o @ s i n a  .  c  o  m
        └───────┘ ↑ └─────────────────┘
         用户名   5         域名
```

这里 `pos = 5`。因为从下标 0 开始截取，`@` 的下标恰好等于它前面的字符数量。取域名时，`pos + 1` 跳过 `@`，省略第二个参数就会一直取到末尾。

> **中文字符串注意事项**　上面的下标示例都使用英文。UTF-8 编码下，`std::string` 按字节计数，一个汉字通常占多个字节。直接按字节截取可能会把汉字切开。

### 12. 复习与自测

- [ ] 把 `"CS LOL"` 中的空格删掉，预测 `append(str2, 4, 3)` 会追加什么。
- [ ] 把 `"asdkjskdjf"` 里的第一组 `dk` 替换成 `123`，并处理找不到的情况。
- [ ] 不写死下标，从 `"hello@sina.com"` 中单独提取 `sina`。提示：找到 `@` 和后面的第一个 `.`，再算出它们之间的字符数量。

---

<a id="vector-capacity"></a>

## vector 的大小、容量与内存管理

**2026 年 12 月 30 日** · 这次练习从创建和修改 `vector<int>` 开始，最后用 10 万个整数观察扩容、收缩和预留空间。

| 想解决的问题 | 操作 | 本次练习 |
| --- | --- | --- |
| 创建容器或替换全部内容 | 构造、`=`、`assign` | [testtt](./main.cpp#L510) · [ttes](./main.cpp#L535) |
| 判断是否为空、调整元素数量 | `empty`、`size`、`capacity`、`resize` | [tttt](./main.cpp#L563) |
| 增加和删除元素 | `push_back`、`pop_back`、`insert`、`erase`、`clear` | [tessss](./main.cpp#L594) |
| 访问指定位置和首尾元素 | `[]`、`at`、`front`、`back` | [tttrs](./main.cpp#L632) |
| 交换内容和收缩空间 | `swap`、拷贝构造、析构 | [tttts](./main.cpp#L664) · [sb](./main.cpp#L688) |
| 在大量插入之前预留空间 | `reserve` | [teesese](./main.cpp#L713) |

### 13. 构造与赋值

构造用于创建新对象，赋值用于替换已有对象的内容。两个练习都先用 `push_back(i)` 把 0 到 9 依次放入 `v1`。

| 构造新容器 | 给已有容器赋值 | 得到的内容 |
| --- | --- | --- |
| `vector<int> v2(v1);` | `v2 = v1;` | `v1` 中所有整数的副本 |
| `vector<int> v3(v1.begin(), v1.end());` | `v3.assign(v1.begin(), v1.end());` | 指定范围内的整数，包含起点、不包含终点 |
| `vector<int> v4(10, 100);` | `v4.assign(10, 100);` | 10 个值为 100 的元素 |

### 14. resize(15, 10) 为什么只补了五个 10？

`size()` 是当前元素数，`capacity()` 是当前空间在重新分配前能容纳的元素数。只有 `size()` 为 0 时，`empty()` 才返回 `true`。

```cpp
vector<int> v1;
for (int i = 0; i < 10; ++i)
    v1.push_back(i);

v1.resize(15, 10);  // 目标是总共 15 个，已有 10 个，只补 5 个
v1.resize(5);       // 保留前 5 个，删除末尾 10 个
```

| 执行到哪一步 | 实际元素 | size | 本机实测 capacity |
| --- | --- | ---: | ---: |
| 插入 0 到 9 | `0 1 2 3 4 5 6 7 8 9` | 10 | 16 |
| `resize(15, 10)` | `0 1 2 3 4 5 6 7 8 9 10 10 10 10 10` | 15 | 16 |
| `resize(5)` | `0 1 2 3 4` | 5 | 16 |

如果从最初的 10 个整数直接执行 `resize(15)`，新增的 5 个整数会初始化为 0。若已经有 15 个元素，再执行 `resize(15)` 就不会改变内容。想把全部 15 个元素都设为 10，可以用 `assign(15, 10)`。

### 15. 插入、删除与清空

下面每一步都操作同一个 `v1`。读下一行时，要从上一行的结果接着算。

| 操作 | 操作后的元素 |
| --- | --- |
| 依次在末尾加入 10、20、30、40、50 | `10 20 30 40 50` |
| `v1.pop_back()` | `10 20 30 40` |
| `v1.insert(v1.end(), 1000)` | `10 20 30 40 1000` |
| `v1.insert(v1.begin(), 2, 1000)` | `1000 1000 10 20 30 40 1000` |
| `v1.erase(v1.begin())` | `1000 10 20 30 40 1000` |
| `v1.erase(v1.begin(), v1.end())` | 空 |
| 接着执行 `v1.clear()` | 仍为空 |

**为什么清空后屏幕上还有一行数字？** [printvector](./main.cpp#L500) 每次打印调用时的内容。清空后 `begin() == end()`，循环一次都不执行，只剩最后的换行。屏幕上的数字是上一次的输出。两种清空方式任选一种即可，清空后 `size()` 为 0，已分配的容量仍然保留。

### 16. 访问元素与交换容器

对存有 0 到 9 的 `v1`，`v1.front()` 得到 0，`v1.back()` 得到 9。调用这两个函数或 `pop_back()` 前要确保容器非空。按下标读取时，`v1.at(i)` 会检查范围，越界会抛出异常。使用 `v1[i]` 要自己确保 `i < v1.size()` 且下标非负。

`v1.swap(v2)` 交换两个容器的内容。练习中第二行的倒序来自循环 `for (int i = 10; i > 0; --i)`。如果初始值误写成 0，第一次判断就失败，`v2` 为空，交换后空的就变成了 `v1`。

| 时机 | v1 | v2 |
| --- | --- | --- |
| 交换前 | `0 1 2 3 4 5 6 7 8 9` | `10 9 8 7 6 5 4 3 2 1` |
| 交换后 | `10 9 8 7 6 5 4 3 2 1` | `0 1 2 3 4 5 6 7 8 9` |

### 17. 为什么 resize(3) 后还占着大块空间？

向空容器连续插入 10 万个整数后，执行 `v.resize(3)`。有效元素只剩 `0 1 2`，原来的存储空间仍然保留。下面是本机 MinGW 的实测结果。

| 操作 | size | capacity |
| --- | ---: | ---: |
| 插入 100000 个整数 | 100000 | 131072 |
| `v.resize(3)` | 3 | 131072 |
| `vector<int>(v).swap(v)` | 3 | 3 |

把最后一句拆成三步，就能看清大块空间由谁管理。

```cpp
{
    vector<int> temp(v);  // ① 复制 0、1、2，本次只分配了 3 个位置
    temp.swap(v);         // ② v 接管小空间，temp 接管大空间
}                         // ③ temp 离开作用域，析构时释放大空间
```

原来的一行写法使用临时对象，它在这条语句结束时析构。交换时 `v` 对象本身的地址不变，变的是它管理的底层存储。不同标准库的扩容策略可能不同，拷贝后的容量也不保证恰好等于元素数。

### 18. reserve(100000) 后，为什么 num 还是 1？

`reserve(100000)` 提前准备至少 10 万个位置。对刚创建的空容器，调用后 `size()` 仍为 0，所以要先用 `push_back` 插入数据，才能访问 `v[0]`。

```cpp
vector<int> v;
v.reserve(100000);
int num = 0;
int* p = nullptr;

for (int i = 0; i < 100000; ++i)
{
    v.push_back(i);
    if (p != &v[0])
    {
        p = &v[0];
        ++num;
    }
}
cout << num << endl;  // 1
```

1. 第一次插入后，`p` 还是空指针，`&v[0]` 已经是有效地址。两者不同，记录地址并把 `num` 加到 1。
2. 后面 99999 次插入都在预留容量内，首元素地址保持不变。
3. **第一次记下地址也会计数，所以输出 1。插入过程中实际增加容量的次数是 0。**

如果想直接统计扩容次数，可以在每次插入前后比较 `capacity()`，这样也避免了拿扩容前已失效的指针做比较。

```cpp
vector<int> v;
// v.reserve(100000);  // 取消注释后再运行一次
int changes = 0;
for (int i = 0; i < 100000; ++i)
{
    auto before = v.capacity();
    v.push_back(i);
    if (v.capacity() != before)
        ++changes;
}
cout << changes << endl;
```

| 本机实测 | 最终 size | 最终 capacity | 循环中容量增加次数 |
| --- | ---: | ---: | ---: |
| 从空容器逐个插入 | 100000 | 131072 | 18 |
| 先调用 `reserve(100000)` | 100000 | 100000 | 0 |

### 19. 复习与自测

- [ ] 对空容器执行 `reserve(10)` 后，能否直接给 `v[0]` 赋值？改成 `resize(10)` 呢？
- [ ] 先执行 `resize(5, 8)`，再执行 `resize(7, 2)`，写出最终的 7 个数。
- [ ] 在 `clear()` 前后各打印一次 `size()` 和 `capacity()`，再比较 `empty()` 的返回值。
