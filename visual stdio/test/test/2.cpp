//#include <iostream>
//template<class T>
//class ListNode
//{
//public:
//    ListNode<T>* llink;
//    ListNode<T>* rlink;
//    T data;
//    ListNode() { llink = nullptr; rlink = nullptr; }
//    ListNode(const T& x) { data = x; llink = nullptr; rlink = nullptr; }
//    void output_node() { std::cout << data; }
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
//        ListNode<T>* q  = obj.head->rlink;
//        while(q!=obj.head)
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
//        while (size!=0)
//        {
//            Remove(1);
//        }
//        delete head;
//
//    }
//    ListNode<T>* Locate(int i);
//    int getSize() const{ return size; }
//    List<T>& input(T* array, int n);
//    void output();
//    bool isEmpty() const{ return size == 0; }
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
//    if (isEmpty()) { tail = head; } else { tail = head->llink; }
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
//    if(isEmpty()) { /*std::cout<<"biao wei kong,wu fa shu chu\n";*/ return; }
//    ListNode<T>* p = head->rlink;
//    while (p != head)
//    {
//        p->output_node();
//        std::cout << " ";
//        p = p->rlink;
//    }
//    std::cout << std::endl;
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
//    if (pos > size+1) { /*std::cout << "kong jian bu gou,wu fa cha ru\n";*/ return *this; }
//    if (pos == size + 1) 
//    {
//        ListNode<T>* p = Locate(pos-1);
//        ListNode<T>* newnode = new ListNode<T>(x);
//        newnode->llink = p; newnode->rlink = p->rlink; p->rlink->llink = newnode; p->rlink = newnode;
//        size++;
//        return *this;
//    }
//    ListNode<T>* p=Locate(pos);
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
//    if (obj.isEmpty()) {  return *this; }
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
//    for (int i = 0;i < size - 1; i++)
//    {
//        p = head->rlink;
//        for (int j = 0; j < size - 1 - i; j++)
//        {
//            if ((p->data) > (p->rlink->data)) { swap(p->data, p->rlink->data); }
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
//    int* arr_1 = new int[n]; for (int i = 0; i < n; i++) { std::cin >> arr_1[i]; }
//    int insert_number; int insert_pos; std::cin >> insert_number; std::cin >> insert_pos;
//    int remove_pos; std::cin >> remove_pos;
//    int search_number; std::cin >> search_number;
//    int m; std::cin >> m;
//    int* arr_2 = new int[m]; for (int i = 0; i < m; i++) { std::cin >> arr_2[i]; }
//
//    List<int> first; first.input(arr_1, n); List<int> second; second.input(arr_2, m);
//
//    first.Insert(insert_pos, insert_number); first.output();
//    first.Remove(remove_pos); first.output();
//    if (first.Search(search_number) == 0) { std::cout << "Not found\n"; }else { std::cout << first.Search(search_number) << std::endl; }
//    first.Reverse(); first.output();
//    second.append(first); second.sort(); second.output();
//}