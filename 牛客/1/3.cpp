//#include <iostream>
//#include <iomanip>
//
//class StuNode
//{
//public:
//    int ID; std::string name; float grade1; float grade2; float grade3;
//    float even_grade;
//    StuNode() { ID = 0; name = "NULL"; grade1 = 0; grade2 = 0; grade3 = 0; even_grade = 0; }
//    StuNode(int a, std::string b, float c, float d, float e) :ID(a), name(b), grade1(c), grade2(d), grade3(e)
//    {
//        even_grade = (grade1 + grade2 + grade3) / 3;
//    }
//    StuNode& Stu_Input()
//    {
//        std::cin >> ID; std::cin >> name; std::cin >> grade1; std::cin >> grade2; std::cin >> grade3;
//        even_grade = (grade1 + grade2 + grade3) / 3;
//        return *this;
//    }
//    bool operator<(const StuNode& obj)
//    {
//        return this->even_grade < obj.even_grade;
//    }
//    friend std::ostream& operator<<(std::ostream& os, const StuNode& obj);
//
//};
//
//std::ostream& operator<<(std::ostream& os,const StuNode& obj)
//{
//    os << obj.ID << " " <<obj.name<<" " << std::fixed << std::setprecision(2)<< obj.grade1 << " " << obj.grade2 << " " << obj.grade3 << " " << obj.even_grade;
//    return os;
//}
//
//
//template<class T>
//class ListNode
//{
//public:
//    ListNode<T>* llink;
//    ListNode<T>* rlink;
//    T data;
//    ListNode() { llink = nullptr; rlink = nullptr; }
//    ListNode(const T& x) { data = x; llink = nullptr; rlink = nullptr; }
//    void output_node() 
//    {
//        std::cout << data; 
//    }
//};
//template<class T>
//class List
//{
//private:
//
//    ListNode<T>* head;
//    int size;
//    void swap(T& a, T& b) { T temp = a; a = b; b = temp; }
//public:
//
//    List() { head = new ListNode<T>(); size = 0; }
//    List(const List<T>& obj)
//    {
//        this->head = new ListNode<T>(obj.head->data);
//        this->size = 0;
//        ListNode<T>* tail = this->head;
//        ListNode<T>* q = obj.head->rlink;
//        while (q != obj.head)
//        {
//            ListNode<T>* newnode = new ListNode<T>(q->data);
//            newnode->llink = tail; newnode->rlink = head;//改newnode的l，r
//            tail->rlink = newnode; head->llink = newnode;
//            size++; tail = tail->rlink; q = q->rlink;
//        }
//
//    }
//    ~List()
//    {
//        while (size != 0)
//        {
//            Remove(1);
//        }
//        delete head;
//
//    }
//    ListNode<T>* Locate(int i);
//    int getSize() const { return size; }
//    List<T>& input(T* array, int n);
//    void output();
//    bool isEmpty() const { return size == 0; }
//
//    List<T>& Insert(int pos, const T& x);
//    List<T>& Reverse();
//    List<T>& Remove(int pos, T& x);
//    List<T>& Remove(int pos);
//    List<T>& append(const List<T>& obj);
//    List<T>& sort();
//
//    int Search(const T& x);
//};
//
//
//
//
//
//template<class T>
//List<T>& List<T>::input(T* array, int n)
//{
//    ListNode<T>* tail = head->llink;
//    if (isEmpty()) { tail = head; }
//    else { tail = head->llink; }
//
//    for (int i = 0; i < n; i++)
//    {
//        ListNode<T>* newnode = new ListNode<T>(array[i]);
//        newnode->llink = tail; newnode->rlink = head;//改newnode的l，r
//        tail->rlink = newnode; head->llink = newnode;
//        size++; tail = tail->rlink;
//    }
//    return *this;
//}
//
//
//template<class T>
//void List<T>::output()
//{
//    if (isEmpty()) { /*std::cout<<"biao wei kong,wu fa shu chu\n";*/ return; }
//    ListNode<T>* p = head->rlink;
//    int count = 1;
//    while (p != head)
//    {
//        p->output_node();
//        std::cout << " " << count;;
//        std::cout << std::endl;
//        p = p->rlink;
//        count++;
//    }
//
//}
//
//template<class T>
//ListNode<T>* List<T>::Locate(int i)
//{
//    if (i < 1) { /*std::cout << "bu he fa,wu fa ding wei\n"; */ return nullptr; }
//    if (i > size) { /*std::cout << "bu gou,wu fa ding wei\n";*/ return nullptr; }
//    ListNode<T>* p = head->rlink;
//    int count = 1;
//    while (p->rlink != head && count != i)
//    {
//        p = p->rlink;
//        count++;
//    }
//    if (count == i) { return p; }
//    return nullptr;
//
//}
//
//template<class T>
//List<T>& List<T>::Insert(int pos, const T& x)
//{
//    if (pos < 1) { /*std::cout << "shu ru bu he fa,wu fa cha ru\n";*/ return *this; }
//    if (pos > size + 1) { /*std::cout << "kong jian bu gou,wu fa cha ru\n";*/ return *this; }
//    if (pos == size + 1)
//    {
//        ListNode<T>* p = Locate(pos - 1);
//        ListNode<T>* newnode = new ListNode<T>(x);
//        newnode->llink = p; newnode->rlink = p->rlink; p->rlink->llink = newnode; p->rlink = newnode;
//        size++;
//        return *this;
//    }
//    ListNode<T>* p = Locate(pos);
//    ListNode<T>* newnode = new ListNode<T>(x);
//    newnode->rlink = p; newnode->llink = p->llink; p->llink->rlink = newnode; p->llink = newnode;
//    size++;
//    return *this;
//}
//
//template<class T>
//List<T>& List<T>::Reverse()
//{
//    if (head->llink == nullptr || head->rlink == nullptr) { /*std::cout << "kong biao bu neng ni zhi\n";*/ return *this; }
//
//    ListNode<T>* p = head;
//
//    while (true)
//    {
//        ListNode<T>* temp = p->llink;
//        p->llink = p->rlink;
//        p->rlink = temp;
//        p = p->llink;
//        if (p == head) { break; }
//    }
//    return *this;
//}
//
//template<class T>
//List<T>& List<T>::Remove(int pos, T& x)
//{
//    if (isEmpty()) { /*std::cout << "kong biao,wu fa shan chu\n";*/ return *this; }
//    if (pos < 1) { /*std::cout << "shu ru bu he fa,wu fa shan chu\n";*/ return *this; }
//    if (pos > size) { /*std::cout << "shu ru tai da le,wu fa shan chu\n";*/ return *this; }
//    ListNode<T>* p = Locate(pos);
//    x = p->data;
//    p->rlink->llink = p->llink;
//    p->llink->rlink = p->rlink;
//    delete p; p = nullptr;
//    size--;
//    return *this;
//}
//
//template<class T>
//List<T>& List<T>::Remove(int pos)
//{
//    if (isEmpty()) { /*std::cout << "kong biao,wu fa shan chu\n";*/ return *this; }
//    if (pos < 1) { /*std::cout << "shu ru bu he fa,wu fa shan chu\n"; */ return *this; }
//    if (pos > size) { /*std::cout << "shu ru tai da le,wu fa shan chu\n"*/; return *this; }
//
//    ListNode<T>* p = Locate(pos);
//    p->rlink->llink = p->llink;
//    p->llink->rlink = p->rlink;
//    delete p; p = nullptr;
//    size--;
//    if (size == 0) { head->llink = nullptr; head->rlink = nullptr; }
//    return *this;
//}
//
//template<class T>
//List<T>& List<T>::append(const List<T>& obj)
//{
//    if (obj.isEmpty()) { return *this; }
//
//    //this->size += obj.size;
//    //ListNode<T>* p = obj.head;
//    //ListNode<T>* q = this->head;
//    //p->rlink->llink = q->llink;
//    //p->llink->rlink = q;
//    //q->llink->rlink = p->rlink;
//    //q->llink = p->llink;
//    //delete p; p = nullptr;
//    //return *this;
//
//
//    ListNode<T>* tail = head->llink;
//    if (isEmpty()) { tail = head; }
//    else { tail = head->llink; }
//
//    ListNode<T>* q = obj.head->rlink;
//    while (q != obj.head)
//    {
//        ListNode<T>* newnode = new ListNode<T>(q->data);
//        newnode->llink = tail; newnode->rlink = head;//改newnode的l，r
//        tail->rlink = newnode; head->llink = newnode;
//        size++; tail = tail->rlink; q = q->rlink;
//    }
//    return *this;
//}
//
//template<class T>
//int List<T>::Search(const T& x)
//{
//    if (isEmpty()) { /*std::cout << "biao wei kong,wu fa cha zhao\n";*/ return 0; }
//    ListNode<T>* p = head->rlink;
//    int count = 1;
//    while (p != head)
//    {
//        if (p->data == x) { return count; }
//        p = p->rlink;
//        count++;
//    }
//    return 0;
//}
//template<class T>
//List<T>& List<T>::sort()
//{
//    ListNode<T>* p = head->rlink;
//    for (int i = 0; i < size - 1; i++)
//    {
//        p = head->rlink;
//        for (int j = 0; j < size - 1 - i; j++)
//        {
//            if ((p->data) < (p->rlink->data)) { swap(p->data, p->rlink->data); }
//            p = p->rlink;
//        }
//    }
//    return *this;
//}
//
//
//
//
////int main()
////{
////    List<int> A;
////    int arr_1[4] = {3,20,13,87};
////    int arr_2[4] = { 193,131,234,644 };
////    A.input(arr_1,4);
////    List<int> B(A);
////    B.output();
////}
//
//int main()
//{
//    int n; std::cin >> n;
//    StuNode* Stu_arr = new StuNode[n];
//
//    for (int i = 0; i < n; i++)
//    {
//        Stu_arr[i].Stu_Input();
//    }
//    List<StuNode> Stu_list;
//    Stu_list.input(Stu_arr, n);
//    Stu_list.sort();
//    Stu_list.output();
//}