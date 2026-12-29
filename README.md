# C++ STL 学习笔记 · vector 与迭代器

**2026 年 12 月 28 日** · [查看练习源码](./main.cpp)

读懂这四组遍历，先问一个问题：**容器里的一个元素是什么？** 对有效迭代器 `it` 解引用，`*it` 就能访问它当前指向的那个元素。

| 练习 | 容器类型 | `*it` 访问的内容 | 怎么使用 |
| --- | --- | --- | --- |
| [test1](./main.cpp#L42) | `vector<int>` | 一个整数 | `cout << *it` |
| [test2](./main.cpp#L103) | `vector<person>` | 一个职工对象 | `(*it).mname` 或 `it->mname` |
| [test11](./main.cpp#L139) | `vector<person*>` | 一个指向职工的指针 | `(*it)->mname` |
| [test001](./main.cpp#L175) | `vector<vector<int>>` | 一个装整数的小容器 | `(*it).begin()` |

## 1. 容器、迭代器和算法如何配合

在 `for_each(v.begin(), v.end(), myprint)` 这行代码中，三者各自分工。

- **容器** `v` 负责存放数据。这里用的是顺序容器 `vector`，调用 `push_back(value)` 会把元素加到末尾。
- **迭代器** `v.begin()` 和 `v.end()` 标出要处理的范围。
- **算法** `for_each` 在这个范围内依次对每个元素调用一次 `myprint`。

顺序容器按位置组织元素，关联容器如 `map` 按键查找元素。算法是否改变数据取决于具体操作，这里的 `myprint` 只打印数据，`replace` 则会替换符合条件的值。

## 2. test1 · 用三种方式遍历整数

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

### 方式一：while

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

### 方式二：for

```cpp
for (vector<int>::iterator it = v.begin(); it != v.end(); ++it)
{
    cout << *it << endl;
}
```

循环开始、结束条件和移动操作都写在同一行。这里也可以用 `auto it = v.begin()` 让编译器推导迭代器类型。

### 方式三：for_each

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

## 3. test2 和 test11 · 存对象与存指针的区别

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

### 为什么输出整个对象会报错？

用 `vector<person>` 时，`cout << *it` 会尝试输出整个 `person`。当前类没有定义对应的 `operator<<`，因此 VS Code 提示 `no operator "<<" matches these operands`。可以像下面这样明确指定要输出的成员。

```cpp
for (auto it = people.begin(); it != people.end(); ++it)
{
    cout << it->mname << " " << it->mage << endl;
}
```

### 存指针时，`person* p = *it` 取到了什么？

在 `vector<person*>` 中，`*it` 已经是一个指针。把它赋给 `p`，就能看清楚每一步。

```cpp
for (auto it = addresses.begin(); it != addresses.end(); ++it)
{
    person* p = *it;  // 从容器中读出保存的地址
    cout << p->mname << " " << p->mage << endl;
}
```

`p->mname` 也可以直接写成 `(*it)->mname`。练习里的指针指向局部对象，访问时要确保对象还活着，不能对这些地址使用 `delete`。

## 4. test001 · 两层循环遍历嵌套容器

当前 [main()](./main.cpp#L214) 调用的是 `test001()`。外层容器里有四个小容器。创建数据时，`i` 从 0 走到 3，分别往四个小容器里加入 `i + 1`、`i + 2`、`i + 3`、`i + 4`。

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

## 5. 复习与自测

要复跑其他练习，在 `main()` 里切换函数调用。`test1()` 和 `myprint()` 的定义目前在同一段块注释中，运行第一组练习前要先恢复这段定义。

- [ ] 在 `test2()` 中创建了 `p1` 到 `p6`，为什么只打印了五个人？检查实际调用了几次 `push_back`。
- [ ] 把 `test11()` 中的临时变量 `p` 去掉，直接用 `it` 输出姓名和年龄。
- [ ] 把 `test001()` 中的换行移进内层循环，先预测输出，再运行验证。
