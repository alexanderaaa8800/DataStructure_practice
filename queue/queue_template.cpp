#include <iostream>

template <class T>
class Queue
{
    public:
    Queue(){}
    virtual ~Queue(){}
    virtual void Enqueue(const T& item)=0;
    virtual void Dequeue()=0;
    virtual bool isEmpty()=0;
    virtual bool isFull()=0;
    virtual T& getFront()=0;
    virtual void Print_Queue()=0;
};

template <class T>
class CircularQueue : public Queue<T>
{
    private:
    int front; int rear; int size; int maxSize;
    T* element;
    public:
    CircularQueue(int m=20):maxSize(m)
    {
        front=0;rear=0;size=0;
        element = new T[maxSize+1];
    }
    ~CircularQueue(){delete[] element;}

    void Enqueue(const T& item) override
    {
        if(isFull()){std::cout<<"Enqueue Error";return;}
        element[rear]=item;
        rear = (rear+1)%maxSize;
        ++size;
    }
    void Dequeue() override
    {
        if(isEmpty()){return;}
        front = (front+1)%maxSize;
        --size;
    }
    bool isEmpty() override
    {
        return (front==rear);
    }
    bool isFull() override
    {
        return rear-front>=maxSize||front-rear>=maxSize;
    }

    T& getFront() override
    {
        return element[front];
    }
    void Print_Queue() override//输出
    {
        // int pos=front;
        // while(pos!=rear)
        // {
        // std::cout<<element[pos];  std::cout<<std::endl;
        // pos=(pos+1)%maxSize;
        // }
        
        for(int i=0;i<size;i++)
        {
            std::cout<<element[(front+i)%size];
            std::cout<<std::endl;
        }
    }
    int getSize(){return size;}
};

template <class T> 
class LinkNode
{
    public:
    T data{}; LinkNode<T>* link=nullptr;
    LinkNode(){data={};link=nullptr;}
    LinkNode(const T& item):data(item)
    {
        link=nullptr;
    }
};

template <class T>
class LinkQueue : public Queue<T>
{
    private:
    LinkNode<T>* front;    LinkNode<T>* rear;
    int size = 0;

    public:
    LinkQueue()
    {
        front = new LinkNode<T>();
        rear = front;
        size=0;
    }
    LinkQueue(const LinkQueue<T>& obj)
    {
        if(this==obj){return;}
        front = new LinkNode<T>(); rear = front;   size=0;
        LinkNode<T>* q=obj.front->link;
        while(q!=nullptr)
        {
            Enqueue(q->data);
        }
    }
    LinkQueue<T>& operator=(const LinkQueue<T>& obj)
    {
        if(this==obj){return *this;}
        front = new LinkNode<T>(); rear = front;   size=0;
        LinkNode<T>* q=obj.front->link;
        while(q!=nullptr)
        {
            Enqueue(q->data);
        }
        return *this;
    }
    ~LinkQueue()
    {
        while(!isEmpty())
        {
            Dequeue();
        }
    }
    void Enqueue(const T& item) override
    {
        if(isFull()){std::cout<<"Enqueue Error";return;}
        LinkNode<T>*p = new LinkNode<T>(item);
        rear->link=p;
        rear=p;
        ++size;
    }
    void Dequeue() override
    {
        if(isEmpty()){return;}
        LinkNode<T>*p = front->link;
        front->link=p->link;
        delete p;
        --size;

    }
    bool isEmpty() override
    {
        if(front==rear){return true;}
        return false;
    }
    bool isFull() override {return false;}
    T& getFront() override
    {   if(isEmpty()){throw std::out_of_range("LinkQueue::getFront: empty queue");}
        return front->link->data;}
    void Print_Queue() override
    {
        if(isEmpty()){return;}
        LinkNode<T>* p=front->link;
        while(p!=nullptr)
        {
            std::cout<<p->data;
            std::cout<<std::endl;
            p = p->link;
        }
    }

};




int main()
{
}