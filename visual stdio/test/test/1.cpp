//#include <iostream>
//
//template<class T>
//class list
//{
//protected:
//    int length; int maxsize; T* arr;
//    void swap(T& a, T& b) { T temp = a; a = b; b = temp; }
//    list<T>& reserve(int need)
//    {
//        if (need < this->length) { /*std::cout << "申请内存失败\n" */ return *this; }
//        this->maxsize = need;
//        T* before = arr;
//        arr = new T[need];
//        for (int i = 0; i < this->length; i++)
//        {
//            arr[i] = before[i];
//        }
//        delete[] before;
//        before = nullptr;
//        return *this;
//    }
//
//public:
//    list(int m = 0, int l = 0)
//    {
//        maxsize = m; length = l; arr = new T[maxsize];
//    }
//    list(const list<T>& obj)
//    {
//        this->length = obj.length;  this->maxsize = obj.maxsize;
//        arr = new T[maxsize];
//        for (int i = 0; i < length; i++)
//        {
//            this->arr[i] = obj.arr[i];
//        }
//
//    }
//    ~list() { delete[] arr; arr = nullptr; }
//    bool isEmpty() { return length == 0; }
//    bool isFull() { return length == maxsize; }
//    list<T>& Insert(int i, const T& x)
//    {
//        if (isFull()) { /*std::cout << "空间不足，无法插入\n"; */ return *this; }
//        if (i<1 || i>length + 1) { /*std::cout << "输入不合法,请输入 1-" << length << " 的数字。\n";*/ return *this; }
//        for (int p = length - 1; p >= i - 1; p--)
//        {
//            arr[p + 1] = arr[p];
//        }
//        arr[i - 1] = x;
//        length++;
//        return *this;
//    }
//    list<T>& Remove(int i)
//    {
//        if (isEmpty()) { /*std::cout << "不能在空表中删除\n";*/ return *this; }
//        if (i<1 || i>length) { /*std::cout << "输入不合法,请输入 1-" << length << " 的数字。\n";*/ return *this; }
//        for (int p = i; p <= length - 1; p++)
//        {
//            arr[p - 1] = arr[p];
//        }
//        length--;
//        return *this;
//
//    }
//    list<T>& Reverse()
//    {
//        int p = 0;
//        int q = length - 1 - p;
//        while (p < q)
//        {
//
//            swap(arr[p], arr[q]);
//            p++;
//            q = length - 1 - p;
//        }
//        return (*this);
//    }
//    int search(const T& x)
//    {
//        for (int i = 0; i < length; i++)
//        {
//            if (arr[i] == x) { return i + 1; }
//        }
//        return 0;
//    }
//    list<T>& merge(const list<T>& object)
//    {
//        if ((this->maxsize) >= ((this->length) + object.length))
//        {
//            this->input(object.arr, object.length);
//            this->sort();
//            return *this;
//        }
//        else
//        {
//            this->reserve(this->maxsize + object.maxsize);
//            this->input(object.arr, object.length);
//            this->sort();
//            return *this;
//        }
//
//    }
//    list<T>& sort()
//    {
//        for (int i = 0; i < length - 1; i++)
//        {
//            for (int j = 0; j < length - 1 - i; j++)
//            {
//                if (arr[j] > arr[j + 1]) { swap(arr[j], arr[j + 1]); }
//            }
//        }
//        return *this;
//    }
//    list<T>& input(T* a, int n)
//    {
//        if ((maxsize - length) < n) {/* std::cout << "空间不足，无法输入\n";*/ return *this; }
//        for (int i = 0; i < n; i++)
//        {
//            arr[length + i] = a[i];
//        }
//        length += n;
//        return *this;
//    }
//    void output()
//    {
//        int i = 0;
//        for (i = 0; i < length; i++)
//        {
//
//            std::cout << arr[i] << " ";
//
//        }
//        std::cout << std::endl;
//
//    }
//    int getLength() { return length; }
//    int getMaxsize() { return maxsize; }
//    list<T>& operator=(const list<T>& obj)
//    {
//        if (this == &obj) { return *this; }
//        this->length = obj.length;  this->maxsize = obj.maxsize;
//        T* before = arr;
//        arr = new T[maxsize];
//        for (int i = 0; i < this->length; i++)
//        {
//            this->arr[i] = obj.arr[i];
//        }
//        delete[] before;
//        before = nullptr;
//        return *this;
//
//    }
//
//};
//
//
//int main()
//{
//    int n;
//
//    int insert_number; int insert_pos;
//    int remove_pos;
//    int search_number;
//    int m;
//
//    std::cin >> n;
//    int* arr_1 = new int[n];
//    for (int i = 0; i < n; ++i)
//    {
//        std::cin >> arr_1[i];
//    }
//    std::cin >> insert_number; std::cin >> insert_pos;
//    std::cin >> remove_pos;
//    std::cin >> search_number;
//    std::cin >> m;
//    int* arr_2 = new int[m];
//    for (int i = 0; i < m; ++i)
//    {
//        std::cin >> arr_2[i];
//    }
//
//    list<int> first(2 * n); first.input(arr_1, n);
//    first.Insert(insert_pos, insert_number); first.output();
//    first.Remove(remove_pos); first.output();
//    if (first.search(search_number) == 0) { std::cout << "Not found\n"; }
//    else { std::cout << first.search(search_number) << std::endl; }
//    first.Reverse(); first.output();
//    list<int> sceond(2 * m); sceond.input(arr_2, m);
//    first.merge(sceond); first.output();
//
//
//
//    delete[] arr_1;
//    delete[] arr_2;
//    arr_1 = nullptr; arr_2 = nullptr;
//
//}