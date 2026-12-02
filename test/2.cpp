#include <iostream>
template<class T>
class ListNode
{
    public:
    ListNode<T>* llink;
    ListNode<T>* rlink;
    T data;
    ListNode(){llink=nullptr;rlink=nullptr;}
    ListNode(const T& x){data=x;llink=nullptr;rlink=nullptr;}
    void output_node(){std::cout<<data;}
};
template<class T>
class List
{
    private:
    ListNode<T>* head;
    int size;
    public:
    List(){head=new ListNode<T>();}
    int getSize(){return size;}
    
    List<T>& input(List<T>* array,int n);
    void output();


};




template<class T>
List<T>& List<T>::input(List<T>* array,int n)
{
    ListNode<T>* tail=head->llink;
    if(size==0){tail=head;}
    tail=head->llink;
    for(int i=0;i<n;i++)
    {
        ListNode<T>* newnode=new ListNode<T>(array[i]);
        newnode->llink=tail;newnode->rlink=head;//改newnode的l，r
        tail->rlink=newnode;head->llink=newnode;
        size++;tail=tail->rlink;
    }
    return *this;
}

template<class T>
void List<T>::output()
{
    ListNode* p=head->rlink;
    while(p!=head)
    {
        p->output_node();
        std::cout<<" ";
        p=p->rlink;
    }
    std::cout<<std::endl;
}

int main()
{


}