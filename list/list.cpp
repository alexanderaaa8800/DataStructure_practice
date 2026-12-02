#include <iostream>
#include <string>
template <class T>
class ListNode
{
    public:
    T data;
    ListNode<T> *link;

    ListNode(ListNode<T> *ptr=nullptr){link=ptr;}

    ListNode(const T & item,ListNode<T> *ptr=nullptr)
    {data = item; link = ptr; }
};
template<class T>
class List
{
    protected:
    ListNode<T> *head;
    ListNode<T> *tail;
    int size;
    public:
    List(){head = new ListNode<T>; tail = head; size = 0;}
    List(const T &x){head = new ListNode<T>; head->link = new ListNode<T>(x);tail=head->link;size = 1;}
    List(const List<T> &L) 
    {   
        head = new ListNode<T>(L.head->data); tail = head; size = 0;
        ListNode<T> *p = head;
        ListNode<T> *q = L.head->link;
        while(q!=nullptr)
        {
            // int count=1;
            // std::cout<<count<<std::endl;
            // ListNode<T> *newnode = new ListNode<T>(q->data);
            // p->link = newnode;
            // std::cout<<"a";
            // p = p->link;
            // q = q->link;
            tail_insert(q->data);
            q = q->link;
        }
    }
    ~List()
    {MakeEmpty(); delete head; head = nullptr; tail = nullptr;}
    void MakeEmpty()
    {   
        ListNode<T> *p = head->link;
        while(head->link!=nullptr)
        {   
            p = head->link;
            head->link = p->link;
            delete p;
        }
        tail = head;
        size = 0;
        p = nullptr;
    };
    int Length()const
    {   ListNode<T> *p =head->link;
        int num=0;
        while(p!=nullptr)
        {   
            p=p->link;
            num++;
        }
        return num;
    };
    ListNode<T>* getHead()const{return head;}
    ListNode<T>* getTail()const{return tail;}
    int getSize()const{return size;}
    ListNode<T>* Search(const T &x)
    {   ListNode<T> *p = head->link;
        while(p!=nullptr)
        {
            if(p->data==x){return p;}
            p=p->link;
        }
        return nullptr;
    }
    ListNode<T>* Locate(int i)
    {   
        if(i<0||i>size) {return nullptr;}
        int count = 1;
        ListNode<T>* p = head->link;
        while(p!=nullptr)
        {
            if(count == i){return p;}
            p=p->link;
            count++;
        }
        return nullptr;
    }
    bool getData(int i,T &x)const
    {   
        if(i<0||i>size){return false;}
        int count = 1;
        ListNode<T> *p = head->link;
        while(p!=nullptr)
        {
            if(count == i){x = p->data; return true;}
            p=p->link;
            count++;
        }
        return false;
    }
    void setData(int i,const T &x)
    {
        if(i<0||i>size){return;}
        int count = 1;
        ListNode<T> *p = head->link;
        while(p!=nullptr)
        {
            if(count == i){p->data = x; return;}
            p=p->link;
            count++;
        }
        return;
    }
    bool Insert(int i,T const &x) //第i个位置前面插入。
    {
        if(i<0||i>size){std::cout<<"输入不合法，请输入 "<<"0到"<<size<<"的数字\n"; return false;}
        int count = 1;
        ListNode<T> *p = head;
        while(p->link!=nullptr)
        {
            if(count == i)
                {
                    ListNode<T>* newnode = new ListNode<T>(x);
                    newnode->link=p->link;
                    p->link = newnode; 
                    size++;
                    return true;
                }
            p=p->link;
            count++;
        }
        return false;
    }
    bool Remove(int i, T &x)//移出第i个
    {
        if(i<1||i>size)
        {   std::cout<<"输入不合法，请输入 "<<"0到"<<size<<"的数字\n";
            return false;
        }
        if(IsEmpty()==true){return false;}
        bool fix_tail=false;
        if(i==size){fix_tail=true;}
        int count = 1;
        ListNode<T> *p = head;
        while(p!=nullptr)
        {

            if(count == i)
            {
                if(fix_tail==true){tail=p;}
                ListNode<T>* q =p->link;
                x = q->data;
                p ->link = q->link;
                delete q;
                q=nullptr;
                size--;
                return true;
            }
            p=p->link;
            count++;
        }
        return false;
    }
    bool Remove(int i)//移出第i个,无返回
    {
        if(i<1||i>size)
        {   std::cout<<"输入不合法，请输入 "<<"0到"<<size<<"的数字\n";
            return false;
        }
        if(IsEmpty()==true){return false;}
        bool fix_tail=false;
        if(i==size){fix_tail=true;}
        int count = 1;
        ListNode<T> *p = head;
        while(p!=nullptr)
        {

            if(count == i)
            {
                if(fix_tail==true){tail=p;}
                ListNode<T>* q =p->link;
                p ->link = q->link;
                delete q;
                q=nullptr;
                size--;
                return true;
            }
            p=p->link;
            count++;
        }
        return false;
    }
    bool IsEmpty() const {return head->link==nullptr;}
    bool IsFull() const{return false;}
    bool head_insert(const T &item)
    {   
        ListNode<T>* newnode = new ListNode<T>(item);
        if(head->link==nullptr){tail=newnode;}
        newnode->link = head->link;
        head->link = newnode;
        size++;
        return true;
    }
    bool tail_insert(const T &item)
    {   
        ListNode<T>* newnode = new ListNode<T>(item);
        tail->link = newnode;
        tail = tail->link;
        tail->link = nullptr;
        size++;
        return true;
    }
    void Sort()
    {}
    void input(T arr[],int n)
    {
        for(int i=0; i<n; ++i)
        {
            tail_insert(arr[i]);
        }

    }
    void output()
    {
        if(IsEmpty()==true){std::cout<<"list is empty!\n" ; return;}
        ListNode<T>* p = head->link;
        while(p->link!=nullptr)
        {
            std::cout<<p->data;
            std::cout<<",";
            p = p->link;
        }
        std::cout<<p->data;
        std::cout<<"\n";
    }
    List<T> &operator=(const List<T> &L)
    {   
        if (this == &L) return *this;
        MakeEmpty();
        ListNode<T> *q = L.head->link;
        while(q!=nullptr)
        {
            this->tail_insert(q->data);
            q = q->link;
        }
        return *this;
    }
};

int main()
{
    int arr_1[3]={3,7,5};
    int arr_2[4]={23,43,18,32};
    List<int> A;
    for(int i=0; i<3; ++i)
    {A.head_insert(arr_1[i]);}
    for(int i=0; i<4; ++i)
    {A.tail_insert(arr_2[i]);}
    A.output();
    int get;
    A.Remove(7,get);
    A.tail_insert(-5);
    A.output();
    std::cout<<"get="<<get;

}
